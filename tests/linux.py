#!/usr/bin/env python3
"""
Run chk on every C file of a Linux kernel built in BUILD, with the options each
one was compiled with, and count what it accepts (ROADMAP.md, "Linux kernel
design"). It is a measure, not a test: make test doesn't run it.

    python3 tests/linux.py [--gcc-cpp] [--parse-only] [--target=NAME] [-o FILE] [-j N] BUILD [MATCH]

BUILD is a kernel's output directory, built with make O=BUILD and given a
compile_commands.json by the kernel's scripts/clang-tools/gen_compile_commands.py.
Of each compile command chk gets what it knows: -I, -D, -U, -include,
-nostdinc, -std= and the -f options that change the language. A command
without -nostdinc, of a program that runs on the build machine, also gets the
compiler's own directories, which chk has none of, as make selfcheck does.
--gcc-cpp has the command's own compiler preprocess the file instead, with
-E -P, so the parser can be measured before chk's preprocessor is ready.
--parse-only is passed on to chk. --target names chk's target, x86_64-linux
if not given; a command with -m32, as the 32-bit vDSO's are, gets i386-linux
instead when the target is x86_64-linux. MATCH keeps only the files whose path
contains it. -o writes each file's result to FILE, one line each: chk's first
line of errors, with where it is, or accepted.

It prints how many files chk accepts, then the first error of the rest,
grouped by its message.
"""

import json
import os
import shlex
import subprocess
import sys
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor

CHK = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'chk'))

# Options of a compile command that chk takes, those with a separate argument first.
WITH_ARGUMENT = ('-I', '-D', '-U', '-include')
FLAGS = ('-nostdinc', '-ffreestanding', '-funsigned-char', '-fsigned-char', '-fshort-wchar', '-fms-extensions')


def chk_options(args):
    """The options of a compile command, args, that chk knows."""
    out = []
    i = 0
    while i < len(args):
        a = args[i]
        if a in WITH_ARGUMENT and i + 1 < len(args):
            out += [a, args[i + 1]]
            i += 1
        elif a.startswith(('-I', '-D', '-U')) or a.startswith('-std=') or a in FLAGS:
            out.append(a)
        i += 1
    return out


SYSTEM_DIRS = {}


def system_dirs(compiler):
    """-I options for the directories compiler looks in for <file>, as cc -E -v lists them."""
    if compiler not in SYSTEM_DIRS:
        r = subprocess.run([compiler, '-E', '-v', '-x', 'c', '/dev/null'], capture_output=True, text=True)
        lines = r.stderr.splitlines()
        dirs = []
        if '#include <...> search starts here:' in lines:
            start = lines.index('#include <...> search starts here:') + 1
            for line in lines[start:]:
                if line.startswith('End of search list.'):
                    break
                dirs += ['-I', line.strip()]
        SYSTEM_DIRS[compiler] = dirs
    return SYSTEM_DIRS[compiler]


def cpp_command(args, output):
    """The compile command args made to preprocess into output, with -E -P."""
    out = []
    i = 0
    while i < len(args):
        a = args[i]
        if a == '-o':
            i += 1
        elif a != '-c' and not a.startswith('-Wp,'):
            out.append(a)
        i += 1
    return out + ['-E', '-P', '-o', output]


def first_line(text):
    """chk's first line of errors."""
    return text.strip().splitlines()[0] if text.strip() else 'no message'


def first_error(text):
    """The message of chk's first error, without the file, line and column."""
    line = first_line(text)
    marker = ': error: '
    return line.split(marker, 1)[1] if marker in line else line


def run(entry, opts):
    args = shlex.split(entry['command']) if 'command' in entry else entry['arguments']
    path = entry['file']
    target = opts['target']
    if '-m32' in args and target == 'x86_64-linux':
        target = 'i386-linux'
    chk = [CHK, '--target=' + target] + (['--parse-only'] if opts['parse_only'] else [])
    try:
        if opts['gcc_cpp']:
            fd, pre = tempfile.mkstemp(suffix='.i')
            os.close(fd)
            try:
                r = subprocess.run(cpp_command(args, pre), cwd=entry['directory'], capture_output=True, text=True)
                if r.returncode != 0:
                    return path, 'cpp failed: ' + first_error(r.stderr), first_line(r.stderr)
                r = subprocess.run(chk + [pre], capture_output=True, text=True, timeout=opts['timeout'])
            finally:
                os.unlink(pre)
        else:
            extra = [] if '-nostdinc' in args else system_dirs(args[0])
            r = subprocess.run(chk + chk_options(args[1:]) + extra + [path], cwd=entry['directory'],
                               capture_output=True, text=True, timeout=opts['timeout'])
    except subprocess.TimeoutExpired:
        return path, 'timed out', 'timed out'
    if r.returncode == 0:
        return path, None, None
    if r.returncode < 0:
        return path, 'killed by signal %d' % -r.returncode, 'killed by signal %d' % -r.returncode
    return path, first_error(r.stderr), first_line(r.stderr)


def main(argv):
    opts = {'gcc_cpp': False, 'parse_only': False, 'target': 'x86_64-linux', 'jobs': os.cpu_count() or 1,
            'timeout': 60}
    output = None
    rest = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a == '--gcc-cpp':
            opts['gcc_cpp'] = True
        elif a == '--parse-only':
            opts['parse_only'] = True
        elif a.startswith('--target='):
            opts['target'] = a[len('--target='):]
        elif a == '-o' and i + 1 < len(argv):
            output = argv[i + 1]
            i += 1
        elif a == '-j' and i + 1 < len(argv):
            opts['jobs'] = int(argv[i + 1])
            i += 1
        elif a.startswith('-'):
            sys.exit(__doc__)
        else:
            rest.append(a)
        i += 1
    if len(rest) not in (1, 2):
        sys.exit(__doc__)
    with open(os.path.join(rest[0], 'compile_commands.json')) as f:
        entries = json.load(f)
    entries = [e for e in entries if e['file'].endswith('.c') and (len(rest) == 1 or rest[1] in e['file'])]

    with ThreadPoolExecutor(opts['jobs']) as pool:
        results = sorted(pool.map(lambda e: run(e, opts), entries), key=lambda r: r[0])   # a file may be built twice
    if output is not None:
        with open(output, 'w') as f:
            for path, error, line in results:
                f.write('%s: %s\n' % (path, line or 'accepted'))

    errors = Counter(error for _, error, _ in results if error is not None)
    accepted = len(results) - sum(errors.values())
    print('%d of %d files accepted' % (accepted, len(results)))
    for error, n in errors.most_common(30):
        print('%6d  %s' % (n, error))
    if len(errors) > 30:
        print('%6d  (%d other messages)' % (sum(n for _, n in errors.most_common()[30:]), len(errors) - 30))


if __name__ == '__main__':
    main(sys.argv[1:])
