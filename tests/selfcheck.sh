#!/bin/sh
# chk checks its own source files, given as arguments, with the system headers:
# -I for each directory the C compiler (CC, or cc) looks in for <file>, as
# `cc -E -v` lists them. Not part of make test, since it depends on the machine.

cc=${CC:-cc}
dirs=$($cc -E -v -x c /dev/null 2>&1 >/dev/null |
    sed -n '/^#include <\.\.\.> search starts here:$/,/^End of search list\.$/p' |
    sed -e '1d' -e '$d' -e '/(framework directory)$/d')
if [ -z "$dirs" ]; then
    echo "selfcheck: $cc lists no directories for <file>"
    exit 1
fi

flags=
for d in $dirs; do
    flags="$flags -I $d"
done

pass=0
fail=0
for f in "$@"; do
    if ./chk $flags "$f"; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
    fi
done

echo "$pass checked, $fail failed"
[ "$fail" -eq 0 ]
