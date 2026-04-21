#include "test_framework.h"
#include <stdio.h>
#include <string.h>

static int g_totalTests = 0;
static int g_failedTests = 0;
static int g_currentFailed = 0;
static const char* g_currentName = NULL;

void Test_Reset(void)
{
    g_totalTests = 0;
    g_failedTests = 0;
    g_currentFailed = 0;
    g_currentName = NULL;
}

int Test_Run(const char* name, void (*testFunc)(void))
{
    g_totalTests++;
    g_currentFailed = 0;
    g_currentName = name;
    testFunc();

    if (g_currentFailed != 0) {
        g_failedTests++;
        printf("[FAIL] %s\n", g_currentName);
        return 1;
    }

    printf("[PASS] %s\n", g_currentName);
    return 0;
}

void Test_Fail(const char* file, int line, const char* message)
{
    g_currentFailed = 1;
    printf("  %s:%d: %s\n", file, line, message);
}

int Test_Summary(void)
{
    printf("Tests run: %d, Failed: %d\n", g_totalTests, g_failedTests);
    return g_failedTests;
}
