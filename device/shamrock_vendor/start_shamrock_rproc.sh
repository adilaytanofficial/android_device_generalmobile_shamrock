#!/vendor/bin/sh
# Start remote processors by name (remoteprocN numbering changes between boots).
# Usage: start_shamrock_rproc.sh <name>...   e.g. a204000.remoteproc (WCNSS), adsp, 4080000.remoteproc (modem)
for r in /sys/class/remoteproc/remoteproc*; do
    n=$(cat "$r/name")
    for want in "$@"; do
        if [ "$n" = "$want" ] && [ "$(cat "$r/state")" = offline ]; then
            echo start > "$r/state" && log -t shamrock-rproc "started $n" || log -t shamrock-rproc "failed to start $n"
        fi
    done
done
