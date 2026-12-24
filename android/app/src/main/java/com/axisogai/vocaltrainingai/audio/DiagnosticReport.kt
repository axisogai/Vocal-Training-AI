package com.axisogai.vocaltrainingai.audio

import android.content.Context
import android.os.Build
import org.json.JSONArray
import org.json.JSONObject
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

data class DiagnosticSample(
    val elapsedMs: Long,
    val snapshot: AudioSnapshot,
)

class DiagnosticReport {
    private val samples = mutableListOf<DiagnosticSample>()
    private var startedAtEpochMs: Long = 0L
    private var stoppedAtEpochMs: Long = 0L

    val sampleCount: Int get() = samples.size

    fun start() {
        samples.clear()
        startedAtEpochMs = System.currentTimeMillis()
        stoppedAtEpochMs = 0L
    }

    fun record(snapshot: AudioSnapshot) {
        if (startedAtEpochMs == 0L || stoppedAtEpochMs != 0L) return
        samples += DiagnosticSample(System.currentTimeMillis() - startedAtEpochMs, snapshot)
    }

    fun stop() {
        if (startedAtEpochMs != 0L && stoppedAtEpochMs == 0L) {
            stoppedAtEpochMs = System.currentTimeMillis()
        }
    }

    fun toJson(context: Context): String {
        val packageInfo = context.packageManager.getPackageInfo(context.packageName, 0)
        val root = JSONObject()
        root.put("schema_version", 1)
        root.put("app", JSONObject()
            .put("id", context.packageName)
            .put("version_name", packageInfo.versionName ?: "unknown")
            .put("version_code", packageInfo.versionCode.toLong()))
        root.put("device", JSONObject()
            .put("manufacturer", Build.MANUFACTURER)
            .put("model", Build.MODEL)
            .put("android_release", Build.VERSION.RELEASE)
            .put("sdk_int", Build.VERSION.SDK_INT))
        root.put("session", JSONObject()
            .put("started_at", isoTime(startedAtEpochMs))
            .put("stopped_at", if (stoppedAtEpochMs == 0L) JSONObject.NULL else isoTime(stoppedAtEpochMs))
            .put("duration_ms", if (samples.isEmpty()) 0 else samples.last().elapsedMs)
            .put("sample_interval_ms", 100)
            .put("audio_recording_included", false))
        val data = JSONArray()
        samples.forEach { sample ->
            val s = sample.snapshot
            data.put(JSONObject()
                .put("elapsed_ms", sample.elapsedMs)
                .put("frequency_hz", s.f0Hz.toDouble())
                .put("note", if (s.f0Hz > 0f) PitchMath.noteName(s.f0Hz) else JSONObject.NULL)
                .put("cents", s.cents.toDouble())
                .put("confidence", s.confidence.toDouble())
                .put("candidate_score", s.candidateScore.toDouble())
                .put("window_rms", s.windowRms.toDouble())
                .put("rms_dbfs", s.rmsDbfs.toDouble())
                .put("peak_dbfs", s.peakDbfs.toDouble())
                .put("clipping", s.clipping)
                .put("sample_rate_hz", s.sampleRate)
                .put("channels", s.channelCount)
                .put("running", s.running)
                .put("callback_count", s.callbackCount)
                .put("frames_captured", s.framesCaptured)
                .put("frames_dropped", s.framesDropped)
                .put("analysis_count", s.analysisCount)
                .put("last_analysis_us", s.lastAnalysisMicros)
                .put("max_analysis_us", s.maxAnalysisMicros))
        }
        root.put("samples", data)
        return root.toString(2)
    }

    fun toCsv(): String = buildString {
        appendLine("elapsed_ms,frequency_hz,note,cents,confidence,candidate_score,window_rms,rms_dbfs,peak_dbfs,clipping,sample_rate_hz,channels,running,callback_count,frames_captured,frames_dropped,analysis_count,last_analysis_us,max_analysis_us")
        samples.forEach { sample ->
            val s = sample.snapshot
            val note = if (s.f0Hz > 0f) PitchMath.noteName(s.f0Hz) else ""
            appendLine(listOf(
                sample.elapsedMs, s.f0Hz, note, s.cents, s.confidence, s.candidateScore, s.windowRms, s.rmsDbfs,
                s.peakDbfs, s.clipping, s.sampleRate, s.channelCount, s.running,
                s.callbackCount, s.framesCaptured, s.framesDropped, s.analysisCount,
                s.lastAnalysisMicros, s.maxAnalysisMicros
            ).joinToString(","))
        }
    }

    private fun isoTime(epochMs: Long): String =
        SimpleDateFormat("yyyy-MM-dd'T'HH:mm:ss.SSSXXX", Locale.US).format(Date(epochMs))
}
