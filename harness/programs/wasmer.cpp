// Wasmer's CLI provides the LLVM backend. Only load its local, precompiled image.
#include <wasmer.h>
#include <sys/mman.h>
#include <map>
#include <vector>
#include "tsrs_host.h"

static wasm_memory_t* memory;
static std::map<std::string, wasm_func_t*> functions;

static std::string name(const wasm_name_t* text) { return std::string(text->data, text->size); }

static uint8_t* bytes(uint32_t off, size_t count)
{
    size_t limit = wasm_memory_data_size(memory);
    require(off <= limit && count <= limit - off, "bad guest span");
    return reinterpret_cast<uint8_t*>(wasm_memory_data(memory)) + off;
}

static wasm_trap_t* fs(void*, const wasm_val_vec_t* args, wasm_val_vec_t* out)
{
    out->data[0].kind = WASM_I32;
    out->data[0].of.i32 = request(args->data[0].of.i32, args->data[1].of.i32, args->data[2].of.i32);
    return nullptr;
}

static wasm_trap_t* take(void*, const wasm_val_vec_t* args, wasm_val_vec_t*)
{
    take_reply(args->data[0].of.i32);
    return nullptr;
}

static int32_t call(const char* key, size_t params, size_t results, int32_t arg)
{
    auto* fn = functions[key];
    require(fn && wasm_func_param_arity(fn) == params && wasm_func_result_arity(fn) == results, key);
    wasm_val_t x = {}, result = {};
    x.kind = WASM_I32;
    x.of.i32 = arg;
    wasm_val_vec_t in = {params, &x}, out = {results, &result};
    if (auto* trap = wasm_func_call(fn, &in, &out)) {
        wasm_message_t message;
        wasm_trap_message(trap, &message);
        require(false, name(&message).c_str());
    }
    return results ? result.of.i32 : 0;
}

static wasm_module_t* load(wasm_store_t* store, const std::string& cache)
{
    int fd = open(cache.c_str(), O_RDONLY);
    struct stat info = {};
    require(fd >= 0 && !fstat(fd, &info) && info.st_size > 0, "opening compiled Wasmer module");
    size_t n = info.st_size;
    void* image = mmap(nullptr, n, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    require(image != MAP_FAILED, "mapping compiled Wasmer module");
    wasm_byte_vec_t bytes = {n, static_cast<char*>(image)};
    auto* module = wasm_module_deserialize(store, &bytes);
    munmap(image, n);
    require(module, "loading compiled Wasmer module");
    return module;
}

int main(int argc, char** argv)
{
    auto* engine = wasm_engine_new();
    auto* store = wasm_store_new(engine);
    auto* module = load(store, std::string(argv[0]) + ".bin");
    auto* config = wasi_config_new("tsrs");
    wasi_config_inherit_stdout(config);
    wasi_config_inherit_stderr(config);
    for (char** e = environ; *e; ++e) {
        const char* sep = std::strchr(*e, '=');
        if (sep) { wasi_config_env(config, std::string(*e, sep - *e).c_str(), sep + 1); }
    }
    auto* wasi = wasi_env_new(store, config);
    wasmer_named_extern_vec_t provided;
    require(wasi && wasi_get_unordered_imports(wasi, module, &provided), "Wasmer WASI imports");
    std::map<std::string, const wasm_extern_t*> services;
    for (size_t i = 0; i < provided.size; ++i) {
        auto* entry = provided.data[i];
        if (name(wasmer_named_extern_module(entry)) == "wasi_snapshot_preview1") {
            services[name(wasmer_named_extern_name(entry))] = wasmer_named_extern_unwrap(entry);
        }
    }
    wasm_importtype_vec_t wanted;
    wasm_module_imports(module, &wanted);
    // The WASI externs are borrowed from provided and stay alive until the
    // instance is gone. Only the two host callbacks belong to this adapter.
    std::vector<wasm_extern_t*> items;
    std::vector<wasm_func_t*> callbacks;
    for (size_t i = 0; i < wanted.size; ++i) {
        const auto* item = wanted.data[i];
        auto from = name(wasm_importtype_module(item));
        auto field = name(wasm_importtype_name(item));
        if (from == "wasi_snapshot_preview1") {
            require(services[field], field.c_str());
            items.push_back(const_cast<wasm_extern_t*>(services[field]));
        } else {
            require(from == "tsrs_host" && (field == "fs" || field == "fs_take"), field.c_str());
            auto* type = wasm_externtype_as_functype_const(wasm_importtype_type(item));
            require(type && wasm_functype_params(type)->size == (field == "fs" ? 3u : 1u) &&
                    wasm_functype_results(type)->size == (field == "fs" ? 1u : 0u), "tsrs host ABI");
            callbacks.push_back(wasm_func_new_with_env(store, type, field == "fs" ? fs : take, nullptr, nullptr));
            require(callbacks.back(), field.c_str());
            items.push_back(wasm_func_as_extern(callbacks.back()));
        }
        require(items.back(), field.c_str());
    }
    wasm_extern_vec_t imports = {items.size(), items.data()};
    wasm_trap_t* trap = nullptr;
    auto* instance = wasm_instance_new(store, module, &imports, &trap);
    require(instance && wasi_env_initialize_instance(wasi, store, instance), "creating Wasmer instance");
    wasm_exporttype_vec_t names;
    wasm_module_exports(module, &names);
    wasm_extern_vec_t exports;
    wasm_instance_exports(instance, &exports);
    for (size_t i = 0; i < exports.size; ++i) {
        auto key = name(wasm_exporttype_name(names.data[i]));
        if (auto* fn = wasm_extern_as_func(exports.data[i])) { functions[key] = fn; }
        if (key == "memory") { memory = wasm_extern_as_memory(exports.data[i]); }
    }
    require(memory, "missing memory");
    int status = run_tsrs(argc, argv, call);
    wasm_extern_vec_delete(&exports);
    wasm_exporttype_vec_delete(&names);
    wasm_instance_delete(instance);
    for (auto* fn : callbacks) { wasm_func_delete(fn); }
    wasm_importtype_vec_delete(&wanted);
    wasmer_named_extern_vec_delete(&provided);
    wasi_env_delete(wasi);
    wasm_module_delete(module);
    wasm_store_delete(store);
    wasm_engine_delete(engine);
    return status;
}
