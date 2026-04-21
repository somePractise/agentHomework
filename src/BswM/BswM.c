/**
 * @file BswM.c
 * @brief Basic Software Mode Manager - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module BswM
 */

#include "BswM.h"
#include "BswM_Cfg.h"
#include "Det.h"
#include "CanSM.h"
#include "ComM.h"

/* Internal state */
static boolean BswM_Initialized = FALSE;
static BswM_StateType BswM_NetworkState[BSWM_MAX_NETWORKS];
static BswM_ModeType BswM_RequestedMode[BSWM_MAX_NETWORKS];
static boolean BswM_RuleActive[BSWM_MAX_RULES];
static const BswM_ConfigType* BswM_ConfigPtr = NULL_PTR;

static uint8 BswM_GetNetworkCount(void)
{
    if (BswM_ConfigPtr == NULL_PTR) {
        return 0u;
    }

    if (BswM_ConfigPtr->NetworkCount > BSWM_MAX_NETWORKS) {
        return BSWM_MAX_NETWORKS;
    }

    return BswM_ConfigPtr->NetworkCount;
}

static uint8 BswM_GetRuleCount(void)
{
    if (BswM_ConfigPtr == NULL_PTR) {
        return 0u;
    }

    if (BswM_ConfigPtr->RuleCount > BSWM_MAX_RULES) {
        return BSWM_MAX_RULES;
    }

    return BswM_ConfigPtr->RuleCount;
}

static void BswM_ExecuteActionList(const BswM_ActionListType* list, NetworkHandleType network)
{
    if (list == NULL_PTR || list->Actions == NULL_PTR) {
        return;
    }

    for (uint8 i = 0u; i < list->ActionCount; i++) {
        const BswM_ActionItemType* action = &list->Actions[i];
        switch (action->Action) {
            case BSWM_ACTION_CANSM_REQUEST_MODE:
                BswM_Action_CanSM_RequestMode(network, (BswM_ModeType)action->Param);
                break;
            case BSWM_ACTION_COMM_REQUEST_MODE:
                BswM_Action_ComM_RequestMode(network, (BswM_ModeType)action->Param);
                break;
            default:
                Det_ReportError(BSWM_MODULE_ID, 0u, BSWM_MAINFUNCTION_API_ID, BSWM_E_PARAM_VALUE);
                break;
        }
    }
}

static void BswM_EvaluateRules(NetworkHandleType network)
{
    if (BswM_ConfigPtr == NULL_PTR || BswM_ConfigPtr->Rules == NULL_PTR) {
        return;
    }

    uint8 ruleCount = BswM_GetRuleCount();
    for (uint8 i = 0u; i < ruleCount; i++) {
        const BswM_RuleType* rule = &BswM_ConfigPtr->Rules[i];
        if (rule->Network != network) {
            continue;
        }

        boolean match = TRUE;
        if (rule->RequestedMode != BSWM_MODE_INVALID &&
            rule->RequestedMode != BswM_RequestedMode[network]) {
            match = FALSE;
        }
        if (rule->CurrentState != BSWM_STATE_INVALID &&
            rule->CurrentState != BswM_NetworkState[network]) {
            match = FALSE;
        }

        if (match == TRUE && BswM_RuleActive[i] == FALSE) {
            BswM_ExecuteActionList(rule->ActionList, network);
        }
        BswM_RuleActive[i] = match;
    }
}

/**
 * @brief Initialize Basic Software Mode Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: BswM_Init
 */
void BswM_Init(const BswM_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &BswM_Config;
    }

    BswM_ConfigPtr = ConfigPtr;

    for (uint8 i = 0u; i < BswM_GetNetworkCount(); i++) {
        BswM_NetworkState[i] = BSWM_STATE_NO_COMMUNICATION;
        BswM_RequestedMode[i] = BSWM_MODE_NO_COMMUNICATION;
    }

    for (uint8 i = 0u; i < BswM_GetRuleCount(); i++) {
        BswM_RuleActive[i] = FALSE;
    }

    BswM_Initialized = TRUE;
}

/**
 * @brief Request mode for network
 * @param network Network handle
 * @param mode Requested mode
 * @details SWS Requirement: BswM_RequestMode
 */
void BswM_RequestMode(NetworkHandleType network, BswM_ModeType mode)
{
    if (BswM_Initialized == FALSE) {
        Det_ReportError(BSWM_MODULE_ID, 0u, BSWM_REQUEST_MODE_API_ID, BSWM_E_UNINIT);
        return;
    }

    if (network >= BswM_GetNetworkCount()) {
        Det_ReportError(BSWM_MODULE_ID, 0u, BSWM_REQUEST_MODE_API_ID, BSWM_E_PARAM_VALUE);
        return;
    }

    BswM_RequestedMode[network] = mode;
    BswM_EvaluateRules(network);
}

/**
 * @brief Report current state
 * @param network Network handle
 * @param state Current state
 * @details SWS Requirement: BswM_CurrentState
 */
void BswM_CurrentState(NetworkHandleType network, BswM_StateType state)
{
    if (BswM_Initialized == FALSE) {
        Det_ReportError(BSWM_MODULE_ID, 0u, BSWM_CURRENT_STATE_API_ID, BSWM_E_UNINIT);
        return;
    }

    if (network >= BswM_GetNetworkCount()) {
        Det_ReportError(BSWM_MODULE_ID, 0u, BSWM_CURRENT_STATE_API_ID, BSWM_E_PARAM_VALUE);
        return;
    }

    BswM_NetworkState[network] = state;
    BswM_EvaluateRules(network);
}

/**
 * @brief Action: Request CanSM mode
 * @param network Network handle
 * @param mode Requested mode
 * @details Called by BswM rule engine
 */
void BswM_Action_CanSM_RequestMode(NetworkHandleType network, BswM_ModeType mode)
{
    ComM_ModeType commMode;
    if (mode == BSWM_MODE_FULL_COMMUNICATION) {
        commMode = COMM_FULL_COMMUNICATION;
    } else {
        commMode = COMM_NO_COMMUNICATION;
    }

    CanSM_RequestComMode(network, commMode);
}

void BswM_Action_ComM_RequestMode(NetworkHandleType network, BswM_ModeType mode)
{
    ComM_ModeType commMode;
    if (mode == BSWM_MODE_FULL_COMMUNICATION) {
        commMode = COMM_FULL_COMMUNICATION;
    } else {
        commMode = COMM_NO_COMMUNICATION;
    }

    (void)ComM_RequestComMode(network, commMode);
}

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: BswM_MainFunction
 */
void BswM_MainFunction(void)
{
    if (BswM_Initialized == FALSE) {
        return;
    }

    for (uint8 i = 0u; i < BswM_GetNetworkCount(); i++) {
        BswM_EvaluateRules(i);
    }
}

