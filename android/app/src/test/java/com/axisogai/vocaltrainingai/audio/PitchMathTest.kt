package com.axisogai.vocaltrainingai.audio

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class PitchMathTest {
    @Test
    fun concertAIsA4() {
        assertEquals("A4", PitchMath.noteName(440f))
        assertEquals(69, PitchMath.midiNumber(440f))
        assertEquals(0f, PitchMath.centsDeviation(440f)!!, 0.01f)
    }

    @Test
    fun middleCIsC4() {
        assertEquals("C4", PitchMath.noteName(261.6256f))
    }

    @Test
    fun chromaticNotesUseLetterNamesAndSharps() {
        assertEquals("C#4", PitchMath.noteName(277.1826f))
        assertEquals("D#4", PitchMath.noteName(311.127f))
        assertEquals("F#4", PitchMath.noteName(369.9944f))
        assertEquals("G#4", PitchMath.noteName(415.3047f))
        assertEquals("A#4", PitchMath.noteName(466.1638f))
    }

    @Test
    fun invalidFrequenciesDoNotProduceNotes() {
        assertEquals("—", PitchMath.noteName(0f))
        assertNull(PitchMath.midiNumber(Float.NaN))
        assertNull(PitchMath.centsDeviation(Float.POSITIVE_INFINITY))
    }
}
