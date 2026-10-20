#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# Inherit from those products. Most specific first.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit_only.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# Inherit some common Lineage stuff when building full ROM.
$(call inherit-product-if-exists, vendor/lineage/config/common_full_phone.mk)

# Inherit from device
$(call inherit-product, device/generalmobile/shamrock/device.mk)

PRODUCT_NAME := lineage_shamrock
PRODUCT_DEVICE := shamrock
PRODUCT_BRAND := General Mobile
PRODUCT_MANUFACTURER := General Mobile
PRODUCT_MODEL := GM 5 Plus
