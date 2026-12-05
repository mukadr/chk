#!/bin/sh
# Corpus runner: tests/ok/*.c must be accepted, tests/err/*.c rejected.
#
# Every err test names the error it expects in a comment:
#     /* expect: expected ';', found '}' */
# and chk's output must contain that text.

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
    expect=$(sed -n 's|.*/\* expect: \(.*\) \*/.*|\1|p' "$f" | head -n 1)
    if [ -z "$expect" ]; then
        echo "FAIL (no expect comment): $f"
        fail=$((fail + 1))
    elif out=$(./chk "$f" 2>&1); then
        echo "FAIL (accepted): $f"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | grep -qF -- "$expect"; then
        echo "FAIL (wrong error): $f"
        echo "    expected: $expect"
        echo "    got:      $out"
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
