CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra -Werror
LIBDIR  ?= $(HOME)/.local/lib
TARGET  := liba830_chipid_shim.so

.PHONY: all install uninstall clean

all: $(TARGET)

$(TARGET): a830_chipid_shim.c
	$(CC) -shared -fPIC $(CFLAGS) -o $@ $< -ldl

install: $(TARGET)
	install -Dm755 $(TARGET) $(LIBDIR)/$(TARGET)
	flatpak override --user \
		--filesystem=$(LIBDIR):ro \
		--env=LD_PRELOAD=$(LIBDIR)/$(TARGET)

uninstall:
	flatpak override --user --unset-env=LD_PRELOAD --nofilesystem=$(LIBDIR)
	rm -f $(LIBDIR)/$(TARGET)

clean:
	rm -f $(TARGET)
