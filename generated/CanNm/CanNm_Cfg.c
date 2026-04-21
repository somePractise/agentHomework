#include "CanNm_Cfg.h"

static const CanNm_NetworkConfigType CanNm_Networks[] = {
    { 0u, 1u, 2u, 3u, 100u, 500u, 1000u, 300u },
};

const CanNm_ConfigType CanNm_Config = {
    CanNm_Networks,
    (uint8)(sizeof(CanNm_Networks) / sizeof(CanNm_Networks[0]))
};
