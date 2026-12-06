/*
 * Monedero programable CH-926, chip personalizado para Wokwi.
 *
 * Se comporta como el monedero real. Cada botón del circuito representa una
 * moneda que entra por la ranura: A a E son los canales entrenados (₡10, ₡25,
 * ₡50, ₡100 y ₡500) y X es una moneda que el monedero no reconoce.
 *
 * - Con 12 V en su entrada (relé del GPIO 18), reconoce la moneda y envía por
 *   COIN tantos pulsos en LOW como su canal: 1 para A ... 5 para E. Es la
 *   salida que en el aparato real pasa por el optoacoplador PC817.
 * - Una moneda desconocida, o cualquier moneda con el monedero apagado, cae
 *   por la salida de rechazo: RECHAZO baja un momento, como el sensor IR FC-51
 *   que vigila esa salida.
 * - Atiende una moneda a la vez (como el real, que tarda unos 0,6 s); las que
 *   llegan mientras tanto esperan en fila.
 */
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

#define CANALES 6        // A, B, C, D, E y X (desconocida)
#define CANAL_DESCONOCIDA 5
#define FILA 8
#define PAUSA_ENTRE_MONEDAS_MS 450  // Más que los 300 ms con que el ESP32 da una moneda por terminada
#define RECHAZO_MS 120
#define REBOTE_MS 20  // Los botones de Wokwi no rebotan; un monedero real no recibe monedas tan seguidas

typedef enum { LIBRE, PULSO_BAJO, PULSO_ALTO, RECHAZANDO, PAUSA } paso_t;

typedef struct chip chip_t;

typedef struct {
  chip_t *chip;
  int canal;
} boton_t;

struct chip {
  pin_t alimentacion, coin, rechazo;
  pin_t canales[CANALES];
  boton_t botones[CANALES];
  uint64_t ultimo_toque_us[CANALES];
  uint32_t attr_ancho;
  timer_t reloj;
  paso_t paso;
  int pulsos_restantes;
  int fila[FILA];
  int inicio, en_fila;
};

static const char *NOMBRES[CANALES] = {"A", "B", "C", "D", "E", "X"};
static const char *MONEDAS[CANALES] = {"₡10", "₡25", "₡50", "₡100", "₡500", "desconocida"};

static void esperar(chip_t *chip, uint32_t ms) {
  timer_start(chip->reloj, ms * 1000, false);
}

static void siguiente_moneda(chip_t *chip) {
  if (chip->en_fila == 0) {
    chip->paso = LIBRE;
    return;
  }
  int canal = chip->fila[chip->inicio];
  chip->inicio = (chip->inicio + 1) % FILA;
  chip->en_fila--;

  if (!pin_read(chip->alimentacion) || canal == CANAL_DESCONOCIDA) {
    printf("[CH-926] Moneda %s a la devolución%s\n", MONEDAS[canal],
           pin_read(chip->alimentacion) ? "" : " (monedero sin 12 V)");
    pin_write(chip->rechazo, LOW);
    chip->paso = RECHAZANDO;
    esperar(chip, RECHAZO_MS);
    return;
  }
  chip->pulsos_restantes = canal + 1;
  pin_write(chip->coin, LOW);
  chip->paso = PULSO_BAJO;
  esperar(chip, attr_read(chip->attr_ancho));
}

static void al_reloj(void *datos) {
  chip_t *chip = datos;
  switch (chip->paso) {
    case PULSO_BAJO:
      pin_write(chip->coin, HIGH);
      chip->pulsos_restantes--;
      if (chip->pulsos_restantes > 0) {
        chip->paso = PULSO_ALTO;
        esperar(chip, attr_read(chip->attr_ancho));
      } else {
        chip->paso = PAUSA;
        esperar(chip, PAUSA_ENTRE_MONEDAS_MS);
      }
      break;
    case PULSO_ALTO:
      pin_write(chip->coin, LOW);
      chip->paso = PULSO_BAJO;
      esperar(chip, attr_read(chip->attr_ancho));
      break;
    case RECHAZANDO:
      pin_write(chip->rechazo, HIGH);
      chip->paso = PAUSA;
      esperar(chip, PAUSA_ENTRE_MONEDAS_MS);
      break;
    case PAUSA:
    case LIBRE:
      siguiente_moneda(chip);
      break;
  }
}

static void al_entrar_moneda(void *datos, pin_t pin, uint32_t valor) {
  boton_t *boton = datos;
  chip_t *chip = boton->chip;
  uint64_t ahora = get_sim_nanos() / 1000;
  if (ahora - chip->ultimo_toque_us[boton->canal] < REBOTE_MS * 1000) {
    return;
  }
  chip->ultimo_toque_us[boton->canal] = ahora;
  if (chip->en_fila == FILA) {
    printf("[CH-926] Ranura llena, moneda %s ignorada\n", MONEDAS[boton->canal]);
    return;
  }
  chip->fila[(chip->inicio + chip->en_fila) % FILA] = boton->canal;
  chip->en_fila++;
  if (chip->paso == LIBRE) {
    chip->paso = PAUSA;  // Arranca en el próximo instante de simulación
    esperar(chip, 1);
  }
}

void chip_init(void) {
  chip_t *chip = calloc(1, sizeof(chip_t));
  chip->alimentacion = pin_init("12V", INPUT_PULLDOWN);
  chip->coin = pin_init("COIN", OUTPUT_HIGH);
  chip->rechazo = pin_init("RECHAZO", OUTPUT_HIGH);
  chip->attr_ancho = attr_init("anchoPulsoMs", 50);  // Interruptor del CH-926: 20, 50 o 100 ms

  const timer_config_t reloj = {.callback = al_reloj, .user_data = chip};
  chip->reloj = timer_init(&reloj);

  for (int canal = 0; canal < CANALES; canal++) {
    chip->canales[canal] = pin_init(NOMBRES[canal], INPUT_PULLUP);
    chip->botones[canal] = (boton_t){.chip = chip, .canal = canal};
    const pin_watch_config_t vigilar = {
        .edge = FALLING, .pin_change = al_entrar_moneda, .user_data = &chip->botones[canal]};
    pin_watch(chip->canales[canal], &vigilar);
  }
  printf("[CH-926] Monedero listo\n");
}
