import re, os, glob
R = '/home/claude/magnetic-exciter-guitar'
os.chdir(R)
rd = lambda p: open(p, encoding='utf-8', errors='replace').read()
plan = rd('plan/PLAN.md')
# ---- check 2: backtick paths
paths = {}
for f in ['HANDOFF.md', 'plan/PLAN.md']:
    for i, line in enumerate(rd(f).splitlines(), 1):
        for tok in re.findall(r'`([^`]+)`', line):
            t = tok.strip()
            if ('/' in t or re.search(r'\.(md|py|cpp|h|txt|yml|json|events|wav|png|sha256|bundle|inc|log|zip)$', t)) and ' ' not in t and not t.startswith('http') and not t.startswith('--'):
                paths.setdefault(t, []).append(f'{f}:{i}')
missing = []
for t, locs in sorted(paths.items()):
    clean = t.replace('$RUN', '<run>').split('@')[0]
    globbed = glob.glob(os.path.join(R, clean)) if ('*' in clean or '…' in clean or '<' in clean) else []
    exists = os.path.exists(os.path.join(R, clean)) or bool(globbed)
    if not exists:
        missing.append((t, sorted(set(locs))[:3]))
print('== check 2: backtick paths not in repo')
for t, l in missing: print(' ', t, l)
print('total backtick paths', len(paths))

# ---- check 3: step fields
fields = ['Tier:', 'Profile:', 'Depends on:', 'Inputs:', 'Actions:', 'Outputs:', 'Evidence produced:', 'Done when:', 'Checkpoint:', 'On failure:', 'Gate:', 'Relevant decisions/claims:', 'Lessons applied:', 'Exclusive resources:']
blocks = re.split(r'^### ', plan, flags=re.M)[1:]
steps = {}
print('== check 3: fields')
for b in blocks:
    sid = b.split()[0]
    steps[sid] = b
    miss = [f for f in fields if not re.search(r'^- ' + re.escape(f), b, re.M)]
    print(' ', sid, 'missing:' , miss if miss else 'none')
# ---- check 4: deps
deps = {}
for sid, b in steps.items():
    m = re.search(r'^- Depends on: (.*)$', b, re.M)
    raw = m.group(1)
    found = re.findall(r'S-[A-Z0-9-]+', raw)
    deps[sid] = found
print('== check 4: deps')
for s in deps: print(' ', s, '->', deps[s] or ('none' if 'none' in re.search(r'^- Depends on: (.*)$', steps[s], re.M).group(1) else '??'))
bad = [(s,d) for s in deps for d in deps[s] if d not in deps]
print(' missing targets:', bad)
# cycle detect
state = {}
cyc = []
def visit(n, stack):
    state[n] = 1
    for d in deps.get(n, []):
        if state.get(d) == 1: cyc.append(stack + [d])
        elif d not in state: visit(d, stack + [d])
    state[n] = 2
for n in deps:
    if n not in state: visit(n, [n])
print(' cycles:', cyc or 'none')
# ---- check 5: traceability
trace = rd('plan/TRACEABILITY.md')
rows = re.findall(r'^\| (T-[A-Z]+-\d{3}) \| ([^|]*)\| ([^|]*)\| ([^|]*)\|', trace, re.M)
def expand(s):
    out=set()
    for m in re.finditer(r'T-([A-Z]+)-(\d{3})(?:\.\.(?:T-[A-Z]+-)?(\d{3}))?', s):
        a=int(m.group(2)); b=int(m.group(3)) if m.group(3) else a
        for k in range(a,b+1): out.add(f'T-{m.group(1)}-{k:03d}')
    return out
done_cov = {s: expand(b.split('Done when:',1)[1].split('\n- Checkpoint')[0]) | expand(re.search(r'^- Evidence produced: (.*)$', b, re.M).group(1)) for s,b in steps.items()}
print('== check 5: traceability')
for tid, req, exe, needs in rows:
    needs_steps = re.findall(r'S-[A-Z0-9-]+', needs)
    holders = [s for s, cov in done_cov.items() if tid in cov]
    ok = (not needs_steps and holders == []) or any(s in holders or any(d in holders for d in deps.get(s,[])) for s in needs_steps)
    if needs_steps and not any(s in holders for s in needs_steps):
        print(f'  {tid}: Needs={needs.strip()} but Done/Evidence of Needs-step lacks it; holders={holders}')
    if not needs_steps:
        print(f'  {tid}: Needs=none; holders={holders}')
    elif not holders:
        print(f'  {tid}: not listed in any step Done/Evidence')
# tests in tests/ not in trace, and vice-versa
