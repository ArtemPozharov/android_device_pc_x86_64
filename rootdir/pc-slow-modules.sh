#!/system/bin/sh
# Drivers that take seconds to probe, loaded here (init.pc.rc, post-fs, in the background) and not by
# ueventd (kernel/modules.blocklist). ueventd loads one module at a time and makes no device node
# meanwhile: HP's WMI driver took 2 s on an HP Pavilion x360, apexd gave up waiting for the dm-verity
# devices of its APEXes, the network one stayed out and init rebooted (reboot,netbpfload-missing), boot
# after boot (#80). Loaded by its own process, it holds nobody up.

modules=/vendor/lib/modules

# hp-wmi: HP's event and BIOS WMI interfaces (its MODULE_ALIAS lines).
for guid in 95F24279-4D7B-4334-9387-ACCDC67EF61C 5FB7F034-2C63-45E9-BE91-3D44E2C707E4; do
    ls -d /sys/bus/wmi/devices/$guid* >/dev/null 2>&1 || continue
    /system/bin/modprobe -d $modules hp_wmi
    break
done
