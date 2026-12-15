#include <stdio.h>
#include <limits.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>

static void print_bits(unsigned value, int width)
{
    int bit;
    for (bit = width - 1; bit >= 0; --bit) {
        putchar((value & (1u << bit)) ? '1' : '0');
        if (bit > 0 && (bit % 4) == 0) {
            putchar(' ');
        }
    }
    putchar('\n');
}

static void print_sizes(void)
{
    printf("[types] sizeof (bytes)\n");
    printf("  char=%zu short=%zu int=%zu long=%zu long long=%zu\n",
           sizeof(char), sizeof(short), sizeof(int), sizeof(long), sizeof(long long));
    printf("  float=%zu double=%zu long double=%zu\n",
           sizeof(float), sizeof(double), sizeof(long double));
    printf("  pointer=%zu size_t=%zu uint8_t=%zu uint32_t=%zu\n",
           sizeof(void *), sizeof(size_t), sizeof(uint8_t), sizeof(uint32_t));
}

static void print_ranges(void)
{
    printf("[types] ranges\n");
    printf("  char        %d .. %d\n", CHAR_MIN, CHAR_MAX);
    printf("  signed char %d .. %d\n", SCHAR_MIN, SCHAR_MAX);
    printf("  uchar       0 .. %u\n", (unsigned)UCHAR_MAX);
    printf("  short       %d .. %d\n", SHRT_MIN, SHRT_MAX);
    printf("  ushort      0 .. %u\n", (unsigned)USHRT_MAX);
    printf("  int         %d .. %d\n", INT_MIN, INT_MAX);
    printf("  uint        0 .. %u\n", UINT_MAX);
    printf("  long        %ld .. %ld\n", LONG_MIN, LONG_MAX);
    printf("  ulong       0 .. %lu\n", ULONG_MAX);
    printf("  long long   %lld .. %lld\n", LLONG_MIN, LLONG_MAX);
    printf("  ulong long  0 .. %llu\n", ULLONG_MAX);
    printf("  size_t max  %zu\n", SIZE_MAX);
}

static void print_304(void)
{
    unsigned value = 304u;
    printf("[types] value 304\n");
    printf("  decimal=%u hex=0x%X octal=0%o\n", value, value, value);
    printf("  binary 16 bit: ");
    print_bits(value, 16);
    printf("  decomposition: 304 = 256 + 32 + 16 = 2^8 + 2^5 + 2^4\n");
    printf("  low byte=0x%02X, high byte=0x%02X\n",
           (unsigned)(value & 0xFFu), (unsigned)((value >> 8) & 0xFFu));
}

static void print_powers(void)
{
    unsigned long long value = 1ull;
    int exponent;
    printf("[types] powers of two\n");
    for (exponent = 0; exponent < 64; ++exponent) {
        printf("  2^%-2d = %20llu", exponent, value);
        if ((exponent % 2) == 1) {
            printf("\n");
        } else {
            printf("    ");
        }
        if (exponent < 63) {
            value <<= 1;
        }
    }
    if ((64 % 2) == 1) {
        printf("\n");
    }
}

int main(void)
{
    printf("[types] ISO C17 type report\n");
    printf("signed char=%zu unsigned char=%zu unsigned short=%zu unsigned int=%zu unsigned long=%zu unsigned long long=%zu\n",
           sizeof(signed char), sizeof(unsigned char), sizeof(unsigned short), sizeof(unsigned int), sizeof(unsigned long), sizeof(unsigned long long));
    printf("uint16_t=%zu uint64_t=%zu UINT8_MAX=%u UINT32_MAX=%llu\n",
           sizeof(uint16_t), sizeof(uint64_t), (unsigned)UINT8_MAX, (unsigned long long)UINT32_MAX);
    printf("304 == 0460 == 0x130: %d\n", 304 == 0460 && 304 == 0x130);
    printf("2^64 = 18446744073709551616 (UINT64_MAX + 1 in mathematics)\n");
    print_sizes();
    print_ranges();
    print_304();
    print_powers();
    return 0;
}
