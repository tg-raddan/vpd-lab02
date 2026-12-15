#include <stdio.h>

#if defined(__STDC_VERSION__)
#define STD_VER __STDC_VERSION__
#else
#define STD_VER 199000L
#endif

#if STD_VER >= 199901L
#include <stdbool.h>
#define HAVE_C99 1
#else
#define HAVE_C99 0
#endif

#if STD_VER >= 201112L
#define HAVE_C11 1
#else
#define HAVE_C11 0
#endif

#if STD_VER >= 202311L
#define HAVE_C23 1
#else
#define HAVE_C23 0
#endif

int main(void)
{
    printf("__STDC_VERSION__=%ld\n", (long)STD_VER);

#if HAVE_C99
    printf("C99: long long value=%lld, bool true=%d\n", 1LL, (int)true);
    printf("C99: mixed declaration value=");
    int mixed = 7;
    printf("%d\n", mixed);
#else
    printf("C99: long long and bool are not available\n");
    printf("C99: mixed declarations are not used\n");
#endif

#if HAVE_C11
    _Static_assert(sizeof(int) >= 2, "int must have at least 16 bits");
    printf("C11: _Static_assert accepted\n");
#else
    printf("C11: _Static_assert is not available\n");
#endif

#if HAVE_C23 && defined(TRY_C23_AUTO)
    {
        auto inferred = 42;
        printf("C23: auto inference=%d\n", inferred);
    }
#elif HAVE_C23
    printf("C23: selected; auto inference probe off (use -DTRY_C23_AUTO)\n");
#else
    printf("C23: not selected\n");
#endif

    return 0;
}
