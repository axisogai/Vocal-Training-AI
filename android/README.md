# Android

Aplicativo inicial em Kotlin, Jetpack Compose e C++/Oboe.

## Abrir e compilar
Abra a raiz do repositório no Android Studio com JDK 17 e instale Android SDK Platform 37, NDK 28.2.13676358 e CMake 3.31.6. O workflow `.github/workflows/android-ci.yml` executa a compilação debug e publica o APK como artefato quando o GitHub Actions estiver habilitado.

## Protótipo 01
A tela inicial solicita permissão de microfone e inicia o motor Oboe. A UI apresenta F0 estimada, nota musical, cents, confiança, RMS, pico e taxa de amostragem.

A estimativa de pitch atual usa autocorrelação normalizada em janela curta e é experimental. Ainda não está validada para avaliação de canto, classificação de técnica ou uso como afinador de precisão.
