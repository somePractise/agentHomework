#ifndef KEYM_H
#define KEYM_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t id;
    uint8_t data[16];
    uint8_t len;
} KeyM_Key_t;

void KeyM_Init(void);
bool KeyM_SetKey(const KeyM_Key_t *key);
bool KeyM_GetKey(uint32_t id, KeyM_Key_t *out);

#endif /* KEYM_H */
