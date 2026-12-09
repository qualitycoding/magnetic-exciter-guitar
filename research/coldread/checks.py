import re, glob, os, json, sys
R = '/home/claude/magnetic-exciter-guitar'
os.chdir(R)
def rd(p): return open(p, encoding='utf-8', errors='replace').read()
def lines(p): return rd(p).splitlines()

# ---------- definitions ----------
dec_defs = set(re.findall(r'^\*\*(D-\d{3})\b', rd('plan/DECISIONS.md'), re.M))
asm_defs = set(re.findall(r'^\| (A-\d{3}) \|', rd('plan/ASSUMPTIONS.md'), re.M))
plan_txt = rd('plan/PLAN.md')
step_defs = set(re.findall(r'^### (S-[A-Z0-9-]+)\b', plan_txt, re.M))
gate_defs = set(re.findall(r'^## (G-[A-Z0-9-]+)\b', rd('plan/GATES.md'), re.M))
claims = json.load(open('research/claims.json'))
claim_defs = {c['id'] for c in claims}
test_src = ''
for p in glob.glob('tests/**/*.cpp', recursive=True) + glob.glob('tests/meta/*.py') + ['tests/perf/perf_main.cpp']:
    test_src += rd(p) + '\n'
test_defs = set(re.findall(r'\b(T-[A-Z]+-\d{3})\b', test_src))
trace = rd('plan/TRACEABILITY.md')
trace_ids = set(re.findall(r'^\| (T-[A-Z]+-\d{3}) \|', trace, re.M))
print('D defs', len(dec_defs), 'A defs', len(asm_defs), 'S defs', sorted(step_defs))
print('G defs', sorted(gate_defs), 'C defs', len(claim_defs))
print('T defs in tests', sorted(test_defs))
print('T ids in TRACEABILITY test table', len(trace_ids))

# ---------- references ----------
scope = ['HANDOFF.md'] + glob.glob('plan/*.md') + [p for p in glob.glob('tests/**/*', recursive=True) if os.path.isfile(p) and '__pycache__' not in p] + ['research/claims.json']
pat = re.compile(r'\b(D-\d{3}|A-\d{3}|C-\d{3}|S-\d{3}|S-(?:REVIEW|ADVERSARIAL|MUTATE|LISTEN|INTEGRATE|RETRO|KNOW)|G-\d{3}|G-(?:LISTEN|PERF|INT)|R-\d{3}|T-[A-Z]+-\d{3}|[LK]-(?:\d{8}T\d{6}Z(?:-[a-z0-9-]+)?|…[\w-]*))\b')
unres = {}
for f in sorted(scope):
    for i, line in enumerate(lines(f), 1):
        for m in pat.finditer(line):
            x = m.group(1)
            if x.startswith('D-') and x not in dec_defs: ok = False
            elif x.startswith('A-') and x not in asm_defs: ok = False
            elif x.startswith('C-') and x not in claim_defs: ok = False
            elif re.match(r'S-\d{3}$', x) and x not in step_defs: ok = False
            elif re.match(r'S-[A-Z]', x) and x not in step_defs: ok = False
            elif re.match(r'G-(LISTEN|PERF|003|001|002|INT)$', x) and x not in gate_defs: ok = False
            elif x.startswith('T-') and (x not in test_defs or x not in trace_ids): ok = False
            elif x.startswith('R-'): ok = False
            elif x[0] in 'LK': ok = False
            else: ok = True
            if not ok:
                unres.setdefault(x, []).append(f'{f}:{i}')
print('\n== UNRESOLVED (IDs) ==')
for k in sorted(unres):
    print(k, '->', sorted(set(unres[k]))[:6], '(%d refs)' % len(unres[k]))
