CC = gcc
AR = ar
CFLAGS := -std=c17 -Wall -O2 -MMD -MP -Iinclude -Ideps/wgpu-gnu/include
LDFLAGS := deps/wgpu-gnu/lib/libwgpu_native.a -lws2_32 -lntdll -lmincore -lm

DIR := build
SRCS := core.c win_main.c wgpu.c world.c body.c xform.c
OBJS := $(addprefix $(DIR)/,$(SRCS:.c=.o))
DEPS := $(OBJS:.o=.d) $(DIR)/game.d

vpath %.c src/core src/platform src/gfx src/world src/world/systems

.PHONY: all clean

all: lib game
lib: $(DIR)/lib.a
game: $(DIR)/bin/game.exe

# | $(DIR) = order-only prerequisite: only create the folder if missing,
# don't rebuild every .o just because the directory timestamp changed
$(DIR):
	mkdir -p $@
	mkdir -p $(DIR)/bin

$(DIR)/%.o: %.c | $(DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR)/lib.a: $(OBJS) | $(DIR)
	$(AR) rcs $@ $(OBJS)

$(DIR)/game.o: game/game.c | $(DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR)/res.o: assets/res.rc | $(DIR)
	windres $< -O coff -o $@

$(DIR)/bin/game.exe: $(DIR)/game.o $(DIR)/lib.a $(DIR)/res.o | $(DIR)
	$(CC) $^ -o $@ $(LDFLAGS)

-include $(DEPS)

clean:
	rm -rf $(DIR)