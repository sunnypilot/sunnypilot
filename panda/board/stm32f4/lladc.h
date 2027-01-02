#include "lladc_declarations.h"

void adc_init(ADC_TypeDef *adc) {
  // VREFINT reads wrong with VBATE set
  register_set(&(ADC->CCR), ADC_CCR_TSVREFE, 0xC30000U);
  register_set(&(adc->CR2), ADC_CR2_ADON, 0xFF7F0F03U);
}

static uint16_t adc_get_raw(const adc_signal_t *signal) {
  // sample time
  if (signal->channel < 10U) {
    signal->adc->SMPR2 = ((uint32_t) signal->sample_time << (signal->channel * 3U));
  } else {
    signal->adc->SMPR1 = ((uint32_t) signal->sample_time << ((signal->channel - 10U) * 3U));
  }

  // select channel
  signal->adc->JSQR = ((uint32_t) signal->channel << 15U);

  // start conversion
  signal->adc->SR &= ~(ADC_SR_JEOC);
  signal->adc->CR2 |= ADC_CR2_JSWSTART;
  // a stuck ADC reads 0
  uint32_t timeout = 10000U;
  while (((signal->adc->SR & ADC_SR_JEOC) == 0U) && (timeout > 0U)) {
    timeout--;
  }

  return (timeout > 0U) ? (uint16_t)signal->adc->JDR1 : 0U;
}

uint16_t adc_get_mV(const adc_signal_t *signal) {
  return (adc_get_raw(signal) * current_board->avdd_mV) / 4095U;
}

// ADC_SM_2, ADC_SM_3: AVDD from VREFINT has to match the board
void adc_check(uint32_t expected_avdd_mV) {
  // the tick handler reads the harness on the same ADC
  ENTER_CRITICAL();
  uint16_t raw_vrefint = adc_get_raw(&(adc_signal_t){.adc = ADC1, .channel = 17U, .sample_time = SAMPLETIME_480_CYCLES});
  uint32_t avdd_mV = (raw_vrefint != 0U) ? ((uint32_t) *VREFINT_CAL_ADDR * 3300U / raw_vrefint) : 0U;
  if ((avdd_mV <= ((expected_avdd_mV * 9U) / 10U)) || (avdd_mV >= ((expected_avdd_mV * 11U) / 10U))) {
    fault_occurred_value(FAULT_ADC, avdd_mV);
  }
  EXIT_CRITICAL();
}
