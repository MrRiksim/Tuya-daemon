include $(TOPDIR)/rules.mk

PKG_NAME:=tuya-iot-core-sdk
PKG_RELEASE:=1
PKG_VERSION:=1.0.0
PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=https://github.com/tuya/tuya-iot-core-sdk
PKG_SOURCE_VERSION:=0208badefb2003d30e70b5b875395e3187c850d9

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/tuya-iot-core-sdk
	CATEGORY:=Libraries
	TITLE:=tuya-iot-core-sdk
endef

define Package/tuya-iot-core-sdk/description
	Tuya IoT Core SDK used for connecting with Tuya Cloud
endef

CMAKE_OPTIONS += -DCOMPILE_EXAMPLES=OFF
CMAKE_BINARY_DIR := $(PKG_BUILD_DIR)/build
MAKE_PATH := build

# define Build/Compile
#     $(MAKE) -C $(CMAKE_BINARY_DIR)
# endef

define Build/Install
    # Do nothing so that it wouldn't run 'make install' in root dir
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include
	$(CP) $(PKG_BUILD_DIR)/include/* $(1)/usr/include/
	$(CP) $(PKG_BUILD_DIR)/interface/* $(1)/usr/include/
	$(CP) $(PKG_BUILD_DIR)/utils/*.h $(1)/usr/include/
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/build/lib/* $(1)/usr/lib/
endef

define Package/tuya-iot-core-sdk/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/build/lib/* $(1)/usr/lib/
endef

$(eval $(call BuildPackage,tuya-iot-core-sdk))