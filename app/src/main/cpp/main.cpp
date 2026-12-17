#include <jni.h>
#include <android/log.h>

#define LOGI(...) ((void)__android_log_print(ANDROID_LOG_INFO, "MeuAppCpp", __VA_ARGS__))

extern "C" void android_main(struct android_app* state) {
    LOGI("App C++ iniciado com sucesso no Android!");
}
