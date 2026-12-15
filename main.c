#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>

#include "device.h"
#include "timer.h"

#define DEFAULT_TOTAL_MS 9000u
#define BENCH_VALUES 131072u
#define BENCH_STAGES 3u

#define BAD_SQUARE(x) x*x
#define GOOD_SQUARE(x) ((x)*(x))
#define STR_IMPL(x) #x
#define STR(x) STR_IMPL(x)
#define CAT_IMPL(a, b) a##b
#define CAT(a, b) CAT_IMPL(a, b)

#ifdef DEBUG
#define DBG(...) fprintf(stderr, "[DEBUG] " __VA_ARGS__)
#else
#define DBG(...) ((void)0)
#endif

static uint32_t bench_data[BENCH_VALUES];
static volatile uint64_t bench_sink = 0u;

static void array_demo(void)
{
    char chars[304];
    int integers[25];
    double reals[25];
    printf("Array sizes: %zu %zu %zu. Values before initialization are indeterminate.\n",
           sizeof chars, sizeof integers, sizeof reals);
    char zero_chars[304] = {0};
    int zero_ints[25] = {0};
    double zero_reals[25] = {0};
    printf("First values after initialization: %d %d %.1f\n",
           zero_chars[0], zero_ints[0], zero_reals[0]);

    const char ca[] = {'M','A','I','3','0','4'};
    const short sa[] = {'M','A','I','3','0','4'};
    const int ia[] = {'M','A','I','3','0','4'};
    const unsigned long long ua[] = {'M','A','I','3','0','4'};
#define PRINT_ARRAY(arr) do { \
    for (size_t i = 0; i < sizeof(arr) / sizeof((arr)[0]); ++i) { \
        printf("%c", (char)(arr)[i]); \
    } \
    printf("  %s size=%zu\n", #arr, sizeof(arr)); \
} while (0)
    PRINT_ARRAY(ca);
    PRINT_ARRAY(sa);
    PRINT_ARRAY(ia);
    PRINT_ARRAY(ua);
#undef PRINT_ARRAY
}

static int input_demo(void)
{
    int number;
    unsigned value;
    double real;
    const char embedded[] = "one\0two";
    printf("304 = %o oct = %X hex. Address %p\n", 304u, 304u, (void *)&number);
    printf("AAA\tBBB\nfirst\rSECOND\n%s length=%zu size=%zu\n",
           embedded, strlen(embedded), sizeof embedded);
    printf("quote: \"C\" and slash: \\\n");
    printf("int, unsigned, double: ");
    fflush(stdout);
    if (scanf("%d %u %lf", &number, &value, &real) != 3) {
        fprintf(stderr, "Invalid input. Expected e.g. -7 304 2.5\n");
        return 0;
    }
    printf("%d %u %.3f\n", number, value, real);
    return 1;
}

static void expressions_demo(void)
{
    int a = 3;
    int b = 4;
    int r1 = a+++b;
    int a2 = 3;
    int b2 = 4;
    int r2 = b2---a2;

    printf("[expr] a+++b is (a++) + b: %d; a=%d b=%d\n", r1, a, b);
    printf("[expr] b---a is (b--) - a: %d; a=%d b=%d\n", r2, a2, b2);
    printf("[expr] a = b++ + ++b is UB: b is modified/read without sequencing; not evaluated\n");
}

static void register_demo(void)
{
    device_init();
    device_print_binary("register after init");
    device_set(0);
    device_set(3);
    device_set(7);
    device_print_binary("register set bits 0,3,7");
    printf("[reg] test bit 3=%d bit 2=%d\n", device_test(3), device_test(2));
    device_toggle(3);
    device_print_binary("register toggle bit 3");
    device_clear(0);
    device_print_binary("register clear bit 0");
    printf("[reg] global g_device_register=%u, static access count=%lu\n",
           (unsigned)g_device_register, device_access_count());
}

static void show_progress(unsigned percent)
{
    int i;
    printf("\r[");
    for (i = 0; i < 20; ++i) {
        putchar(i < (int)(percent / 5u) ? '#' : '.');
    }
    printf("] %3u%%", percent);
    fflush(stdout);
}

static void macro_demo(void)
{
    const int k = 5;
    int CAT(pp_, var) = 7;

    printf("[macro] BAD_SQUARE(1+2)=%d GOOD_SQUARE(1+2)=%d\n",
           BAD_SQUARE(1 + 2), GOOD_SQUARE(1 + 2));
    printf("[macro] const int=%d, STR(hello)=%s, CAT(pp_,var)=%d\n",
           k, STR(hello), pp_var);
    DBG("DEBUG is enabled\n");
}

static void auto_demo(void)
{
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)
#if defined(TRY_C23_AUTO)
    auto answer = 42;
    printf("[auto] C23 type inference: answer=%d\n", answer);
#else
    int answer = 42;
    printf("[auto] C23 build; inference probe off (use -DTRY_C23_AUTO): answer=%d\n", answer);
#endif
#else
    auto int answer = 42;
    printf("[auto] C17 storage-class auto: answer=%d\n", answer);
#endif
}

static void fill_bench_data(void)
{
    uint32_t x = 0x12345678u;
    size_t i;
    for (i = 0; i < BENCH_VALUES; ++i) {
        x = x * 1664525u + 1013904223u;
        bench_data[i] = x;
    }
}

enum LabStage { STAGE_FOR, STAGE_WHILE, STAGE_DO_WHILE, STAGE_DONE };
enum LabFlag {
    FLAG_TYPES = 1u << 0, FLAG_ARRAYS = 1u << 1, FLAG_BITS = 1u << 2,
    FLAG_FOR = 1u << 3, FLAG_WHILE = 1u << 4, FLAG_DO = 1u << 5
};

static uint64_t mix(uint64_t state, uint32_t value)
{
    return (state ^ value) * UINT64_C(1099511628211);
}

static uint64_t pass(enum LabStage stage, uint64_t state)
{
    size_t i = 0;
    switch (stage) {
    case STAGE_FOR:
        for (i = 0; i < BENCH_VALUES; ++i) {
            state = mix(state, bench_data[i]);
        }
        break;
    case STAGE_WHILE:
        while (i < BENCH_VALUES) {
            state = mix(state, bench_data[i++]);
        }
        break;
    case STAGE_DO_WHILE:
        do {
            state = mix(state, bench_data[i++]);
        } while (i < BENCH_VALUES);
        break;
    case STAGE_DONE:
        break;
    }
    return state;
}

static void run_benchmark(unsigned total_ms, unsigned completed)
{
    const char *names[] = {"for", "while", "do-while"};
    const unsigned flags[] = {FLAG_FOR, FLAG_WHILE, FLAG_DO};
    enum LabStage stage = STAGE_FOR;
    double target = total_ms / 3000.0;
    Timer full;
    fill_bench_data();
    timer_start(&full);
    while (stage != STAGE_DONE) {
        Timer timer;
        unsigned progress = 0;
        uint64_t passes = 0;
        double elapsed;
        timer_start(&timer);
        do {
            bench_sink = pass(stage, bench_sink);
            ++passes;
            elapsed = timer_elapsed_seconds(&timer);
            if (elapsed >= progress * target / 100.0 && progress < 100u) {
                show_progress(progress);
                progress += 5u;
            }
        } while (elapsed < target);
        show_progress(100u);
        timer_stop(&timer);
        completed |= flags[stage];
        printf("\n%s passes=%llu values=%llu hr=%.6f\n", names[stage],
               (unsigned long long)passes, (unsigned long long)(passes * BENCH_VALUES),
               timer_hr_seconds(&timer));
        stage = (enum LabStage)(stage + 1);
    }
    timer_stop(&full);
    printf("wall=%.0f cpu=%.6f hr=%.6f checksum=%016llx\n",
           timer_wall_seconds(&full), timer_cpu_seconds(&full),
           timer_hr_seconds(&full), (unsigned long long)bench_sink);
    printf("completed=0x%02X bits=", completed);
    for (int bit = 7; bit >= 0; --bit) {
        putchar((completed & (1u << bit)) ? '1' : '0');
    }
    printf(" %s\n", completed == 0x3Fu ? "ALL" : "BENCH ONLY");
}

static void print_usage(const char *program)
{
    printf("usage: %s [--quick] [--bench-only] [--duration=MS]\n", program);
    printf("  default: all demos plus 9000 ms benchmark\n");
}

int main(int argc, char **argv)
{
    unsigned duration = DEFAULT_TOTAL_MS;
    int bench_only = 0;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--quick") == 0) {
            duration = 600u;
        } else if (strcmp(argv[i], "--bench-only") == 0) {
            bench_only = 1;
        } else if (strncmp(argv[i], "--duration=", 11) == 0) {
            char *end = NULL;
            unsigned long value = strtoul(argv[i] + 11, &end, 10);
            if (end == argv[i] + 11 || *end != '\0' || value == 0ul || value > 3600000ul) {
                fprintf(stderr, "invalid duration: %s\n", argv[i]);
                return 2;
            }
            duration = (unsigned)value;
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "unknown argument: %s\n", argv[i]);
            print_usage(argv[0]);
            return 2;
        }
    }

    printf("Laboratory work 2: C17 basics, bit register, timing\n");
#if defined(__VERSION__)
    printf("Compiler: %s\n", __VERSION__);
#endif
#if defined(__STDC_VERSION__)
    printf("__STDC_VERSION__=%ld\n", (long)__STDC_VERSION__);
#endif

    unsigned completed = 0;
    if (!bench_only) {
        printf("int=%zu double=%zu bits in uint8_t=8\n", sizeof(int), sizeof(double));
        completed |= FLAG_TYPES;
        array_demo();
        completed |= FLAG_ARRAYS;
        if (!input_demo()) {
            return 1;
        }
        expressions_demo();
        register_demo();
        completed |= FLAG_BITS;
        macro_demo();
        auto_demo();
    }
    run_benchmark(duration, completed);
    return 0;
}
