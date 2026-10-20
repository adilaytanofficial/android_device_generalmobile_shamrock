#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

DEVICE_PATH := device/generalmobile/shamrock

# Inherit from mainline/qcom-common if exists
$(call inherit-product-if-exists, device/mainline/qcom-common/mainline_qcom-common.mk)

# Screen & Density (1080x1920, 420dpi)
TARGET_SCREEN_HEIGHT := 1920
TARGET_SCREEN_WIDTH := 1080
PRODUCT_AAPT_PREF_CONFIG := xxhdpi
PRODUCT_AAPT_CONFIG := normal

# Dalvik heap (3GB RAM)
$(call inherit-product, frameworks/native/build/phone-xxhdpi-3072-dalvik-heap.mk)

# Init & Fstab
PRODUCT_PACKAGES += \
    fstab.shamrock \
    init.shamrock.rc \
    ueventd.shamrock.rc

# Input
PRODUCT_PACKAGES += \
    Goodix_Capacitive_TouchScreen.kl

# Audio UCM
TARGET_AUDIO_MAINLINE_UCM_PROFILES := \
    gm-shamrock

# Permissions
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.touchscreen.multitouch.jazzhand.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.touchscreen.multitouch.jazzhand.xml

# Sensors
PRODUCT_PACKAGES += \
    android.hardware.sensor.accelerometer.prebuilt.xml \
    android.hardware.sensor.compass.prebuilt.xml \
    android.hardware.sensor.gyroscope.prebuilt.xml \
    android.hardware.sensor.light.prebuilt.xml \
    android.hardware.sensor.proximity.prebuilt.xml

# Firmware copy files
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/firmware/a420_pfp.fw:$(TARGET_COPY_OUT_VENDOR)/firmware/a420_pfp.fw \
    $(DEVICE_PATH)/firmware/a420_pm4.fw:$(TARGET_COPY_OUT_VENDOR)/firmware/a420_pm4.fw \
    $(DEVICE_PATH)/firmware/goodix_gt970_cfg.bin:$(TARGET_COPY_OUT_VENDOR)/firmware/goodix_gt970_cfg.bin \
    $(DEVICE_PATH)/firmware/venus.mbn:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.mbn \
    $(DEVICE_PATH)/firmware/venus.mdt:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.mdt \
    $(DEVICE_PATH)/firmware/venus.b00:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.b00 \
    $(DEVICE_PATH)/firmware/venus.b01:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.b01 \
    $(DEVICE_PATH)/firmware/venus.b02:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.b02 \
    $(DEVICE_PATH)/firmware/venus.b03:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.b03 \
    $(DEVICE_PATH)/firmware/venus.b04:$(TARGET_COPY_OUT_VENDOR)/firmware/venus.b04

# Soong namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(DEVICE_PATH)
