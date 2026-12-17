#include <android/log.h>
#include <android_native_app_glue.h>

#define LOGI(...) ((void)__android_log_print(ANDROID_LOG_INFO, "MeuAppCpp", __VA_ARGS__))

void android_main(struct android_app* state) {
    LOGI("App C++ iniciado com sucesso no Android!");

    // Processa os eventos do sistema até a Activity ser destruída.
    // Sem este laço o app trava (ANR).
    while (!state->destroyRequested) {
        android_poll_source* source = nullptr;
        if (ALooper_pollOnce(-1, nullptr, nullptr, reinterpret_cast<void**>(&source)) >= 0
                && source != nullptr) {
            source->process(state, source);
        }
    }
}
