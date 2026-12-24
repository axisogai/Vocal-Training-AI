package com.axisogai.vocaltrainingai.audio

data class AudioSnapshot(
    val rmsDbfs: Float = -120f,
    val peakDbfs: Float = -120f,
    val f0Hz: Float = 0f,
    val cents: Float = 0f,
    val confidence: Float = 0f,
    val windowRms: Float = 0f,
    val sampleRate: Int = 0,
    val channelCount: Int = 0,
    val clipping: Boolean = false,
    val running: Boolean = false,
    val callbackCount: Long = 0L,
    val framesCaptured: Long = 0L,
    val framesDropped: Long = 0L,
    val analysisCount: Long = 0L,
    val lastAnalysisMicros: Long = 0L,
    val maxAnalysisMicros: Long = 0L,
)

object NativeAudio {
    init { System.loadLibrary("vocal_audio") }
    external fun start(): Boolean
    external fun stop()
    private external fun readSnapshotNative(): DoubleArray

    fun snapshot(): AudioSnapshot {
        val v = readSnapshotNative()
        if (v.size < 16) return AudioSnapshot()
        return AudioSnapshot(
            rmsDbfs = v[0].toFloat(), peakDbfs = v[1].toFloat(), f0Hz = v[2].toFloat(), cents = v[3].toFloat(),
            confidence = v[4].toFloat(), windowRms = v[5].toFloat(),
            sampleRate = v[6].toInt(), channelCount = v[7].toInt(),
            clipping = v[8] >= .5, running = v[9] >= .5,
            callbackCount = v[10].toLong(), framesCaptured = v[11].toLong(),
            framesDropped = v[12].toLong(), analysisCount = v[13].toLong(),
            lastAnalysisMicros = v[14].toLong(), maxAnalysisMicros = v[15].toLong(),
        )
    }
}
