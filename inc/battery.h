#ifndef BATTERY_H
#define BATTERY_H

#include "hal/adc_types.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"
#include <stdbool.h>
#include "driver/gpio.h"
#include <stdint.h>

// Configuração da bateria (ajuste conforme seu hardware)
#define BATTERY_MAX_VOLTAGE 4.2     // Voltagem máxima (bateria cheia)
#define BATTERY_MIN_VOLTAGE 3.0     // Voltagem mínima (bateria vazia)
#define ADC_SAMPLES 10              // Número de amostras para média
#define BATTERY_CHANNEL ADC_CHANNEL_7
#define PIN_CHANNEL GPIO_NUM_35

void battery_init();
esp_err_t battery_read_percentage(float *level);

#endif

