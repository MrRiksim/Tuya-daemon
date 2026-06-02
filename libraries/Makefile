TUYA_DIR := tuya-iot-core-sdk
BUILD_DIR := $(TUYA_DIR)/build

all: build

build:
	mkdir -p $(BUILD_DIR)
	cmake -S $(TUYA_DIR) -B $(BUILD_DIR)
	$(MAKE) -C $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all build clean