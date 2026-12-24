CC ?= gcc
AR = ar
DIR := build
CFLAGS := -std=c17 -Wall -g -O3  -Isrc -Iinclude -ftime-report
SRCS := core.c user.c world.c components.c render.c wgpu.c body.c xform.c debug.c cmd.c view.c loader.c model.c image.c sound.c miniaudio_impl.c audio.c cJSON.c
GAME := game/game.c

# when looking for a .c file, try using these paths if not found immediately
vpath %.c src/core src/platform src/user src/world src/world/systems src/gfx src/audio src/res deps/cJSON

# find platform with shell command, add platform dependencies to vars
UNAME_S := $(shell uname -s)
ifeq ($(OS), Windows_NT)
    CFLAGS += -Ideps/miniaudio -Ideps/cJSON
    SRCS += win_main.c
	ifeq ($(CC), cl)
		CFLAGS += -Ideps/wgpu-msvc/include
    	LDFLAGS := deps/wgpu-msvc/lib/wgpu_native.lib -lws2_32 -lntdll -lmincore
	else ifeq ($(CC), clang)
		CFLAGS += -Ideps/wgpu-msvc/include
    	LDFLAGS := deps/wgpu-msvc/lib/wgpu_native.lib -lws2_32 -lntdll -lmincore
	else
		CFLAGS += -Ideps/wgpu-gnu/include
    	LDFLAGS := deps/wgpu-gnu/lib/libwgpu_native.a -lws2_32 -lntdll -lmincore -lm
	endif 
	EXT := .exe
	RES := assets/res.rc
	EXTRA_OBJ := $(DIR)/res.o
else
    CFLAGS += -Ideps/wgpu-linux/include
    SRCS += lin_main.c

    LDFLAGS := deps/wgpu-linux/lib/libwgpu_native.a -lm
	EXT :=
	EXTRA_OBJ :=
endif

# iterate SRCS change .c to .o and add build dir prefix to list every obj file
OBJS := $(addprefix $(DIR)/,$(SRCS:.c=.o))
# iterate OBJS and change every .o to .d to list every dependency file
DEPS := $(OBJS:.o=.d) $(DIR)/game.d

# don't look for file changes in these build steps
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

$(DIR)/res.o: $(RES) | $(DIR)
	windres $< -O coff -o $@

$(DIR)/game.o: $(GAME) | $(DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR)/bin/game$(EXT): $(DIR)/game.o $(DIR)/lib.a $(EXTRA_OBJ) | $(DIR)
	$(CC) $^ -o $@ $(LDFLAGS)

-include $(DEPS)

clean:
	rm -rf $(DIR)