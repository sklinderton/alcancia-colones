# Guion de la exposición (10 minutos)

Presentación: pitch tipo Shark Tank de 14 diapositivas. Cada diapositiva trae sus notas con el tiempo y lo que hay que decir.

| Tiempo | Diapositiva | Idea |
|---|---|---|
| 0:00–0:30 | ¿Sabes cuánto dinero y menudo tienes…? | Pregunta a la clase y 3 segundos de silencio |
| 0:30–1:30 | El problema | El efectivo es el único dinero sin registro; para quién es |
| 1:30–2:00 | La solución | Echas el dinero y la alcancía lo cuenta; sirve para ir al banco con el dinero contado |
| 2:00–2:30 | Así se vería | Imágenes de concepto del producto terminado |
| 2:30–3:00 | Cómo funciona | Monedero y lector → ESP32 → Supabase → app; Python |
| 3:00–5:00 | Demostración | Wokwi y la app en vivo (pasos abajo) |
| 5:00–5:30 | Tracción | 5 personas, 312 movimientos en Supabase |
| 5:30–6:15 | Hallazgo 1 | Billetes: 15 % de lo que entra, 92 % del dinero |
| 6:15–7:00 | Hallazgo 2 | Sin el aparato, el hábito no se sostiene |
| 7:00–7:45 | Experiencia de uso | SUS 98, el retiro es lo que más cuesta |
| 7:45–8:15 | Competencia | Por qué esta alcancía y no otra |
| 8:15–9:00 | Viabilidad | Piezas que ya se venden; costos de referencia |
| 9:00–9:30 | Hoja de ruta | Mejoras futuras |
| 9:30–10:00 | El trato | Volver a la pregunta y abrir a preguntas |

## Antes de exponer (30 minutos antes)

1. Completar en la diapositiva de viabilidad los dos espacios entre corchetes: el costo del resto de las piezas y el precio de venta.
2. Abrir el proyecto de Wokwi y pegar la clave de la alcancía en la línea 45 (`CLAVE_ALCANCIA`). La clave está en `alcancia-wokwi/secretos.h`. **No guardar el proyecto con la clave.**
3. Darle ▶ una vez para que compile. La fila gratuita de Wokwi tarda cerca de un minuto, y es mejor no esperarla frente a la clase. Revisar que el monitor serie diga «Lista. Echa una moneda o un billete.» y que no diga «Nube respondió 401».
4. Abrir la app (<https://sklinderton.github.io/alcancia-colones/>) con la sesión iniciada, en el teléfono o en otra ventana, y dejarla en la pantalla del saldo.
5. Tener abierto el video de respaldo por si falla el internet o Wokwi.

## Demostración (2 minutos)

1. **Moneda de ₡500:** tocar el botón verde «Moneda 500». El LED amarillo parpadea 5 veces, suena el buzzer y la pantalla suma ₡500.
2. **Billete de ₡1000:** tocar «Billete 1000». El LED azul parpadea una vez y la pantalla suma ₡1000.
3. **Saldo en vivo:** mostrar la app. En unos 10 segundos aparecen los dos depósitos y el saldo nuevo, sin recargar.
4. **Moneda desconocida:** tocar el botón rojo. El monedero la rechaza, sale por la devolución y no se suma nada.
5. **Retiro:** en la app, «Hacer retiro» de la moneda de ₡500. En Wokwi se enciende el LED de la cerradura en la siguiente sincronización.

Si algo no responde en 15 segundos, decir «les muestro la grabación» y pasar al video.

## Después de exponer

1. Borrar la clave de la línea 45 de Wokwi y cerrar sin guardar.
2. Borrar los depósitos de prueba de la demo para que no se mezclen con los datos del estudio.

## Video de respaldo (grabarlo hoy)

1. Preparar todo como en «Antes de exponer», con Wokwi y la app lado a lado en la pantalla.
2. Abrir la grabadora de Windows con **Win + Alt + R** (Xbox Game Bar) o con la Herramienta Recortes en modo video (**Win + Shift + R**).
3. Hacer los 5 pasos de la demostración, narrando en voz alta lo mismo que en vivo. Debe durar unos 2 minutos.
4. Detener la grabación con **Win + Alt + R** otra vez. El video queda en `Videos\Capturas`.
5. Revisar que se vea la pantalla OLED y el saldo de la app, y borrar los depósitos de prueba.

## Evidencias

La carpeta `evidencia/` tiene capturas de las tablas de Supabase (`eventos`, `interacciones`, `encuestas` y el esquema), el circuito en Wokwi y las gráficas del cuaderno de análisis. La carpeta `concepto/` tiene las imágenes de concepto de la alcancía, generadas con IA con los prompts de `prompts_imagenes.md`.
