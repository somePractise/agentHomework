#include "BswM_Cfg.h"
#include "BswM.h"

static const BswM_ActionItemType BswM_Rule0_Actions[] = {
    { BSWM_ACTION_CANSM_REQUEST_MODE, BSWM_MODE_FULL_COMMUNICATION },
};

static const BswM_ActionItemType BswM_Rule1_Actions[] = {
    { BSWM_ACTION_CANSM_REQUEST_MODE, BSWM_MODE_NO_COMMUNICATION },
};

static const BswM_ActionItemType BswM_Rule2_Actions[] = {
    { BSWM_ACTION_CANSM_REQUEST_MODE, BSWM_MODE_NO_COMMUNICATION },
};


static const BswM_ActionListType BswM_ActionLists[] = {
    { BswM_Rule0_Actions, (uint8)(sizeof(BswM_Rule0_Actions) / sizeof(BswM_Rule0_Actions[0])) },
    { BswM_Rule1_Actions, (uint8)(sizeof(BswM_Rule1_Actions) / sizeof(BswM_Rule1_Actions[0])) },
    { BswM_Rule2_Actions, (uint8)(sizeof(BswM_Rule2_Actions) / sizeof(BswM_Rule2_Actions[0])) },
};

static const BswM_RuleType BswM_Rules[] = {
    { 0u, BSWM_MODE_FULL_COMMUNICATION, BSWM_STATE_INVALID, &BswM_ActionLists[0] },
    { 0u, BSWM_MODE_NO_COMMUNICATION, BSWM_STATE_INVALID, &BswM_ActionLists[1] },
    { 0u, BSWM_MODE_SHUTDOWN, BSWM_STATE_INVALID, &BswM_ActionLists[2] },
};

const BswM_ConfigType BswM_Config = {
    BSWM_MAX_NETWORKS,
    BswM_Rules,
    (uint8)(sizeof(BswM_Rules) / sizeof(BswM_Rules[0]))
};
