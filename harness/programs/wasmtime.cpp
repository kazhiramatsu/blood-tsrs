// The module is serialized by this same binary on the measuring runner.
#include <wasmtime.h>
#include <wasmtime/async.h>
#include <wasi.h>
#include <fstream>
#include <iterator>
#include "tsrs_host.h"

static wasmtime_context_t* context;
static wasmtime_instance_t instance;
static wasmtime_memory_t memory;

static void check(wasmtime_error_t* error, wasm_trap_t* trap = nullptr)
{
    if (!error && !trap) { return; }
    int status;
    if (error && wasmtime_error_exit_status(error, &status)) { std::exit(status); }
    wasm_byte_vec_t text;
    error ? wasmtime_error_message(error, &text) : wasm_trap_message(trap, &text);
    require(false, std::string(text.data, text.size).c_str());
}

static uint8_t* bytes(uint32_t off, size_t count)
{
    size_t limit = wasmtime_memory_data_size(context, &memory);
    require(off <= limit && count <= limit - off, "bad guest span");
    return wasmtime_memory_data(context, &memory) + off;
}

static wasm_trap_t* fs(void*, wasmtime_caller_t*, const wasmtime_val_t* args, size_t, wasmtime_val_t* out, size_t)
{
    out[0].kind = WASMTIME_I32;
    out[0].of.i32 = request(args[0].of.i32, args[1].of.i32, args[2].of.i32);
    return nullptr;
}

static wasm_trap_t* take(void*, wasmtime_caller_t*, const wasmtime_val_t* args, size_t, wasmtime_val_t*, size_t)
{
    take_reply(args[0].of.i32);
    return nullptr;
}

static wasmtime_extern_t item(const char* name, wasmtime_extern_kind_t kind)
{
    wasmtime_extern_t value;
    require(wasmtime_instance_export_get(context, &instance, name, std::strlen(name), &value) && value.kind == kind, name);
    return value;
}

static int32_t call(const char* name, size_t params, size_t results, int32_t arg)
{
    auto fn = item(name, WASMTIME_EXTERN_FUNC).of.func;
    wasmtime_val_t x = {}, result = {};
    x.kind = WASMTIME_I32;
    x.of.i32 = arg;
    wasm_trap_t* trap = nullptr;
    auto* error = wasmtime_func_call(context, &fn, &x, params, &result, results, &trap);
    check(error, trap);
    return results ? result.of.i32 : 0;
}

int main(int argc, char** argv)
{
    auto* config = wasm_config_new();
    wasmtime_config_async_stack_size_set(config, 96u << 20);
    wasmtime_config_max_wasm_stack_set(config, 64u << 20);
    auto* engine = wasm_engine_new_with_config(config);
    wasmtime_module_t* module;
    const std::string cache = std::string(argv[0]) + ".cwasm";
    if (argc == 3 && !std::strcmp(argv[1], "--compile")) {
        std::ifstream file(argv[2], std::ios::binary);
        std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        check(wasmtime_module_new(engine, reinterpret_cast<const uint8_t*>(data.data()), data.size(), &module));
        wasm_byte_vec_t code;
        check(wasmtime_module_serialize(module, &code));
        require(bool(std::ofstream(cache, std::ios::binary).write(code.data, code.size)), "writing module");
        wasm_byte_vec_delete(&code);
        wasmtime_module_delete(module);
        wasm_engine_delete(engine);
        return 0;
    }
    check(wasmtime_module_deserialize_file(engine, cache.c_str(), &module));
    auto* store = wasmtime_store_new(engine, nullptr, nullptr);
    context = wasmtime_store_context(store);
    auto* wasi = wasi_config_new();
    wasi_config_inherit_stdout(wasi);
    wasi_config_inherit_stderr(wasi);
    wasi_config_inherit_env(wasi);
    check(wasmtime_context_set_wasi(context, wasi));
    auto* linker = wasmtime_linker_new(engine);
    check(wasmtime_linker_define_wasi(linker));
    auto* a = wasm_functype_new_3_1(wasm_valtype_new_i32(), wasm_valtype_new_i32(), wasm_valtype_new_i32(), wasm_valtype_new_i32());
    auto* b = wasm_functype_new_1_0(wasm_valtype_new_i32());
    check(wasmtime_linker_define_func(linker, "tsrs_host", 9, "fs", 2, a, fs, nullptr, nullptr));
    check(wasmtime_linker_define_func(linker, "tsrs_host", 9, "fs_take", 7, b, take, nullptr, nullptr));
    wasm_trap_t* trap = nullptr;
    auto* error = wasmtime_linker_instantiate(linker, context, module, &instance, &trap);
    check(error, trap);
    memory = item("memory", WASMTIME_EXTERN_MEMORY).of.memory;
    int status = run_tsrs(argc, argv, call);
    wasm_functype_delete(a);
    wasm_functype_delete(b);
    wasmtime_linker_delete(linker);
    wasmtime_store_delete(store);
    wasmtime_module_delete(module);
    wasm_engine_delete(engine);
    return status;
}
