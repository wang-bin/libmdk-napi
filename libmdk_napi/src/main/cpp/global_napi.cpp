#include "global_napi.h"
#include "mdk/global.h"
#include <hilog/log.h>
#include <rawfile/raw_file_manager.h>
#include <mutex>
#include <vector>

using namespace MDK_NS;
using namespace std;

string ToString(napi_env env, napi_value value)
{
    size_t length = 0;
    napi_get_value_string_utf8(env, value, nullptr, 0, &length);
    vector<char> buffer(length + 1);
    napi_get_value_string_utf8(env, value, buffer.data(), buffer.size(), &length);
    return {buffer.data(), length};
}

napi_value Undefined(napi_env env)
{
    napi_value result = nullptr;
    napi_get_undefined(env, &result);
    return result;
}

void RegisterLogHandlerOnce()
{
    static once_flag gLogHandlerOnce;
    call_once(gLogHandlerOnce, [] {
        static const ::LogLevel ohLevels[] = {
            LOG_INFO,
            LOG_ERROR,
            LOG_WARN,
            LOG_INFO,
            LOG_DEBUG,
            LOG_DEBUG,
        };
        setLogHandler([](MDK_NS::LogLevel level, const char* msg) {
            const int index = (int)level >= 0 && (int)level < 6 ? (int)level : 0;
            OH_LOG_Print(LOG_APP, ohLevels[index], 0xFF00, "mdk", "%{public}s", msg);
        });
        SetGlobalOption("MDK_KEY", "0118F6077B322A7B1231F13052E9E25DA121B42CF56B52B5B7B2B615140FE5A661708B290A34E028CC2B526611861DC7D170AD331283BEE2FB615614FBF9A708011C09F884CDD5847305E85C52E9E25DE121BC4191000DDBD6C2DF2A352DEA7AD7C482572065D7B91E97637F56227EAD3C479BC6F740AF0DBB4F0202CD508F08");
    });
}

napi_value Version(napi_env env, napi_callback_info info)
{
    napi_value result = nullptr;
    napi_create_int32(env, version(), &result);
    return result;
}

napi_value SetGlobalOptionString(napi_env env, napi_callback_info info)
{
    size_t argc = 2; napi_value args[2];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const auto key = ToString(env, args[0]);
    const auto value = ToString(env, args[1]);
    SetGlobalOption(key.c_str(), value.c_str());
    return Undefined(env);
}

napi_value GetGlobalOptionString(napi_env env, napi_callback_info info)
{
    size_t argc = 1; napi_value args[1];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const auto key = ToString(env, args[0]);
    const char* value = nullptr;
    if (!GetGlobalOption(key.c_str(), &value) || !value) {
        napi_value result = nullptr;
        napi_get_null(env, &result);
        return result;
    }
    napi_value result = nullptr;
    napi_create_string_utf8(env, value, NAPI_AUTO_LENGTH, &result);
    return result;
}

napi_value SetGlobalOptionInt(napi_env env, napi_callback_info info)
{
    size_t argc = 2; napi_value args[2];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const auto key = ToString(env, args[0]);
    int32_t value = 0;
    napi_get_value_int32(env, args[1], &value);
    SetGlobalOption(key.c_str(), value);
    return Undefined(env);
}

napi_value GetGlobalOptionInt(napi_env env, napi_callback_info info)
{
    size_t argc = 1; napi_value args[1];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const auto key = ToString(env, args[0]);
    int value = 0;
    if (!GetGlobalOption(key.c_str(), &value)) {
        napi_value result = nullptr;
        napi_get_null(env, &result);
        return result;
    }
    napi_value result = nullptr;
    napi_create_int32(env, value, &result);
    return result;
}

napi_value SetGlobalOptionFloat(napi_env env, napi_callback_info info)
{
    size_t argc = 2; napi_value args[2];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const auto key = ToString(env, args[0]);
    double value = 0;
    napi_get_value_double(env, args[1], &value);
    SetGlobalOption(key.c_str(), (float)value);
    return Undefined(env);
}

napi_value SetResourceManager(napi_env env, napi_callback_info info)
{
    size_t argc = 1; napi_value args[1];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);

    if (argc < 1) {
        return Undefined(env);
    }

    if (auto resMgr = OH_ResourceManager_InitNativeResourceManager(env, args[0])) {
        SetGlobalOption("resourceManager", resMgr);
    } else {
        napi_throw_error(env, nullptr, "Failed to initialize NativeResourceManager");
    }
    return Undefined(env);
}
