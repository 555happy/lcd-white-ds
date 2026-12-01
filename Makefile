BLOCKSDS ?= /opt/blocksds/core
NAME := lcd-white-ds
GAME_TITLE := LCD White DS
GAME_SUBTITLE :=
GAME_AUTHOR :=
ARM7ELF := $(BLOCKSDS)/sys/arm7/main_core/arm7_minimal.elf

include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
