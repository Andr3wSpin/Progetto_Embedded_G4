/**
 * battery.c - Lettura tensione batteria su STM32G474 (ADC1 + DMA + VREFINT)
 * Vedi battery.h per configurazione CubeMX e collegamenti.
 */
#include "battery.h"
#include "adc.h"   /* hadc1 */

#define SEQ_LEN   2U   /* [0] = batteria, [1] = VREFINT */
#define ADC_FULL  4095ULL

static volatile uint16_t s_buf[BATTERY_AVG_SAMPLES * SEQ_LEN];
static volatile uint32_t s_gain  = BATTERY_GAIN_DEFAULT;
static volatile uint8_t  s_ready = 0;

HAL_StatusTypeDef Battery_Init(void)
{
    ADC_HandleTypeDef *hadc = &hadc1;

    if (hadc->DMA_Handle == NULL) {
        return HAL_ERROR;
    }

    /* La calibrazione va fatta con l'ADC fermo, quindi prima dello start */
    if (HAL_ADCEx_Calibration_Start(hadc, ADC_SINGLE_ENDED) != HAL_OK) {
        return HAL_ERROR;
    }
    if (HAL_ADC_Start_DMA(hadc, (uint32_t *)s_buf,
                          BATTERY_AVG_SAMPLES * SEQ_LEN) != HAL_OK) {
        return HAL_ERROR;
    }

    /* In circolare il DMA non ha bisogno di interrupt:
       li spegniamo per non interrompere la CPU ogni mezzo millisecondo */
    __HAL_DMA_DISABLE_IT(hadc->DMA_Handle, DMA_IT_TC | DMA_IT_HT);

    s_ready = 1U;
    return HAL_OK;
}

HAL_StatusTypeDef Battery_Read(Battery_Reading_t *out)
{
    if (!s_ready || out == NULL) {
        return HAL_ERROR;
    }

    uint32_t sum_bat = 0U;
    uint32_t sum_ref = 0U;

    for (uint32_t i = 0U; i < BATTERY_AVG_SAMPLES; i++) {
        uint16_t ref = s_buf[i * SEQ_LEN + 1U];
        if (ref == 0U) {
            return HAL_BUSY;   /* il DMA non ha ancora riempito il buffer */
        }
        sum_bat += s_buf[i * SEQ_LEN];
        sum_ref += ref;
    }

    /* VDDA reale dalla calibrazione di fabbrica di VREFINT (misurata a 3,0 V) */
    uint32_t vdda_mV = (uint32_t)(((uint64_t)VREFINT_CAL_VREF
                                   * (*VREFINT_CAL_ADDR)
                                   * BATTERY_AVG_SAMPLES) / sum_ref);

    /* Vbat = media_raw x VDDA / 4095 x guadagno partitore */
    uint64_t vbat_mV = ((uint64_t)sum_bat * vdda_mV * s_gain)
                       / (ADC_FULL * BATTERY_AVG_SAMPLES * 1000ULL);

    out->vbat_mV  = (uint32_t)vbat_mV;
    out->vdda_mV  = vdda_mV;
    out->raw_bat  = (uint16_t)(sum_bat / BATTERY_AVG_SAMPLES);
    out->raw_vref = (uint16_t)(sum_ref / BATTERY_AVG_SAMPLES);
    return HAL_OK;
}

void Battery_SetGain(uint32_t gain_x1000)
{
    if (gain_x1000 != 0U) {
        s_gain = gain_x1000;   /* scrittura a 32 bit: atomica su Cortex-M4 */
    }
}

uint32_t Battery_GetGain(void)
{
    return s_gain;
}
