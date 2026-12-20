#!/bin/sh
# Runs chk-msan, chk built with Clang's MemorySanitizer (make msan), on every corpus
# file, as make test runs chk on it, and on chk's own source files, given as arguments,
# with the system headers, as make selfcheck does. Whether chk accepts a file is for
# those two: here a file fails only if MemorySanitizer reports a read of memory that
# was never set, which may go unseen otherwise, as the memory may happen to hold 0.

MSAN_OPTIONS=halt_on_error=1
export MSAN_OPTIONS
SOURCE_DATE_EPOCH=1772719629
export SOURCE_DATE_EPOCH
corpus="./chk-msan -I tests/include -I tests/include/next"
pass=0
fail=0

# The options a test gives chk, if any.
options() {
    sed -n 's|.*/\* options: \(.*\) \*/.*|\1|p' "$1" | head -n 1
}

# run FILE COMMAND...: run COMMAND on FILE, which fails if MemorySanitizer reports.
run() {
    f=$1
    shift
    if report=$("$@" "$f" 2>&1 >/dev/null | grep -A 12 'WARNING: MemorySanitizer'); then
        echo "FAIL (MemorySanitizer): $f"
        printf '%s\n' "$report" | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
}

for f in tests/ok/*.c tests/err/*.c; do
    [ -e "$f" ] || continue
    run "$f" $corpus $(options "$f")
done
for f in tests/ast/*.c; do
    [ -e "$f" ] || continue
    run "$f" $corpus $(options "$f") --dump-ast
done
for f in tests/pp/*.c; do
    [ -e "$f" ] || continue
    run "$f" $corpus $(options "$f") -E
done
for f in tests/target/*.c; do
    [ -e "$f" ] || continue
    run "$f" $corpus -E
done

cc=${CC:-cc}
dirs=$($cc -E -v -x c /dev/null 2>&1 >/dev/null |
    sed -n '/^#include <\.\.\.> search starts here:$/,/^End of search list\.$/p' |
    sed -e '1d' -e '$d' -e '/(framework directory)$/d')
flags=
for d in $dirs; do
    flags="$flags -I $d"
done
for f in "$@"; do
    run "$f" ./chk-msan $flags
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
