#!/bin/sh
# Corpus runner: tests/ok/*.c must be accepted, tests/err/*.c rejected,
# `chk --dump-ast tests/ast/NAME.c` must print exactly tests/ast/NAME.expected,
# `chk -E tests/pp/NAME.c` must print exactly tests/pp/NAME.expected,
# and `chk -E tests/target/NAME.c` must print what `cc -E -P` prints for it.
# chk always runs with -I tests/include -I tests/include/next, so a test can include
# a header from there; the second is for #include_next.
#
# Every err test names the error it expects in a comment:
#     /* expect: expected ';', found '}' */
# and chk's output must contain that text. chk goes on after an error, so a test may
# expect several, each in a comment on a line of its own. chk must print no others: an
# error that only follows from another is a bug.
#
# An ok, err, ast or pp test may give chk options in a comment, such as
#     /* options: --target=i386-linux */

chk="./chk -I tests/include -I tests/include/next"
# __DATE__ and __TIME__ give this time, Mar  5 2026 14:07:09 UTC, not the time of the run.
SOURCE_DATE_EPOCH=1772719629
export SOURCE_DATE_EPOCH
pass=0
fail=0

# The options a test gives chk, if any.
options() {
    sed -n 's|.*/\* options: \(.*\) \*/.*|\1|p' "$1" | head -n 1
}

# Does the text $1 contain each line of $2?
has_all() {
    printf '%s\n' "$2" | while IFS= read -r line; do
        case $1 in
        *"$line"*) ;;
        *) exit 1 ;;
        esac
    done
}

for f in tests/ok/*.c; do
    [ -e "$f" ] || continue
    if $chk $(options "$f") "$f" 2>/dev/null; then
        pass=$((pass + 1))
    else
        echo "FAIL (rejected): $f"
        fail=$((fail + 1))
    fi
done

for f in tests/err/*.c; do
    [ -e "$f" ] || continue
    expect=$(sed -n 's|.*/\* expect: \(.*\) \*/.*|\1|p' "$f")
    if [ -z "$expect" ]; then
        echo "FAIL (no expect comment): $f"
        fail=$((fail + 1))
    elif out=$($chk $(options "$f") "$f" 2>&1); then
        echo "FAIL (accepted): $f"
        fail=$((fail + 1))
    elif ! has_all "$out" "$expect"; then
        echo "FAIL (wrong error): $f"
        printf '    expected: %s\n' "$expect"
        printf '    got:      %s\n' "$out"
        fail=$((fail + 1))
    elif [ "$(printf '%s\n' "$out" | grep -c ': error: ')" -gt "$(printf '%s\n' "$expect" | wc -l)" ]; then
        echo "FAIL (more errors than expected): $f"
        printf '%s\n' "$out" | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

for f in tests/ast/*.c; do
    [ -e "$f" ] || continue
    expected="${f%.c}.expected"
    if [ ! -e "$expected" ]; then
        echo "FAIL (no .expected file): $f"
        fail=$((fail + 1))
    elif ! out=$($chk $(options "$f") --dump-ast "$f" 2>&1); then
        echo "FAIL (rejected): $f"
        printf '    %s\n' "$out"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | diff -u "$expected" - >/dev/null; then
        echo "FAIL (wrong tree): $f"
        printf '%s\n' "$out" | diff -u "$expected" - | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

for f in tests/pp/*.c; do
    [ -e "$f" ] || continue
    expected="${f%.c}.expected"
    if [ ! -e "$expected" ]; then
        echo "FAIL (no .expected file): $f"
        fail=$((fail + 1))
    elif ! out=$($chk $(options "$f") -E "$f" 2>&1); then
        echo "FAIL (rejected): $f"
        printf '    %s\n' "$out"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | diff -u "$expected" - >/dev/null; then
        echo "FAIL (wrong tokens): $f"
        printf '%s\n' "$out" | diff -u "$expected" - | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

# tests/target/*.c depend on the machine: chk -E must print what the compiler that
# built chk prints with -E -P, blank lines aside.
for f in tests/target/*.c; do
    [ -e "$f" ] || continue
    if ! want=$(${CC:-cc} -E -P "$f" 2>&1); then
        echo "FAIL (${CC:-cc} rejected it): $f"
        fail=$((fail + 1))
    elif ! out=$($chk -E "$f" 2>&1); then
        echo "FAIL (rejected): $f"
        printf '    %s\n' "$out"
        fail=$((fail + 1))
    elif want=$(printf '%s\n' "$want" | grep -v '^[[:space:]]*$'); [ "$out" != "$want" ]; then
        echo "FAIL (not as ${CC:-cc}): $f"
        echo "    ${CC:-cc} -E -P:"
        printf '%s\n' "$want" | sed 's/^/        /'
        echo "    chk -E:"
        printf '%s\n' "$out" | sed 's/^/        /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
