ifeq ($(strip $(PVSNESLIB_HOME)),)
$(error "Please create an environment variable PVSNESLIB_HOME by following this guide: https://github.com/alekmaul/pvsneslib/wiki/Installation")
endif

# ROMNAME is used in snes_rules file
export ROMNAME := exhirom

# ExHiROM: more than 4 MB. Bank 65 is used by data.asm, so 66 banks at least
export EXHIROM  := 1
export ROMBANKS := 66
export SRAMSIZE := 01

include ${PVSNESLIB_HOME}/devkitsnes/snes_rules

.PHONY: all

#---------------------------------------------------------------------------------
all: $(ROMNAME).sfc

clean: cleanBuildRes cleanRom cleanGfx
