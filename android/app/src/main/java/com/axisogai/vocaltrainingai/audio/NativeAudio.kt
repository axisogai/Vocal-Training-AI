package com.axisogai.vocaltrainingai.audio

data class AudioSnapshot(
    val rmsDbfs: Float = -120f, val peakDbfs: Float = -120f, val f0Hz: Float = 0f,
    val cents: Float = 0f, val confidence: Float = 0f, val sampleRate: Int = 0,
    val channelCount: Int = 0, val clipping: Boolean = false, val running: Boolean = false,
)

object NativeAudio {
    init { System.loadLibrary("vocal_audio") }
    external fun start(): Boolean
    external fun stop()
    private external fun readSnapshotNative(): FloatArray

    fun snapshot(): AudioSnapshot {
        val v = readSnapshotNative()
        if (v.size < 9) return AudioSnapshot()
        return AudioSnapshot(v[0], v[1], v[2], v[3], v[4], v[5].toInt(), v[6].toInt(), v[7] >= .5f, v[8] >= .5f)
    }
}
