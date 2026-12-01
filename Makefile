CC        := gcc
TARGET    := bin/wault
SRC_DIR   := src
BUILD_DIR := bin
SCT_DIR   := ../simple-types

# Рекурсивный поиск файлов средствами самого GNU Make (работает без bash/find)
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

# Настройки под текущую ОС (Windows / Unix)
ifeq ($(OS),Windows_NT)
    SCT_LIB_NAME := libsct-win.a
    TARGET_EXT   := .exe
    MKDIR_P      = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
    RM_RF        = if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
    RM_F         = if exist "$(subst /,\,$(1))" del /q "$(subst /,\,$(1))"
else
    SCT_LIB_NAME := libsct-elf.a
    TARGET_EXT   :=
    MKDIR_P      = mkdir -p $(1)
    RM_RF        = rm -rf $(1)
    RM_F         = rm -f $(1)
endif

SCT_LIB   ?= $(SCT_DIR)/lib/$(SCT_LIB_NAME)

# Флаги компиляции из dcr.toml + заголовки Simple-C-Types
CFLAGS    := -std=c23 -Iinclude -I$(SCT_DIR)/include -Wall -Wextra -Wno-deprecated-declarations

# Режимы сборки (make или make MODE=debug)
MODE      ?= release
ifeq ($(MODE), debug)
    CFLAGS += -O0 -g
else
    CFLAGS += -O2
endif

SRCS      := $(call rwildcard,$(SRC_DIR),*.c)
OBJS      := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
DEPS      := $(OBJS:.o=.d)

.PHONY: all clean run sct

all: $(TARGET)$(TARGET_EXT)

sct:
	$(MAKE) -C $(SCT_DIR) MODE=$(MODE)

$(TARGET)$(TARGET_EXT): $(OBJS) $(SCT_LIB)
	$(CC) $(CFLAGS) $(OBJS) $(SCT_LIB) -o $@

$(SCT_LIB):
	$(MAKE) -C $(SCT_DIR) MODE=$(MODE)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@$(call MKDIR_P,$(dir $@))
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)$(TARGET_EXT)
	.$(if $(filter Windows_NT,$(OS)),\,/)$(TARGET)$(TARGET_EXT)

clean:
	@$(call RM_RF,$(BUILD_DIR))
	@$(call RM_F,$(TARGET))
	@$(call RM_F,$(TARGET).exe)
	$(MAKE) -C $(SCT_DIR) clean

-include $(DEPS)
