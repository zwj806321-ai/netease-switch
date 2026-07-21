# Netease Switch — Build Configuration
# devkitPro + devkitA64 (Switch) + SDL2

# --- Project ---
TARGET          := netease-switch
BUILD           := build
SOURCES         := source source/ui source/pages source/player source/network source/models
INCLUDES        := source include
ROMFS           := romfs
ICON            := icon.jpg

# --- devkitA64 ---
ifeq ($(strip $(DEVKITPRO)),)
  $(error "Please set DEVKITPRO in your environment.")
endif

include $(DEVKITPRO)/libnx/switch_rules

# --- Libraries ---
LIBS    := -lSDL2_mixer -lmpg123 -lSDL2_ttf -lSDL2_image -lSDL2 -lcurl -lz -lnx
LIBDIRS := $(PORTLIBS) $(LIBNX)

# --- Compiler Flags ---
CXXFLAGS := -std=c++17 -Wall -O2 -g -D__SWITCH__

# --- Include path for nlohmann/json ---
CXXFLAGS += -I$(CURDIR)/include

# --- NRO metadata ---
APP_TITLE   := Netease Switch
APP_AUTHOR  := Homebrew
APP_VERSION := 0.1.0

# --- RomFS (fonts, assets) ---
ifneq ($(strip $(ROMFS)),)
  export ROMFSFLAGS := --romfs=$(CURDIR)/$(ROMFS)
endif

# --- Clean ---
clean:
	@rm -rf $(BUILD) $(TARGET).nro $(TARGET).elf
