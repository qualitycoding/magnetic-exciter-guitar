#!/usr/bin/env bash
# Installs the pre-push hook that runs the reference publication check (plan D-043 (3)) on every revision being pushed.
set -euo pipefail
root=$(git rev-parse --show-toplevel)
hook="$root/.git/hooks/pre-push"
cat > "$hook" <<'HOOK'
#!/usr/bin/env bash
# installed by scripts/install_hooks.sh
set -euo pipefail
root=$(git rev-parse --show-toplevel)
zero=0000000000000000000000000000000000000000
while read -r local_ref local_sha remote_ref remote_sha; do
  if [ "$local_sha" = "$zero" ]; then continue; fi
  python3 "$root/scripts/check_reference_publish.py" --tree "$local_sha"
done
HOOK
chmod +x "$hook"
echo "installed $hook"
