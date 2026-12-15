#ifndef DEVICE_H
#define DEVICE_H

#include <limits.h>
#include <stdint.h>

#if CHAR_BIT != 8
#error "This demo requires 8-bit bytes"
#endif

extern uint8_t g_device_register;

void device_init(void);
void device_set(unsigned bit);
void device_clear(unsigned bit);
void device_toggle(unsigned bit);
int device_test(unsigned bit);
void device_print_binary(const char *label);
unsigned long device_access_count(void);

#endif
