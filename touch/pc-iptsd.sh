#!/vendor/bin/sh
# Finds the IPTS touch screen (and touch pad) of a Microsoft Surface for iptsd (pc-iptsd.rc, from boot).
# The kernel's IPTS and ITHC drivers hand the raw touch data to user space on a hidraw node; this hands
# that node to the iptsd service through vendor.iptsd.touchscreen or vendor.iptsd.touchpad, as udev
# does on Linux (iptsd-check-device decides). The node shows up a few seconds after boot, once the
# Management Engine answers, so the nodes are checked every 2 seconds for up to a minute, and once more
# after one is found, for a second device. Other PCs leave at once.
#   pc-iptsd.sh [SYSFS] [CHECK]   (default /sys and /vendor/bin/iptsd-check-device)
sysfs=${1:-/sys}
check=${2:-/vendor/bin/iptsd-check-device}

read -r vendor 2>/dev/null < "$sysfs/class/dmi/id/sys_vendor"
[ "$vendor" = "Microsoft Corporation" ] || exit 0

touchscreen=
touchpad=
rounds=30

while [ "$rounds" -gt 0 ]; do
    for entry in "$sysfs"/class/hidraw/hidraw*; do
        [ -e "$entry" ] || continue
        node=/dev/${entry##*/}
        [ "$node" = "$touchscreen" ] || [ "$node" = "$touchpad" ] && continue
        if [ -z "$touchscreen" ] && "$check" --quiet --type=touchscreen "$node"; then
            touchscreen=$node
            setprop vendor.iptsd.touchscreen "$node"
            [ "$rounds" -gt 2 ] && rounds=2
        elif [ -z "$touchpad" ] && "$check" --quiet --type=touchpad "$node"; then
            touchpad=$node
            setprop vendor.iptsd.touchpad "$node"
            [ "$rounds" -gt 2 ] && rounds=2
        fi
    done
    [ -n "$touchscreen" ] && [ -n "$touchpad" ] && exit 0
    rounds=$((rounds - 1))
    [ "$rounds" -gt 0 ] && sleep 2
done
exit 0
