include $(TOPDIR)/rules.mk

PKG_NAME:=tuya-esp-controller
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk

define Package/tuya-esp-controller
	CATEGORY:=Base system
	TITLE:=tuya-esp-controller
	DEPENDS:=+libblobmsg-json +libubox +libubus +libuci +tuya-iot-core-sdk
endef

define Package/tuya-esp-controller/description
	A middleman between the esp controller program and Tuya Cloud
endef

define Package/tuya-esp-controller/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuya-esp-controller $(1)/usr/bin
	$(INSTALL_CONF) ./files/tuya-esp-controller.config $(1)/etc/config/tuya-esp-controller
	$(INSTALL_BIN) ./files/tuya-esp-controller.init $(1)/etc/init.d/tuya-esp-controller
endef

$(eval $(call BuildPackage,tuya-esp-controller))