package com.axisogai.vocaltrainingai

import android.Manifest
import android.content.pm.PackageManager
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.LifecycleEventObserver
import androidx.lifecycle.compose.LocalLifecycleOwner
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.unit.dp
import androidx.core.content.ContextCompat
import com.axisogai.vocaltrainingai.audio.AudioSnapshot
import com.axisogai.vocaltrainingai.audio.NativeAudio
import com.axisogai.vocaltrainingai.audio.PitchMath
import kotlinx.coroutines.delay
import java.util.Locale
import kotlin.math.roundToInt

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent { VocalTrainingApp() }
    }
}

@Composable
private fun VocalTrainingApp() {
    val context = LocalContext.current
    val lifecycleOwner = LocalLifecycleOwner.current
    var isRunning by remember { mutableStateOf(false) }
    var error by remember { mutableStateOf<String?>(null) }
    var snapshot by remember { mutableStateOf(AudioSnapshot()) }

    DisposableEffect(lifecycleOwner) {
        val observer = LifecycleEventObserver { _, event ->
            if (event == Lifecycle.Event.ON_STOP) {
                NativeAudio.stop()
                isRunning = false
            }
        }
        lifecycleOwner.lifecycle.addObserver(observer)
        onDispose { lifecycleOwner.lifecycle.removeObserver(observer) }
    }

    val permissionLauncher = rememberLauncherForActivityResult(ActivityResultContracts.RequestPermission()) { granted ->
        if (granted) {
            isRunning = NativeAudio.start()
            error = if (isRunning) null else "Não foi possível iniciar a captura de áudio."
        } else error = "A permissão do microfone é necessária para analisar a voz."
    }

    LaunchedEffect(isRunning) {
        while (isRunning) {
            snapshot = NativeAudio.snapshot()
            if (!snapshot.running) {
                isRunning = false
                error = "A captura foi interrompida pelo sistema de áudio."
                break
            }
            delay(100)
        }
    }

    MaterialTheme(colorScheme = darkColorScheme(primary = Color(0xFF7CDBD2), background = Color(0xFF101719), surface = Color(0xFF1A2528))) {
        Surface(Modifier.fillMaxSize(), color = MaterialTheme.colorScheme.background) {
            Column(
                Modifier.fillMaxSize().padding(24.dp),
                verticalArrangement = Arrangement.spacedBy(18.dp),
                horizontalAlignment = Alignment.Start,
            ) {
                Text("VOCAL TRAINING AI", style = MaterialTheme.typography.labelLarge, color = Color(0xFF7CDBD2))
                Text("Análise vocal", style = MaterialTheme.typography.headlineLarge)
                Text("Protótipo 01 · Captura e detecção de pitch", color = Color.LightGray)

                Card(
                    Modifier.fillMaxWidth(),
                    shape = RoundedCornerShape(24.dp),
                    colors = CardDefaults.cardColors(containerColor = Color(0xFF1A2528)),
                ) {
                    Column(Modifier.padding(22.dp), verticalArrangement = Arrangement.spacedBy(10.dp)) {
                        Text("NOTA DETECTADA", color = Color.LightGray, style = MaterialTheme.typography.labelMedium)
                        Text(if (snapshot.f0Hz > 0f) PitchMath.noteName(snapshot.f0Hz) else "—",
                            style = MaterialTheme.typography.displayLarge, color = Color(0xFF7CDBD2))
                        Text(
                            if (snapshot.f0Hz > 0f) String.format(Locale.getDefault(), "%.1f Hz · %+.0f cents", snapshot.f0Hz, snapshot.cents)
                            else "Aguardando uma nota estável",
                            style = MaterialTheme.typography.bodyLarge,
                        )
                        Spacer(Modifier.height(4.dp))
                        MetricRow("Confiança do detector", "${(snapshot.confidence * 100).roundToInt()}%")
                        MetricRow("Nível RMS", String.format(Locale.getDefault(), "%.1f dBFS", snapshot.rmsDbfs))
                        MetricRow("Pico", String.format(Locale.getDefault(), "%.1f dBFS", snapshot.peakDbfs))
                        MetricRow("Amostragem", if (snapshot.sampleRate > 0) "${snapshot.sampleRate} Hz" else "—")
                    }
                }

                if (snapshot.clipping) Text("Atenção: sinal saturado. Afaste-se do microfone ou reduza o ganho.", color = Color(0xFFFFB86B))
                error?.let { Text(it, color = Color(0xFFFF8A80)) }

                Button(
                    onClick = {
                        if (isRunning) {
                            NativeAudio.stop()
                            isRunning = false
                            snapshot = NativeAudio.snapshot()
                        } else if (ContextCompat.checkSelfPermission(context, Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED) {
                            isRunning = NativeAudio.start()
                            error = if (isRunning) null else "Não foi possível iniciar a captura de áudio."
                        } else permissionLauncher.launch(Manifest.permission.RECORD_AUDIO)
                    },
                    modifier = Modifier.fillMaxWidth(),
                ) { Text(if (isRunning) "Parar análise" else "Iniciar análise") }

                Text(
                    "Leitura experimental de frequência fundamental. Ainda não é uma avaliação vocal nem uma classificação de técnica.",
                    style = MaterialTheme.typography.bodySmall, color = Color.Gray,
                )
            }
        }
    }
}

@Composable
private fun MetricRow(label: String, value: String) {
    Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween) {
        Text(label, color = Color.LightGray, style = MaterialTheme.typography.bodyMedium)
        Text(value, style = MaterialTheme.typography.bodyMedium)
    }
}

