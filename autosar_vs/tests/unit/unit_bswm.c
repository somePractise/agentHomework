/* unit_bswm.c - minimal unit test for BswM rule evaluation */
#include <stdio.h>
#include <assert.h>
#include "../src/Det.h"
#include "../src/CanSM/CanSM.h"
#include "../src/ComM/ComM.h"
#include "../src/BswM/BswM.h"

/* Define a simple configuration with one network and one rule that
   triggers CanSM request to FULL_COMMUNICATION when requested mode matches. */
static const BswM_ActionItemType g_bswm_actions[] = {
    { .Action = BSWM_ACTION_CANSM_REQUEST_MODE, .Param = BSWM_MODE_FULL_COMMUNICATION }
};

static const BswM_ActionListType g_bswm_actionlist = {
    .Actions = g_bswm_actions,
    .ActionCount = 1u
};

static const BswM_RuleType g_bswm_rules[] = {
    { .Network = 0u, .RequestedMode = BSWM_MODE_FULL_COMMUNICATION, .CurrentState = BSWM_STATE_INVALID, .ActionList = &g_bswm_actionlist }
};

static const BswM_ConfigType g_bswm_config = {
    .NetworkCount = 1u,
    .Rules = g_bswm_rules,
    .RuleCount = 1u
};

int main(void)
{
    Det_Init();
    CanSM_Init(NULL);
    ComM_Init(NULL);

    /* Initialize BswM with our local config */
    BswM_Init(&g_bswm_config);

    /* Request FULL communication for network 0; this should evaluate rules
       and call CanSM/ComM without producing Det errors. */
    BswM_RequestMode(0u, BSWM_MODE_FULL_COMMUNICATION);

    /* Run main function to ensure rule reevaluation is safe */
    BswM_MainFunction();

    if (Det_GetErrorCount() != 0u) {
        Det_ErrorType e = Det_GetLastError();
        printf("Det reported error: module=%u api=%u err=%u\n", (unsigned)e.ModuleId, (unsigned)e.ApiId, (unsigned)e.ErrorId);
        return 1;
    }

    puts("unit_bswm: PASS");
    return 0;
}
