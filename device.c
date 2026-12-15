#include "device.h"

#include <stdio.h>

uint8_t g_device_register = 0u;
static unsigned long s_access_count = 0u;

static int valid_bit(unsigned bit)
{
    return bit < 8u;
}

void device_init(void)
{
    g_device_register = 0u;
    s_access_count += 1u;
}

void device_set(unsigned bit)
{
    if (valid_bit(bit)) {
        g_device_register = (uint8_t)(g_device_register | (uint8_t)(1u << bit));
        s_access_count += 1u;
    }
}

void device_clear(unsigned bit)
{
    if (valid_bit(bit)) {
        g_device_register = (uint8_t)(g_device_register & (uint8_t)~(1u << bit));
        s_access_count += 1u;
    }
}

void device_toggle(unsigned bit)
{
    if (valid_bit(bit)) {
        g_device_register = (uint8_t)(g_device_register ^ (uint8_t)(1u << bit));
        s_access_count += 1u;
    }
}

int device_test(unsigned bit)
{
    if (!valid_bit(bit)) {
        return 0;
    }
    return (g_device_register & (uint8_t)(1u << bit)) != 0u;
}

void device_print_binary(const char *label)
{
    int bit;
    if (label == NULL) {
        label = "register";
    }
    printf("%s: 0b", label);
    for (bit = 7; bit >= 0; --bit) {
        putchar((g_device_register & (uint8_t)(1u << bit)) ? '1' : '0');
    }
    printf("  0x%02X  %u\n", (unsigned)g_device_register, (unsigned)g_device_register);
    s_access_count += 1u;
}

unsigned long device_access_count(void)
{
    return s_access_count;
}
