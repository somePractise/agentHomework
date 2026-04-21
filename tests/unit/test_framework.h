#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>

void Test_Reset(void);
int Test_Run(const char* name, void (*testFunc)(void));
int Test_Summary(void);
void Test_Fail(const char* file, int line, const char* message);

#define TEST_ASSERT_TRUE(expr) do { \
    if (!(expr)) { \
        Test_Fail(__FILE__, __LINE__, #expr); \
        return; \
    } \
} while (0)

#define TEST_ASSERT_EQ_UINT(expected, actual) do { \
    unsigned long expVal = (unsigned long)(expected); \
    unsigned long actVal = (unsigned long)(actual); \
    if (expVal != actVal) { \
        char msg[96]; \
        (void)snprintf(msg, sizeof(msg), "Expected %lu, got %lu", expVal, actVal); \
        Test_Fail(__FILE__, __LINE__, msg); \
        return; \
    } \
} while (0)

#define TEST_ASSERT_MEM_EQ(expected, actual, length) do { \
    if (memcmp((expected), (actual), (length)) != 0) { \
        Test_Fail(__FILE__, __LINE__, "Memory compare failed"); \
        return; \
    } \
} while (0)

#endif /* TEST_FRAMEWORK_H */
