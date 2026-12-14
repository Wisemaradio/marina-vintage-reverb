# Marina Vintage Reverb — 0.1.0 (prototipo)

Plugin de reverberación original para locución, diseñado para Windows x64 y hosts VST3 como Cantabile. No utiliza código ni archivos de Valhalla. No contiene un temporizador de demo, activación comercial ni comunicación de red. El motor es una red de ocho líneas de retardo realimentadas mediante una matriz ortogonal Hadamard, difusión all-pass, modulación y filtros. Los modos Chamber, Room, Plate y Hall son variaciones de la red, no reproducciones de algoritmos comerciales. Los colores son variaciones del amortiguamiento de agudos.

## Compilar en GitHub
1. Crear un repositorio nuevo `marina-vintage-reverb` (preferiblemente privado durante pruebas).
2. Extraer el ZIP de fuentes. Cargar CMakeLists.txt, README.md, Source, tests y .github/workflows/build-windows.yml en la raíz; si la carpeta oculta .github no aparece en la carga web, crear el archivo con esa ruta desde Add file > Create new file y copiar su contenido. Se puede cargar todo mediante Git o GitHub Desktop.
3. En Actions, abrir `Compilar Marina VST3 Windows x64` y pulsar Run workflow si no se inició automáticamente.
4. Cuando termine correctamente, descargar el artefacto Marina-Vintage-Reverb-Windows-x64. Descomprimir los ZIP hasta obtener la carpeta completa `Marina Vintage Reverb.vst3`.
5. Copiar esa carpeta completa a `C:\Program Files\Common Files\VST3`. Reescanear plugins en Cantabile y agregar Marina Vintage Reverb. No renombrar ni extraer el binario interno por separado.

## Preset inicial: Marina FM Professional
Mix 6%, pre-delay 20 ms, decay 1.20 s, size 100%, diffusion 100%, width 100%, low cut 120 Hz, high cut 6000 Hz, modulation depth 10%, rate 1.50 Hz, Plate, Modern.
Referencia acústica: HighFreq 5500 Hz, HighShelf -24 dB, BassFreq 300 Hz, BassMult 1.20x, Attack 50%, Early/Late 100%. El motor actual no ofrece controles independientes para estos parámetros; la difusión global y el filtrado son aproximaciones, no equivalencias exactas.

Si el retorno de efectos está en paralelo con el micrófono seco de la consola, usar Mix 100% y empezar con el fader de retorno abajo; subirlo lentamente. Evitar reenviar el retorno al bus que alimenta el plugin. En una cadena en serie usar Mix bajo (5–12%). Probar fuera del aire antes de utilizarlo en emisión. Los parámetros se guardan con el estado del host. No hay selector de presets adicional todavía.

## Estado y limitaciones
El motor DSP independiente tiene pruebas de impulso y señal continua; el VST3, su GUI y su integración con Cantabile todavía necesitan compilarse y probarse en Windows. No se afirma equivalencia acústica exacta con VintageVerb. Cambios bruscos de modo/tamaño pueden producir artefactos: ajustar fuera del aire. No incluye delay de eco independiente ni limitador. No se ha medido CPU en el PC de emisión.

## Licencia
Código fuente del proyecto bajo AGPL-3.0-only: https://www.gnu.org/licenses/agpl-3.0.html . Dependencia JUCE 8.0.8, con licencia dual AGPLv3/comercial: https://github.com/juce-framework/JUCE/blob/8.0.8/LICENSE.md . Cumplir las condiciones AGPL, incluyendo las obligaciones de proporcionar código fuente cuando apliquen. Para distribución o uso que no cumpla AGPL, puede requerirse una licencia comercial de JUCE. VST es marca de Steinberg. Este proyecto no está afiliado a Valhalla DSP.
