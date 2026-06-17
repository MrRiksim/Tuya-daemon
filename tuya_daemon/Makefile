include $(TOPDIR)/rules.mk

PKG_NAME:=tuya_daemon
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk

define Package/tuya_daemon
	CATEGORY:=Base system
	TITLE:=tuya_daemon
	DEPENDS:=+tuya-iot-core-sdk +libblobmsg-json +libubox +libubus
endef

define Package/tuya_daemon/description
	A daemon used to periodically send data to Tuya IoT Cloud
endef

define Package/tuya_daemon/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuya_daemon $(1)/usr/bin
endef

$(eval $(call BuildPackage,tuya_daemon))