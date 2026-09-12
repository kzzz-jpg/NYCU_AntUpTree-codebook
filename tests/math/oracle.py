"""Independent full-width oracles: Python integers and SymPy primality/factorization."""
import math
import random
import subprocess
import sys
import sympy
rng = random.Random(20260912)
commands, expected = [], []
for n in [0, 1, 2, 2**64-1, 2**64-59] + [rng.randrange(2**64) for _ in range(3000)]:
    commands.append(f'P {n}')
    expected.append([int(sympy.isprime(n))])
for n in [rng.randrange(1, 2**64) for _ in range(100)]:
    f = sorted(p for p, e in sympy.factorint(n).items() for _ in range(e))
    commands.append(f'F {n}')
    expected.append([len(f), *f])
for _ in range(2000):
    r, m, out, equations = 0, 1, [], []
    for j in range(5):
        a = rng.randrange(-2**63, 2**63)
        b = rng.randrange(1, 2**63) if j % 2 else rng.randrange(1, 100000)
        equations.extend([a, b])
        g = math.gcd(m, b)
        if (a-r) % g:
            status = 1
        elif math.lcm(m, b) > 2**63-1:
            status = 2
        else:
            status = 0
            k = ((a-r)//g * pow(m//g, -1, b//g)) % (b//g)
            r, m = (r+m*k) % math.lcm(m, b), math.lcm(m, b)
        out.extend([status, r, m])
    commands.append('C 5 ' + ' '.join(map(str, equations)))
    expected.append(out)
p = subprocess.run([sys.argv[1]], input='\n'.join(commands)+'\n', text=True,
                   capture_output=True, check=True)
rows = p.stdout.splitlines()
assert len(rows) == len(expected)
for cmd, row, want in zip(commands, rows, expected):
    got = list(map(int, row.split()))
    assert got == want, (cmd, got, want)
print(f'SymPy {sympy.__version__}: 3005 full-width primality cases, 100 full-width factorizations PASS')
print('Python arbitrary-precision CRT: 2000 systems / 10000 merges including failures and overflow PASS')
