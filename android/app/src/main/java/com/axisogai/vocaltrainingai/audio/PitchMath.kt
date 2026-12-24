package com.axisogai.vocaltrainingai.audio

import kotlin.math.ln
import kotlin.math.roundToInt

object PitchMath {
    // International note-letter notation: C, C#, D, D#, E, F, F#, G, G#, A, A#, B.
    private val noteNames = listOf("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")

    fun midiNumber(frequencyHz: Float): Int? {
        if (!frequencyHz.isFinite() || frequencyHz <= 0f) return null
        return (69.0 + 12.0 * ln(frequencyHz / 440.0) / ln(2.0)).roundToInt()
    }

    fun noteName(frequencyHz: Float): String {
        val midi = midiNumber(frequencyHz) ?: return "—"
        val octave = Math.floorDiv(midi, 12) - 1
        return "${noteNames[Math.floorMod(midi, 12)]}$octave"
    }

    fun centsDeviation(frequencyHz: Float): Float? {
        if (!frequencyHz.isFinite() || frequencyHz <= 0f) return null
        val midi = 69.0 + 12.0 * ln(frequencyHz / 440.0) / ln(2.0)
        return ((midi - midi.roundToInt()) * 100.0).toFloat()
    }
}
