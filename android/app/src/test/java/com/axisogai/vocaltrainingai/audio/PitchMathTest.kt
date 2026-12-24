package com.axisogai.vocaltrainingai.audio

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class PitchMathTest {
    @Test
    fun concertAIsA4() {
        assertEquals("Lá4", PitchMath.noteName(440f))
        assertEquals(69, PitchMath.midiNumber(440f))
        assertEquals(0f, PitchMath.centsDeviation(440f)!!, 0.01f)
    }

    @Test
    fun middleCIsC4() {
        assertEquals("Dó4", PitchMath.noteName(261.6256f))
    }

    @Test
    fun invalidFrequenciesDoNotProduceNotes() {
        assertEquals("—", PitchMath.noteName(0f))
        assertNull(PitchMath.midiNumber(Float.NaN))
        assertNull(PitchMath.centsDeviation(Float.POSITIVE_INFINITY))
    }
}
