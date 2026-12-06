/*
 * Lector (validador) de billetes con salida de pulsos, chip personalizado
 * para Wokwi.
 *
 * Se comporta como un validador real configurado para colones: cada botón del
 * circuito representa un billete que se mete en la boca del lector.
 *
 * - Con 12 V en su entrada (relé del GPIO 18), acepta el billete y envía por
 *   PULSOS un pulso en LOW por cada ₡1000 (1 para ₡1000 ... 20 para ₡20 000).
 *   En los validadores reales ese valor se fija con interruptores DIP; aquí es
 *   el atributo "colonesPorPulso".
 * - Sin alimentación no jala el billete: lo devuelve y no envía nada.
 * - Atiende un billete a la vez; los demás esperan en fila.
 */
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

#define BILLETES 5
#define FILA 8
#define PAUSA_ENTRE_BILLETES_MS 500  // Más que los 300 ms con que el ESP32 da un billete por terminado
#define REBOTE_MS 20  // Los botones de Wokwi no rebotan; un lector real no recibe billetes tan seguidos

typedef enum { LIBRE, PULSO_BAJO, PULSO_ALTO, PAUSA } paso_t;

typedef struct chip chip_t;

typedef struct {
  chip_t *chip;
  int billete;
} boton_t;

struct chip {
  pin_t alimentacion, pulsos;
  pin_t entradas[BILLETES];
  boton_t botones[BILLETES];
  uint64_t ultimo_toque_us[BILLETES];
  uint32_t attr_ancho, attr_colones_por_pulso;
  timer_t reloj;
  paso_t paso;
  int pulsos_restantes;
  int fila[FILA];
  int inicio, en_fila;
};

static const char *PINES[BILLETES] = {"B1000", "B2000", "B5000", "B10000", "B20000"};
static const int VALORES[BILLETES] = {1000, 2000, 5000, 10000, 20000};

static void esperar(chip_t *chip, uint32_t ms) {
  timer_start(chip->reloj, ms * 1000, false);
}

static void siguiente_billete(chip_t *chip) {
  if (chip->en_fila == 0) {
    chip->paso = LIBRE;
    return;
  }
  int billete = chip->fila[chip->inicio];
  chip->inicio = (chip->inicio + 1) % FILA;
  chip->en_fila--;

  uint32_t por_pulso = attr_read(chip->attr_colones_por_pulso);
  if (!pin_read(chip->alimentacion) || por_pulso == 0) {
    printf("[Lector] Billete de ₡%d devuelto (lector sin 12 V)\n", VALORES[billete]);
    chip->paso = PAUSA;
    esperar(chip, PAUSA_ENTRE_BILLETES_MS);
    return;
  }
  chip->pulsos_restantes = VALORES[billete] / por_pulso;
  pin_write(chip->pulsos, LOW);
  chip->paso = PULSO_BAJO;
  esperar(chip, attr_read(chip->attr_ancho));
}

static void al_reloj(void *datos) {
  chip_t *chip = datos;
  switch (chip->paso) {
    case PULSO_BAJO:
      pin_write(chip->pulsos, HIGH);
      chip->pulsos_restantes--;
      if (chip->pulsos_restantes > 0) {
        chip->paso = PULSO_ALTO;
        esperar(chip, attr_read(chip->attr_ancho));
      } else {
        chip->paso = PAUSA;
        esperar(chip, PAUSA_ENTRE_BILLETES_MS);
      }
      break;
    case PULSO_ALTO:
      pin_write(chip->pulsos, LOW);
      chip->paso = PULSO_BAJO;
      esperar(chip, attr_read(chip->attr_ancho));
      break;
    case PAUSA:
    case LIBRE:
      siguiente_billete(chip);
      break;
  }
}

static void al_meter_billete(void *datos, pin_t pin, uint32_t valor) {
  boton_t *boton = datos;
  chip_t *chip = boton->chip;
  uint64_t ahora = get_sim_nanos() / 1000;
  if (ahora - chip->ultimo_toque_us[boton->billete] < REBOTE_MS * 1000) {
    return;
  }
  chip->ultimo_toque_us[boton->billete] = ahora;
  if (chip->en_fila == FILA) {
    printf("[Lector] Ocupado, billete de ₡%d ignorado\n", VALORES[boton->billete]);
    return;
  }
  chip->fila[(chip->inicio + chip->en_fila) % FILA] = boton->billete;
  chip->en_fila++;
  if (chip->paso == LIBRE) {
    chip->paso = PAUSA;
    esperar(chip, 1);
  }
}

void chip_init(void) {
  chip_t *chip = calloc(1, sizeof(chip_t));
  chip->alimentacion = pin_init("12V", INPUT_PULLDOWN);
  chip->pulsos = pin_init("PULSOS", OUTPUT_HIGH);
  chip->attr_ancho = attr_init("anchoPulsoMs", 50);
  chip->attr_colones_por_pulso = attr_init("colonesPorPulso", 1000);

  const timer_config_t reloj = {.callback = al_reloj, .user_data = chip};
  chip->reloj = timer_init(&reloj);

  for (int billete = 0; billete < BILLETES; billete++) {
    chip->entradas[billete] = pin_init(PINES[billete], INPUT_PULLUP);
    chip->botones[billete] = (boton_t){.chip = chip, .billete = billete};
    const pin_watch_config_t vigilar = {
        .edge = FALLING, .pin_change = al_meter_billete, .user_data = &chip->botones[billete]};
    pin_watch(chip->entradas[billete], &vigilar);
  }
  printf("[Lector] Lector de billetes listo\n");
}
