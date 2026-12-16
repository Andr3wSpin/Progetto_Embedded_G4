/**
 * battery.h - Lettura tensione batteria su STM32G474 (ADC1 + DMA + VREFINT)
 *
 * Hardware:
 *   BAT+ -> fusibile -> R1 220k -> PA0 -> R2 51k -> GND
 *   BAT- in comune con GND della scheda
 *
 * CubeMX, ADC1 (obbligatorio, la libreria si basa su questo ordine):
 *   Mode:
 *   - IN1: IN1 Single-ended
 *   - Vrefint Channel: spuntato (in fondo alla lista Mode)
 *   Parameter Settings:
 *   - ADCs Common Settings, Mode:  Independent mode
 *   - Clock Prescaler:             Synchronous clock mode divided by 4
 *   - Resolution 12 bit, Data Alignment right
 *   - Number Of Conversion = 2     (Scan Conversion Mode diventa Enabled da solo)
 *       Rank 1: Channel 1 (PA0),   Sampling Time 640.5 Cycles
 *       Rank 2: Channel Vrefint,   Sampling Time 640.5 Cycles
 *   - Continuous Conversion Mode:  Enabled
 *   - DMA Continuous Requests:     Enabled
 *   - Low Power Auto Wait:         Disabled
 *   - End Of Conversion Selection: End of sequence of conversion
 *   - Overrun behaviour:           Overrun data overwritten
 *   DMA Settings:
 *   - Add -> ADC1, Mode Circular, Data Width Half Word / Half Word
 *   NVIC Settings:
 *   - DMA1 Channel1: lasciare com'e' (gli interrupt TC/HT li spegne Battery_Init)
 *   - ADC1_2 global interrupt: disattivato
 *   Project Manager -> Advanced Settings:
 *   - MX_DMA_Init() deve essere PRIMA di MX_ADC1_Init()
 *
 * Uso:
 *   Battery_Init() una volta (usa hadc1), poi Battery_Read() da qualsiasi task.
 *   Battery_Read() e' rientrante: usa solo variabili locali e legge
 *   il buffer DMA, quindi non servono mutex.
 *   In main.c le chiamate vanno dentro le sezioni USER CODE BEGIN/END,
 *   altrimenti CubeMX le cancella quando rigeneri il codice.
 *
 * Verifica (Live Expressions):
 *   - raw_vref circa 1500 e vdda_mV circa 3300: Vrefint e rank corretti
 *   - raw_vref uguale a raw_bat e vbat_mV fisso circa 5,7 V:
 *     c'e' una sola conversione, manca Vrefint o Number Of Conversion = 2
 *   - PA0 a GND: raw_bat circa 0
 *
 * Taratura:
 *   BATTERY_GAIN_DEFAULT nuovo = attuale x mV multimetro / vbat_mV letti
 */
#ifndef BATTERY_H
#define BATTERY_H

#include "stm32g4xx_hal.h"
#include <stdint.h>

/* Quante sequenze (batteria + VREFINT) vengono mediate per ogni lettura */
#define BATTERY_AVG_SAMPLES   16U

/* Guadagno del partitore x1000: (R1 + R2) / R2 = 271 / 51 = 5.314 */
#define BATTERY_GAIN_DEFAULT  5314U

typedef struct {
    uint32_t vbat_mV;   /* tensione batteria */
    uint32_t vdda_mV;   /* alimentazione analogica reale (circa 3300) */
    uint16_t raw_bat;   /* media grezza canale batteria, 0-4095 */
    uint16_t raw_vref;  /* media grezza VREFINT, 0-4095 */
} Battery_Reading_t;

/**
 * Calibra l'ADC e avvia la conversione continua in DMA.
 * Chiamare una volta, prima dello scheduler o all'inizio del task.
 * Usa hadc1 e il guadagno BATTERY_GAIN_DEFAULT.
 */
HAL_StatusTypeDef Battery_Init(void);

/**
 * Riempie *out con l'ultima lettura mediata.
 * HAL_OK    = lettura valida
 * HAL_BUSY  = buffer DMA non ancora pieno (meno di 1 ms dopo l'init)
 * HAL_ERROR = libreria non inizializzata o puntatore nullo
 */
HAL_StatusTypeDef Battery_Read(Battery_Reading_t *out);

/**
 * Taratura: gain nuovo = gain attuale x mV multimetro / vbat_mV letti
 */
void     Battery_SetGain(uint32_t gain_x1000);
uint32_t Battery_GetGain(void);

#endif /* BATTERY_H */
