#include "audio_engine.h"

#include <jni.h>
#include <memory>
#include <mutex>

namespace {
std::mutex gMutex;
std::unique_ptr<AudioEngine> gEngine;
AudioEngine& engine() {
    if (!gEngine) gEngine = std::make_unique<AudioEngine>();
    return *gEngine;
}
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_axisogai_vocaltrainingai_audio_NativeAudio_start(JNIEnv*, jobject) {
    std::lock_guard<std::mutex> lock(gMutex);
    return engine().start() ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_axisogai_vocaltrainingai_audio_NativeAudio_stop(JNIEnv*, jobject) {
    std::lock_guard<std::mutex> lock(gMutex);
    if (gEngine) gEngine->stop();
}

extern "C" JNIEXPORT jdoubleArray JNICALL
Java_com_axisogai_vocaltrainingai_audio_NativeAudio_readSnapshotNative(JNIEnv* env, jobject) {
    std::lock_guard<std::mutex> lock(gMutex);
    const auto s = engine().snapshot();
    const jdouble values[] = {
        s.rmsDbfs, s.peakDbfs, s.f0Hz, s.cents, s.confidence, s.candidateScore, s.windowRms,
        static_cast<jdouble>(s.sampleRate), static_cast<jdouble>(s.channelCount),
        s.clipping ? 1.0f : 0.0f, s.running ? 1.0f : 0.0f,
        static_cast<jdouble>(s.callbackCount), static_cast<jdouble>(s.framesCaptured),
        static_cast<jdouble>(s.framesDropped), static_cast<jdouble>(s.analysisCount),
        static_cast<jdouble>(s.lastAnalysisMicros), static_cast<jdouble>(s.maxAnalysisMicros)
    };
    jdoubleArray result = env->NewDoubleArray(17);
    env->SetDoubleArrayRegion(result, 0, 17, values);
    return result;
}
