CFLAGS += -Wall -Werror -pedantic
LDLIBS := -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules -lubus -lubox -lblobmsg_json -largp

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
EXEC = tuya-esp-controller

all: build

build: $(OBJS)
	$(CC) -o $(EXEC) $^ $(LDLIBS)

clean:
	rm -f *.o
	rm -f $(EXEC)

.PHONY: all build clean