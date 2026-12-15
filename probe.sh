#!/usr/bin/env bash
set -eu
# Compile one language feature at a time without linking.
probe() {
    local feature="$1" code="$2" standard
    printf '%-24s' "$feature"
    for standard in c90 c99 c11 c17 c23; do
        if printf '%s\n' "$code" | gcc -std="$standard" -pedantic-errors -Werror=implicit-int -x c -fsyntax-only - 2>/dev/null; then
            printf '%8s' yes
        else
            printf '%8s' no
        fi
    done
    printf '\n'
}
printf '%-24s%8s%8s%8s%8s%8s\n' feature c90 c99 c11 c17 c23
probe 'for declaration' 'int main(void) { for (int i=0; i<1; ++i) {} return 0; }'
probe 'long long' 'long long x = 1LL;'
probe 'static assertion' '_Static_assert(sizeof(int) >= 2, "int");'
probe 'binary literal' 'int x = 0b100110000;'
probe 'auto inference' 'int main(void) { auto x = 42; return x; }'
probe 'reserved word' 'int switch = 0;'
