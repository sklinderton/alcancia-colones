# Alcancía inteligente de colones

Proyecto del curso Interacción Persona-Máquina. Una alcancía con ESP32 que reconoce cada moneda y billete costarricense, lo guarda y muestra el saldo en el teléfono desde cualquier lugar, para que el efectivo deje de ser dinero olvidado.

**App:** <https://sklinderton.github.io/alcancia-colones/>

## Justificación desde IPM

### Problema

El proyecto nace de un problema propio. Cuando pago en efectivo, el vuelto llega en monedas, y esas monedas terminan sueltas en la mesa del cuarto o dentro de una alcancía. En los dos casos pasa lo mismo: **no sé cuánto dinero tengo**.

Lo único que se puede hacer es levantar la alcancía y sentir que pesa, pero el peso engaña porque no dice qué monedas hay. Con los pesos de las monedas usados en el proyecto, un kilo de monedas de ₡10 son unas 410 monedas, cerca de **₡4100**; un kilo de monedas de ₡500 son unas 95, cerca de **₡47 600**. La misma alcancía "pesada" puede valer casi doce veces más o menos según las monedas que tenga.

### Contexto

Hoy casi todo se paga de forma electrónica, con SINPE Móvil o tarjeta, y en esos pagos el banco muestra el saldo y cada movimiento al instante. El efectivo quedó de lado: se usa menos, incomoda más y, sobre todo, es el único dinero del que **no hay ningún registro**. Las monedas del vuelto se vuelven plata olvidada. La alcancía le da al efectivo la misma visibilidad que ya tiene el dinero digital.

### Usuario objetivo

Cualquier persona que todavía recibe vuelto en efectivo, no solo estudiantes universitarios: personas que trabajan, familias que ahorran en monedas o quien quiera juntar para una meta concreta. No hace falta saber de tecnología: se usa igual que una alcancía normal. El primer usuario es el autor, un estudiante universitario que acumula monedas sin saber cuánto suman.

### Diseño de la interfaz

| Decisión de diseño | Principio de IPM |
|---|---|
| Se echa la moneda o el billete como siempre, sin botones ni pasos previos | Interacción tangible: no cambia un hábito que la persona ya tiene |
| Pantalla, sonido y luz confirman al instante cuánto entró y el total | Retroalimentación inmediata y visibilidad del estado del sistema |
| Lo que el monedero no reconoce sale por la devolución; si no se puede registrar, los lectores se apagan | Prevención de errores: mejor devolver que contar mal |
| La app muestra saldo, meta, desglose por denominación y movimientos, como la app de un banco | Consistencia con un modelo mental conocido |
| Monedas y billetes se reconocen por su forma y su valor en pantalla | Reconocimiento antes que recuerdo |
| "Hacer retiro" registra lo que se saca y abre la cerradura en un solo paso | Eficiencia y control del usuario |
| "Empezar sin cuenta" y la alcancía virtual permiten usarla sin GitHub ni Wokwi | Baja barrera de entrada: cualquier persona puede probarla desde su teléfono |
| La meta se cambia cuando se quiera y el ahorro puede pasarla | Libertad y control del usuario |
| Gráficos de cuándo se ahorra y cuándo se llegará a la meta | Convertir los datos en información útil para decidir |

### Ventajas frente a otras soluciones

| Solución | Limitación | Esta alcancía |
|---|---|---|
| Dejar las monedas en la mesa | Se pierden y no se sabe cuánto hay | Todo queda guardado y contado |
| Alcancía tradicional | Hay que romperla o vaciarla para contar | El saldo se ve en el teléfono en todo momento |
| Pesar la alcancía | El peso no dice el valor | Cuenta cada denominación por separado |
| Contar a mano | Lento y con errores | Cuenta automáticamente al entrar |
| Anotar en una app de presupuesto | Depende de acordarse de anotar, y se abandona | El registro es automático |
| Alcancía contadora con pantalla | Muestra un total, pero sin historial ni acceso remoto | Historial en la nube, acceso desde cualquier lugar y análisis |

Acepta las monedas en circulación (₡10, ₡25, ₡50, ₡100 y ₡500) y los billetes de ₡1000, ₡2000, ₡5000, ₡10 000 y ₡20 000.

## Arquitectura

```mermaid
flowchart TB
    U([Persona])
    subgraph Dispositivo
        direction LR
        L[Monedero y<br/>lector de billetes] -->|pulsos| E[ESP32<br/>pantalla · sonido · cerradura]
        V[Alcancía virtual<br/>en el teléfono]
    end
    subgraph Nube["Nube · Supabase"]
        direction LR
        F[Edge Function<br/>dispositivo] -->|guarda| D[(Postgres<br/>eventos · interacciones · encuestas)]
        D --> R[Realtime]
    end
    A[App web<br/>saldo · retiros · meta · opinión]
    P[Cuaderno de Python<br/>Monte Carlo · Isolation Forest · SUS]
    U -->|echa dinero| L
    U -->|indica cuánto guarda| V
    U <-->|usa| A
    E -->|HTTPS + clave| F
    V -->|HTTPS + clave| F
    F -.->|saldo y orden de abrir| E
    R -->|saldo en vivo| A
    A -->|retiros, tiempos, SUS| D
    D -->|CSV anónimo| P
```

| Pieza | Comunicación | Almacenamiento |
|---|---|---|
| ESP32 o alcancía virtual | HTTPS a la Edge Function, con la clave del dispositivo; cola local con reintentos | Cola en memoria (ESP32) o en el navegador (virtual) |
| Edge Function `dispositivo` | Valida la clave, guarda los eventos y responde saldo y órdenes | — |
| Postgres | Políticas RLS: cada alcancía solo la ve su propietario | Tablas `eventos`, `interacciones`, `encuestas`, `alcancias`, `dispositivos`, `comandos` |
| App web | API de Supabase con la sesión del usuario y Realtime para ver el saldo en vivo | Sesión y alcancía virtual en el navegador |
| Análisis | `descargar_eventos.py` baja las tablas sin nombres ni ids | CSV en `alcancia-analisis/datos/` |

1. El monedero o el lector de billetes reconoce lo que entra y envía pulsos; el ESP32 los cuenta y sabe qué fue. Sin la alcancía física, la alcancía virtual de la app hace lo mismo desde el teléfono.
2. El evento entra a una cola local y se envía a la Edge Function `dispositivo`. Si no hay internet, se reintenta; el id de cada evento evita duplicados.
3. Postgres guarda el evento y calcula el saldo. Las políticas RLS limitan cada alcancía a su propietario.
4. La app recibe el cambio en vivo. Sus órdenes, como abrir, llegan al ESP32 en la siguiente sincronización. También guarda cuánto tarda la persona en cada tarea y sus respuestas al cuestionario SUS.
5. El cuaderno de Python descarga las tablas y responde la pregunta del proyecto (ver "Análisis de datos").

## Estructura

| Carpeta | Contenido |
|---|---|
| `alcancia-wokwi/` | Firmware y circuito de Wokwi |
| `alcancia-nube/` | Base de datos, Edge Function y pruebas |
| `alcancia-app/` | App web instalable |
| `alcancia-analisis/` | Cuaderno de análisis de datos y descarga de la base de datos |

## Probar el circuito en Wokwi

Crea un proyecto ESP32 en [Wokwi](https://wokwi.com/projects/new/esp32) y copia `sketch.ino`, `diagram.json`, `libraries.txt` y los cuatro archivos de los chips: `ch926.chip.c`, `ch926.chip.json`, `validador.chip.c` y `validador.chip.json` (en el editor: flecha junto a las pestañas → **New file...**).

Wokwi no trae monedero ni lector de billetes, así que el proyecto los agrega como **chips personalizados** que se comportan como los reales: reciben la moneda o el billete, lo reconocen y envían los mismos pulsos por los mismos pines. Por eso el firmware de Wokwi es el mismo que va en el aparato real. En el circuito:

- **Monedero CH-926** (chip): los botones de moneda son las monedas que entran por la ranura, una por canal (A = ₡10 … E = ₡500). Envía por `COIN` al GPIO 16 1 pulso para ₡10, 2 para ₡25, 3 para ₡50, 4 para ₡100 y 5 para ₡500; el LED amarillo **Pulsos monedas** los muestra. El botón rojo **Moneda desconocida** es una moneda que no reconoce: cae por la salida de rechazo y su pin `RECHAZO` avisa al GPIO 34, igual que el sensor IR del aparato real.
- **Lector de billetes** (chip): los botones azules son los billetes. Envía por `PULSOS` al GPIO 39 1 pulso por cada ₡1000 (atributo `colonesPorPulso`, que en los lectores reales se fija con interruptores DIP); el LED azul **Pulsos billetes** los muestra.
- Los dos chips reciben los "12 V" del relé del GPIO 18 (LED blanco **Lectores 12 V**). Si la cola de eventos se llena sin internet, el ESP32 los apaga: el monedero manda todo a la devolución y el lector devuelve el billete.
- Cada chip atiende una moneda o billete a la vez, como los reales; si se tocan varios seguidos esperan en fila. El ESP32 separa cada tren de pulsos aunque esté ocupado hablando con la nube.
- La cerradura (LED naranja) se abre desde la app con **Hacer retiro**.

En el aparato real los botones no existen: las monedas y billetes entran físicamente a los lectores.

## Monedero programable

El peso y la densidad de una misma moneda cambian según el año de acuñación, así que pesarla no alcanza para distinguirla. Por eso el diseño usa un monedero programable tipo CH-926, el mismo de las máquinas de peluches. El monedero mide cada moneda al pasar y se entrena con muestras reales, así que se le pueden enseñar monedas de varios años.

| Canal | Moneda | Pulsos |
|---|---|---|
| A | ₡10 | 1 |
| B | ₡25 | 2 |
| C | ₡50 | 3 |
| D | ₡100 | 4 |
| E | ₡500 | 5 |
| F | Libre | 6 |

- Entrena cada canal con unas 20 monedas de años distintos. Si una denominación tiene emisiones muy diferentes, entrena el canal F con la otra emisión y agrega `{6, índice}` a `CANALES` en `sketch.ino`.
- Configura los pulsos en modo medio (50 ms) y la salida en NO.
- Revisa que el diámetro de la ₡500 quepa en el rango del monedero.

## Lector de billetes

Los billetes entran por un lector (validador) de billetes con salida de pulsos, configurado para enviar 1 pulso por cada ₡1000: 1 para ₡1000, 2 para ₡2000, 5 para ₡5000, 10 para ₡10 000 y 20 para ₡20 000. El firmware los cuenta en una línea aparte de la del monedero.

Los billetes no se pueden distinguir por peso ni tamaño como las monedas, así que el lector los reconoce con sensores ópticos, infrarrojos, UV y magnéticos, comparando contra los datos de cada billete que carga el fabricante. Hay dos caminos:

| Opción | Cómo reconoce los colones | Ventaja | Pendiente |
|---|---|---|---|
| Validador comercial (por ejemplo Suzohapp BB300, ITL NV9/NV10, TB74) | Archivo de moneda del fabricante; el BB300 lista los billetes de colones, incluida la serie 2018 | También detecta billetes falsos | Confirmar con el proveedor el archivo de colones y la salida de pulsos |
| Lector propio con cámara (ESP32-S3 con cámara, rodillos y sensor IR de entrada) | Modelo de visión entrenado con fotos de los billetes de Costa Rica (por ejemplo con Edge Impulse) | Barato y se entrena con los billetes nuevos | Reconoce el valor pero no autentica; bastante para una alcancía personal |

En los dos casos el ESP32 recibe lo mismo: un tren de pulsos por billete, que es lo que simula el chip de Wokwi.

## Configurar el dispositivo real

Copia `alcancia-wokwi/secretos.ejemplo.h` como `secretos.h` y complétalo. Ese archivo está excluido del repositorio. En `sketch.ino` cambia `MODO_SIMULACION` a `false`.

| Componente | Conexión |
|---|---|
| Monedero programable CH-926 (6 monedas, 12 V) | Salida COIN → optoacoplador PC817 → GPIO 16 |
| Lector de billetes con salida de pulsos (12 V), configurado a 1 pulso por ₡1000 | Salida de pulsos → optoacoplador PC817 → GPIO 39 |
| Fuente de 12 V, 3 A | Monedero, lector de billetes y cerradura |
| Convertidor reductor de 12 V a 5 V (LM2596 o MP1584) | Alimenta el ESP32 |
| Módulo de relé de 2 canales | Canal 1: cerradura (GPIO 23). Canal 2: alimentación del monedero y del lector de billetes (GPIO 18) |
| Cerradura solenoide de 12 V | Relé canal 1 |
| Sensor IR FC-51 en la salida de rechazo | GPIO 34 |
| Pantalla OLED SSD1306 | SDA GPIO 21, SCL GPIO 22 |
| Buzzer pasivo | GPIO 19 |
| LED verde y LED rojo con resistencias de 220 Ω | GPIO 13 y GPIO 5 |

El optoacoplador separa la salida del monedero, que trabaja a 12 V, de los 3,3 V del ESP32. En estos monederos la compuerta queda del lado de la devolución cuando no tienen alimentación; hay que confirmarlo con el modelo que se consiga.

## Análisis de datos

La tabla `eventos` de Supabase guarda cada depósito, moneda devuelta, apertura y retiro con su denominación, cantidad, fecha y origen. La app carga ese historial y calcula en [`analisis.js`](alcancia-app/analisis.js):

| Análisis | Qué muestra |
|---|---|
| Ahorro en el tiempo | Saldo al cierre de cada día y la línea de la meta |
| Proyección a la meta | Fecha estimada según el ahorro neto de las últimas 4 semanas, punteada en el gráfico |
| Cuándo ahorras | Monedas por día de la semana y la hora con más depósitos |
| Depósitos y retiros | Total depositado, total retirado y qué porcentaje se sacó |
| Monedas devueltas | Porcentaje que rechaza el monedero; arriba del 5 % sugiere volver a entrenarlo |

Sin `url` en `config.js` la app abre en modo demostración con ocho semanas de datos de ejemplo.

## Alcancía virtual

Para que cualquier persona pueda usarla sin la alcancía física ni Wokwi, la app tiene **Echar dinero**: una pantalla donde se indica cuántas monedas y billetes de cada tipo se guardan, con − y + o escribiendo el número, y se guardan todos de una vez. Hace de ESP32 desde el teléfono: guarda el código y la clave del dispositivo solo en ese navegador y envía los depósitos a la misma Edge Function, con el mismo formato. Si no hay internet, los guarda y los reenvía después.

Se entra con **Empezar sin cuenta** (inicio de sesión anónimo de Supabase): la alcancía queda ligada a ese teléfono. Con GitHub se puede abrir desde cualquier lugar.

La app se puede instalar en el teléfono con su ícono. La pantalla de inicio explica cómo: en Android con el botón **Instalar la app** o el menú del navegador, y en iPhone desde Safari con **Compartir → Agregar a inicio**. En iPhone conviene instalarla antes de empezar, porque la app instalada no comparte los datos de Safari y la alcancía sin cuenta quedaría en Safari.

Además, la carpeta [`alcancia-analisis/`](alcancia-analisis/) tiene un cuaderno de Python que descarga los eventos de Supabase y responde la pregunta del proyecto: *¿cuánto efectivo acumula una persona sin darse cuenta, cuándo lo ahorra y qué tan rápido llega a su meta?* Usa una simulación Monte Carlo para la fecha de la meta y un modelo de aprendizaje automático (Isolation Forest) para detectar movimientos anómalos.

## Publicar la app

La app se sirve desde la rama `gh-pages`. Para actualizarla:

```bash
git subtree push --prefix alcancia-app origin gh-pages
```

## Mantener la nube activa

El plan gratuito de Supabase pausa el proyecto tras una semana sin uso, y mientras está pausado la app y el ESP32 no pueden conectarse. El workflow [`mantener-supabase.yml`](.github/workflows/mantener-supabase.yml) consulta la base de datos todos los días para evitarlo. Si aun así se pausa, se restaura desde el panel de Supabase con **Restore project**.

## Seguridad

- La clave pública de `config.js` puede estar en el repositorio: las políticas RLS protegen los datos.
- El ESP32 no tiene la clave de servicio; usa una clave propia, guardada como hash.
- Las órdenes de apertura caducan al minuto.
- La Edge Function acepta llamadas desde el navegador (CORS) porque la autoriza la clave del dispositivo, no una sesión.
- El inicio sin cuenta tiene un límite de 30 por hora por IP (`config.toml`).

## Estado actual

- Probado: las 14 pruebas de la nube (incluidos los billetes y las tablas de usabilidad) y monedas enviadas desde Wokwi hasta Supabase.
- Monedero y lector de billetes como chips de Wokwi: probados con una prueba automática. Cinco monedas seguidas mientras el ESP32 estaba ocupado se contaron por separado (1, 2, 3, 4 y 5 pulsos); los billetes de ₡1000, ₡5000 y ₡20 000 dieron 1, 5 y 20 pulsos; la moneda desconocida y las monedas con los lectores apagados salieron por la devolución. Falta probarlo con un CH-926 y un lector de billetes reales.
- El firmware separa cada tren de pulsos en la interrupción (una pausa de 300 ms marca una moneda o billete nuevo), así que dos monedas seguidas no se suman aunque el ESP32 esté esperando a la nube.
- Sin probar: el entrenamiento del monedero con monedas de distintos años y el sensor IR de la devolución.
- Análisis: corrido con los datos reales de 5 personas (312 eventos, 27 tareas medidas, SUS de 98 con 4 respuestas). Las conclusiones de IPM están al final del cuaderno.
- Pendiente: validar el certificado en el ESP32, guardar la cola en memoria persistente y simplificar los retiros con «Retirar todo» y un toque para sacar todas las de un tipo, que es lo que más cuesta en la app. Con la alcancía física, la app deja de pedir los depósitos.
