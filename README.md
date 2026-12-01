# TS-7100-Z Custom Embedded Linux (`meta-ts7100z-custom` Yocto Layer)

A complete, custom **Yocto Project (`scarthgap` 5.0 LTS)** layer for the **embeddedTS TS-7100-Z** (NXP i.MX6UL, ARM Cortex-A7, 240×320 onboard LCD).

## Features
* **Custom Distribution (`ts7100z-distro`):** Extends `poky` with `INIT_MANAGER = "systemd"` and custom OS branding (`/etc/os-release`)
* **Custom Image Recipe (`ts7100z-image`):** Minimal `systemd` + Dropbear SSH image including `yocto-lcd` and generating a flashable `.wic` disk image (`ts7100z-usb.wks`)
* **Custom Application & `systemd` Service (`yocto-lcd`):** CMake-built C application (`inherit cmake systemd`) that `mmap`s `/dev/fb0` and draws vertical Cyan/Yellow/Magenta stripes to the 240×320 LCD automatically at boot
* **Recipe Append (`base-files_%.bbappend`):** Customizes `/etc/motd` cleanly from this layer without modifying upstream `poky`

## Repository Layout
```text
meta-ts7100z-custom/
├── conf/
│   ├── layer.conf                           # Layer metadata & scarthgap compatibility
│   └── distro/ts7100z-distro.conf           # Custom DISTRO with systemd
├── recipes-apps/yocto-lcd/
│   ├── yocto-lcd_1.0.bb                     # CMake + systemd BitBake recipe
│   └── files/
│       ├── yocto-lcd.c                      # Framebuffer (/dev/fb0) C application
│       ├── CMakeLists.txt                   # CMake build definition
│       └── yocto-lcd.service                # systemd unit file
├── recipes-core/
│   ├── base-files/
│   │   ├── base-files_%.bbappend            # Customizes /etc/motd
│   │   └── files/motd
│   └── images/ts7100z-image.bb              # Custom image recipe
└── wic/ts7100z-usb.wks                      # Single ext4 partition layout for wic
```

> **Note:** Never track `build-ts7100z/`, `poky/`, or `meta-ts/` inside this repository. Only `meta-ts7100z-custom/` belongs in Git.

## Build Instructions

### 1. Prerequisites (Ubuntu 22.04 / 24.04)
```bash
sudo apt update
sudo apt install -y gawk wget git diffstat unzip texinfo gcc build-essential \
  chrpath socat cpio python3 python3-pip python3-pexpect xz-utils debianutils \
  iputils-ping python3-git python3-jinja2 libegl1-mesa libsdl1.2-dev \
  pylint xterm python3-subunit mesa-common-dev zstd liblz4-tool file locales
sudo locale-gen en_US.UTF-8
```

### 2. Clone Poky, `meta-ts`, and This Layer (`scarthgap`)
```bash
mkdir -p ~/yocto-ts7100 && cd ~/yocto-ts7100
git clone -b scarthgap https://git.yoctoproject.org/poky
git clone -b scarthgap https://github.com/embeddedTS/meta-ts
git clone <your-github-repo-url> meta-ts7100z-custom
```

### 3. Initialize Build Environment & Add Layers
```bash
cd ~/yocto-ts7100
source poky/oe-init-build-env build-ts7100z
bitbake-layers add-layer ../meta-ts
bitbake-layers add-layer ../meta-ts7100z-custom
```

### 4. Configure `conf/local.conf`
Set the following in `build-ts7100z/conf/local.conf`:
```text
MACHINE = "ts7100"
DISTRO = "ts7100z-distro"
EXTRA_IMAGE_FEATURES ?= "debug-tweaks"
INHERIT += "rm_work"
```

### 5. Build Image & Standalone SDK
```bash
bitbake ts7100z-image
bitbake ts7100z-image -c populate_sdk
```

## Deploying

### Option A: USB Drive (`.wic` Disk Image)
```bash
sudo umount /dev/sdX* 2>/dev/null || true
sudo dd if=tmp/deploy/images/ts7100/ts7100z-image-ts7100.rootfs.wic of=/dev/sdX bs=4M status=progress && sync
```

### Option B: Permanent Internal eMMC (`/dev/mmcblk0p1`)
1. Boot from USB and copy `ts7100z-image-ts7100.rootfs.tar.xz` to `/tmp/` via `scp`.
2. On the board:
   ```sh
   umount /dev/mmcblk0p1 2>/dev/null || true
   mkfs.ext4 -F -L yocto-emmc /dev/mmcblk0p1
   mount /dev/mmcblk0p1 /mnt
   tar -xpf /tmp/ts7100z-image-ts7100.rootfs.tar.xz -C /mnt
   sync && umount /mnt
   ```
3. Unplug USB and `reboot`.
