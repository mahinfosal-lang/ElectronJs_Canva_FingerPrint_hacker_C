#include <napi.h>
#include <string>

using namespace Napi;

Value getCanvasFingerprint(const CallbackInfo& info) {
    Env env = info.Env();

    // ---- OS level info (fake example) ----
    std::string os =
    #ifdef _WIN32
        "Windows";
    #elif __linux__
        "Linux";
    #elif __APPLE__
        "Mac";
    #else
        "UnknownOS";
    #endif

    // ---- Fake pixel buffer বানানো ----
    // ধরো 4 pixel RGBA
    unsigned char pixels[16] = {
        120, 30, 200, 255,
        122, 32, 198, 255,
        119, 29, 201, 255,
        121, 31, 199, 255
    };

    // ---- pixel noise inject ----
    for (int i = 0; i < 16; i++) {
        pixels[i] = pixels[i] ^ 0x5A; // XOR noise
    }

    // ---- Fake base64 output (simplified) ----
    std::string fakeFingerprint =
        "data:image/png;base64,FAKE_" + os + "_CANVAS_9384";

    return String::New(env, fakeFingerprint);
}

Object Init(Env env, Object exports) {
    exports.Set(
        "getCanvasFingerprint",
        Function::New(env, getCanvasFingerprint)
    );
    return exports;
}

NODE_API_MODULE(fpaddon, Init)
