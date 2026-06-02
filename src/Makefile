CFLAGS := -Wall -Werror -pedantic
CPPFLAGS := -I ../libraries/tuya-iot-core-sdk/include -I ../libraries/tuya-iot-core-sdk/utils -I ../libraries/tuya-iot-core-sdk/interface -I ../include
LDFLAGS := -L ../libraries/tuya-iot-core-sdk/build/lib -Wl,-rpath=libraries/tuya-iot-core-sdk/build/lib
LDLIBS := -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
EXEC = tuyadaemon

all: build

build: $(OBJS)
	$(CC) -o ../$(EXEC) $(LDFLAGS) $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f *.o
	rm -f ../$(EXEC)

.PHONY: all build clean