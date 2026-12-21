#!/usr/bin/env python3
"""Stage the v4l2 Codec2 HAL and its private Android 11 libraries.

The HAL is built in an Android 11 tree (PixelOS 11 in this workspace) and
runs on the Android 15 vendor partition.  All non-platform dependencies are
renamed to c2p_*.so so they cannot collide with the A15 VNDK libraries,
except libv4l2_codec2_components.so and libc2plugin_store.so, whose SONAMEs
are loaded by name from the A11 store/plugin code.
"""
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PIXELOS = os.environ.get("PIXELOS", "/mnt/pixelos/pixelos-11")
OUT = os.path.join(PIXELOS, "out/target/product/shamrock")
DEST = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "hal")

CORE = {"libc.so", "libm.so", "libdl.so", "liblog.so"}
RUNTIME = CORE | {"ld-android.so", "libdl_android.so", "libEGL.so"}
SEED = [
    "android.hardware.media.c2@1.0-service-v4l2",
    "libv4l2_codec2_store.so",
    "libv4l2_codec2_components.so",
]
UNPREFIXED = {"libv4l2_codec2_components.so", "libc2plugin_store.so"}


def needed(path):
    out = subprocess.run(
        ["readelf", "-d", path], capture_output=True, text=True, check=True
    ).stdout
    return [
        line.split("[")[1].split("]")[0]
        for line in out.splitlines()
        if "(NEEDED)" in line and "[" in line
    ]


def collect_candidates():
    cand = {}

    def add(name, path):
        if os.path.isfile(path):
            cand.setdefault(name, []).append(path)

    vdir = os.path.join(OUT, "vendor/lib")
    for name in os.listdir(vdir):
        if name.endswith(".so"):
            add(name, os.path.join(vdir, name))
    base = os.path.join(OUT, "obj_arm/SHARED_LIBRARIES")
    for mod in os.listdir(base):
        moddir = os.path.join(base, mod)
        if not os.path.isdir(moddir):
            continue
        for name in os.listdir(moddir):
            if name.endswith(".so"):
                add(name, os.path.join(moddir, name))
    return cand


def choose(cand, name):
    lst = cand.get(name, [])
    if not lst:
        return None

    def rank(path):
        mod = os.path.basename(os.path.dirname(path))
        if "/vendor/lib/" in path:
            group = 0
        elif ".ndk." in mod:
            group = 5
        elif mod == name + "_intermediates":
            group = 1
        elif ".com.android.vndk.current_intermediates" in mod:
            group = 2
        elif mod.endswith("_intermediates"):
            group = 3
        else:
            group = 4
        return (group, os.path.getsize(path))

    return sorted(lst, key=rank)[0]


def main():
    cand = collect_candidates()
    files = {}
    queue = list(SEED)
    while queue:
        name = queue.pop(0)
        if name in files or name in CORE:
            continue
        if name == "android.hardware.media.c2@1.0-service-v4l2":
            path = os.path.join(OUT, "vendor/bin/hw", name)
        else:
            path = choose(cand, name)
        files[name] = path
        if not path:
            print("MISSING", name, file=sys.stderr)
            continue
        for dep in needed(path):
            if dep not in CORE and dep not in files:
                queue.append(dep)

    name_map = {}
    for orig in sorted(files):
        if orig in RUNTIME or orig in CORE:
            continue
        if orig == "android.hardware.media.c2@1.0-service-v4l2":
            continue
        name_map[orig] = orig if orig in UNPREFIXED else "c2p_" + orig

    for sub in ("bin", "lib"):
        shutil.rmtree(os.path.join(DEST, sub), ignore_errors=True)
        os.makedirs(os.path.join(DEST, sub))

    for orig, new in name_map.items():
        src = files[orig]
        if not src:
            sys.exit("missing input library: " + orig)
        dst = os.path.join(DEST, "lib", new)
        shutil.copy2(src, dst)
        cmd = ["patchelf", "--set-soname", new]
        for dep in needed(src):
            if dep in name_map:
                cmd += ["--replace-needed", dep, name_map[dep]]
        cmd.append(dst)
        subprocess.run(cmd, check=True)

    svc = files["android.hardware.media.c2@1.0-service-v4l2"]
    svc_dst = os.path.join(
        DEST, "bin", "android.hardware.media.c2@1.0-service-v4l2"
    )
    shutil.copy2(svc, svc_dst)
    os.chmod(svc_dst, 0o755)
    cmd = ["patchelf"]
    for dep in needed(svc):
        if dep in name_map:
            cmd += ["--replace-needed", dep, name_map[dep]]
    cmd.append(svc_dst)
    subprocess.run(cmd, check=True)

    provided = set(name_map.values())
    errors = 0
    for root, _, names in os.walk(DEST):
        for fn in names:
            if not (fn.endswith(".so")
                    or fn == "android.hardware.media.c2@1.0-service-v4l2"):
                continue
            path = os.path.join(root, fn)
            for dep in needed(path):
                if dep not in provided and dep not in RUNTIME and dep not in CORE:
                    print("UNRESOLVED NEED", fn, dep, file=sys.stderr)
                    errors += 1
    print("staged", len(name_map), "private libs; errors:", errors)
    sys.exit(1 if errors else 0)


if __name__ == "__main__":
    main()
