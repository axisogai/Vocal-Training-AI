package com.axisogai.vocaltrainingai

import android.Manifest
import android.content.pm.PackageManager
import android.net.Uri
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.verticalScroll
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.unit.dp
import androidx.core.content.ContextCompat
import androidx.lifecycle.Lifecycle
import androidx.lifecycle.LifecycleEventObserver
import androidx.lifecycle.compose.LocalLifecycleOwner
import com.axisogai.vocaltrainingai.audio.AudioSnapshot
import com.axisogai.vocaltrainingai.audio.DiagnosticReport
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
    var exportMessage by remember { mutableStateOf<String?>(null) }
    var snapshot by remember { mutableStateOf(AudioSnapshot()) }
    var pendingExport by remember { mutableStateOf("") }
    val diagnosticReport = remember { DiagnosticReport() }

    val jsonExportLauncher = rememberLauncherForActivityResult(
        ActivityResultContracts.CreateDocument("application/json")
    ) { uri: Uri? -> saveExport(uri, pendingExport, context) { exportMessage = it } }
    val csvExportLauncher = rememberLauncherForActivityResult(
        ActivityResultContracts.CreateDocument("text/csv")
    ) { uri: Uri? -> saveExport(uri, pendingExport, context) { exportMessage = it } }

    fun stopCapture() {
        NativeAudio.stop()
        snapshot = NativeAudio.snapshot()
        diagnosticReport.record(snapshot)
        diagnosticReport.stop()
        isRunning = false
    }

    DisposableEffect(lifecycleOwner) {
        val observer = LifecycleEventObserver { _, event ->
            if (event == Lifecycle.Event.ON_STOP && isRunning) stopCapture()
        }
        lifecycleOwner.lifecycle.addObserver(observer)
        onDispose { lifecycleOwner.lifecycle.removeObserver(observer) }
    }

    val permissionLauncher = rememberLauncherForActivityResult(ActivityResultContracts.RequestPermission()) { granted ->
        if (granted) {
            isRunning = NativeAudio.start()
            if (isRunning) {
                diagnosticReport.start()
                error = null
                exportMessage = null
            } else error = "Não foi possível iniciar a captura de áudio."
        } else error = "A permissão do microfone é necessária para analisar a voz."
    }

    LaunchedEffect(isRunning) {
        while (isRunning) {
            delay(100)
            snapshot = NativeAudio.snapshot()
            diagnosticReport.record(snapshot)
            if (!snapshot.running) {
                isRunning = false
                diagnosticReport.stop()
                error = "A captura foi interrompida pelo sistema de áudio."
                break
            }
        }
    }

    MaterialTheme(colorScheme = darkColorScheme(primary = Color(0xFF7CDBD2), background = Color(0xFF101719), surface = Color(0xFF1A2528))) {
        Surface(Modifier.fillMaxSize(), color = MaterialTheme.colorScheme.background) {
            Column(
                Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(24.dp),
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
                            stopCapture()
                        } else if (ContextCompat.checkSelfPermission(context, Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED) {
                            isRunning = NativeAudio.start()
                            if (isRunning) {
                                diagnosticReport.start()
                                error = null
                                exportMessage = null
                            } else error = "Não foi possível iniciar a captura de áudio."
                        } else permissionLauncher.launch(Manifest.permission.RECORD_AUDIO)
                    },
                    modifier = Modifier.fillMaxWidth(),
                ) { Text(if (isRunning) "Parar análise" else "Iniciar análise") }

                Card(
                    Modifier.fillMaxWidth(),
                    colors = CardDefaults.cardColors(containerColor = Color(0xFF1A2528)),
                ) {
                    Column(Modifier.padding(16.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
                        Text("RELATÓRIO DE DIAGNÓSTICO", style = MaterialTheme.typography.titleMedium)
                        Text(
                            "Registra métricas numéricas durante a análise. Nenhum áudio ou gravação de voz é armazenado.",
                            style = MaterialTheme.typography.bodySmall, color = Color.LightGray,
                        )
                        Text("Amostras coletadas: ${diagnosticReport.sampleCount}", style = MaterialTheme.typography.bodySmall)
                        Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                            OutlinedButton(
                                enabled = !isRunning && diagnosticReport.sampleCount > 0,
                                onClick = {
                                    pendingExport = diagnosticReport.toJson(context)
                                    jsonExportLauncher.launch("vocal-diagnostics.json")
                                },
                                modifier = Modifier.weight(1f),
                            ) { Text("Exportar JSON") }
                            OutlinedButton(
                                enabled = !isRunning && diagnosticReport.sampleCount > 0,
                                onClick = {
                                    pendingExport = diagnosticReport.toCsv()
                                    csvExportLauncher.launch("vocal-diagnostics.csv")
                                },
                                modifier = Modifier.weight(1f),
                            ) { Text("Exportar CSV") }
                        }
                        exportMessage?.let { Text(it, color = Color(0xFF7CDBD2), style = MaterialTheme.typography.bodySmall) }
                    }
                }

                Text(
                    "Leitura experimental de frequência fundamental. Ainda não é uma avaliação vocal nem uma classificação de técnica.",
                    style = MaterialTheme.typography.bodySmall, color = Color.Gray,
                )
            }
        }
    }
}

private fun saveExport(uri: Uri?, content: String, context: android.content.Context, onResult: (String) -> Unit) {
    if (uri == null) {
        onResult("Exportação cancelada.")
        return
    }
    runCatching {
        context.contentResolver.openOutputStream(uri)?.bufferedWriter(Charsets.UTF_8)?.use { it.write(content) }
            ?: error("Não foi possível abrir o destino escolhido.")
    }.onSuccess {
        onResult("Relatório salvo. Anexe o arquivo nesta conversa para análise.")
    }.onFailure {
        onResult("Falha ao salvar o relatório: ${it.localizedMessage ?: "erro desconhecido"}")
    }
}

@Composable
private fun MetricRow(label: String, value: String) {
    Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween) {
        Text(label, color = Color.LightGray, style = MaterialTheme.typography.bodyMedium)
        Text(value, style = MaterialTheme.typography.bodyMedium)
    }
}
