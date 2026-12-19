#!/bin/bash
# Create a pushable, self-contained branch from the shallow kernel clone:
# one squashed base commit (tree of shamrock-fixes) + Android commits replayed on top.
set -e
cd "${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}/kernel/android_kernel_generalmobile_shamrock"
G="git -c user.name=bukkitcraft -c user.email=bukkitcraft@users.noreply.github.com"

BASE=shamrock-fixes
TOP=lineage-24.0

base_tree=$(git rev-parse "$BASE^{tree}")
base_commit=$(echo "shamrock: Linux 7.1.3 mainline base for GM 5 Plus (MSM8952)

Squashed import of the shamrock-fixes branch at $(git rev-parse --short $BASE)
(kadir1243/linux + bukkitcraft shamrock work)." | $G commit-tree "$base_tree")

# Replay every commit between BASE and TOP onto the new base
parent=$base_commit
for c in $(git rev-list --reverse "$BASE..$TOP"); do
    tree=$(git rev-parse "$c^{tree}")
    msg=$(git log -1 --format=%B "$c")
    parent=$(echo "$msg" | GIT_AUTHOR_DATE="$(git log -1 --format=%aI $c)" $G commit-tree "$tree" -p "$parent")
done
git branch -f lineage-24.0-push "$parent"
git log --oneline lineage-24.0-push | head -12
echo "tree equal: $( [ "$(git rev-parse lineage-24.0-push^{tree})" = "$(git rev-parse $TOP^{tree})" ] && echo yes || echo NO)"
