CFLAGS += -Wall -Werror -pedantic
LDLIBS := -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules -largp -lubus -lubox -lblobmsg_json -luci

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
EXEC = tuya_daemon

all: build

build: $(OBJS)
	$(CC) -o $(EXEC) $^ $(LDLIBS)

clean:
	rm -f *.o
	rm -f $(EXEC)

.PHONY: all build clean