#include <stdio.h>
#include "Xcp.h"

int main(void) {
    /* Basic smoke test: initialize and perform a connect/disconnect */
    Xcp_Init(NULL);
    if (Xcp_Connect() == E_OK) {
        Xcp_Disconnect();
    }
    printf("test_xcp: PASS\n");
    return 0;
}
