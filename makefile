CC = gcc
AR = ar
DIR := build
COMMON_SRCS := core.c wgpu.c world.c body.c xform.c shaders_wgsl.c

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Windows_NT)
    CFLAGS := -std=c17 -Wall -g -O0 -MMD -MP -Isrc -Iinclude -Ideps/wgpu-gnu/include
    LDFLAGS := deps/wgpu-gnu/lib/libwgpu_native.a -lws2_32 -lntdll -lmincore -lm
    SRCS := $(COMMON_SRCS) win_main.c
	EXT := .exe
	EXTRA_OBJ := $(DIR)/res.o
else
    CFLAGS := -std=c17 -Wall -O2 -MMD -MP -Isrc -Iinclude -Ideps/wgpu-linux/include
    LDFLAGS := deps/wgpu-linux/lib/libwgpu_native.a -lm
    SRCS := $(COMMON_SRCS) lin_main.c
	EXT :=
	EXTRA_OBJ :=
endif

OBJS := $(addprefix $(DIR)/,$(SRCS:.c=.o))
DEPS := $(OBJS:.o=.d) $(DIR)/game.d

vpath %.c src/core src/platform src/gfx src/world src/world/systems

.PHONY: all clean

all: lib game
lib: $(DIR)/lib.a
game: $(DIR)/bin/game$(EXT)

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

$(DIR)/bin/game$(EXT): $(DIR)/game.o $(DIR)/lib.a $(EXTRA_OBJ) | $(DIR)
	$(CC) $^ -o $@ $(LDFLAGS)

-include $(DEPS)

clean:
	rm -rf $(DIR)