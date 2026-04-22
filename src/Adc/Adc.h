/**
 * @file Adc.h
 * @brief BSW ADC wrapper — re-exports the MCAL public API.
 *
 * The real Adc contract (types + function signatures) lives in the MCAL
 * at `mcal/TC3xx/Adc/Adc.h`. Both headers used to guard on `ADC_H`, which
 * meant the first include (whichever path hit first) would define the
 * guard and skip the other file's contents entirely — callers of
 * `#include "Adc.h"` saw the BSW stub while the MCAL types stayed hidden.
 * This wrapper now forwards to the MCAL header via a distinct guard so
 * both files coexist.
 */

#ifndef ADC_BSW_H
#define ADC_BSW_H

#include "Std_Types.h"

/* Pull in the MCAL public API (types + function signatures).
 * `ADC_H` is the MCAL header's guard; no duplication here. */
#include "../../mcal/TC3xx/Adc/Adc.h"

#endif /* ADC_BSW_H */
