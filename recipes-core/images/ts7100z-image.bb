SUMMARY = "TS-7100-Z Custom Yocto Image"
require recipes-core/images/core-image-minimal.bb

IMAGE_FEATURES += "ssh-server-dropbear"
IMAGE_INSTALL += "yocto-lcd"
IMAGE_FSTYPES += "wic"
WKS_FILE = "ts7100z-usb.wks"
