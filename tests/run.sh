#!/bin/sh
# Corpus runner: tests/ok/*.c must be accepted, tests/err/*.c rejected.

pass=0
fail=0

for f in tests/ok/*.c; do
    [ -e "$f" ] || continue
    if ./chk "$f" 2>/dev/null; then
        pass=$((pass + 1))
    else
        echo "FAIL (rejected): $f"
        fail=$((fail + 1))
    fi
done

for f in tests/err/*.c; do
    [ -e "$f" ] || continue
    if ./chk "$f" 2>/dev/null; then
        echo "FAIL (accepted): $f"
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
