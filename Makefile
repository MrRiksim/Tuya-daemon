SRC_DIR := src
LIB_DIR := libraries

all: src lib

src: lib
	$(MAKE) -C $(SRC_DIR)

lib:
	$(MAKE) -C $(LIB_DIR)

clean:
	$(MAKE) -C $(SRC_DIR) clean
	$(MAKE) -C $(LIB_DIR) clean

.PHONY: all src lib clean