# Software Unit Tests — Adc

## Objective
Define unit test scope and placeholder cases for the Adc driver.

## Test Strategy
- Start with host-level unit tests for API behavior and parameter validation.
- Use hardware-in-the-loop or integration tests later for electrical/MTB validation.

## Placeholder Test Cases
- `TC_ADC_INIT_01` : Call `Adc_Init()` and expect no crash.
- `TC_ADC_READ_NULL_01` : Call `Adc_ReadChannel(0, NULL)` and expect a non-zero error return.
- `TC_ADC_READ_VALID_01` : Call `Adc_ReadChannel(0, &val)` and expect a 0 return and a sample value (mocked on host).

## Test Notes
- Tests currently serve as build and integration placeholders. Implement mocking and DET integration as next steps.
