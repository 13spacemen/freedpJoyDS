#---------------------------------------------------------------------------------
# Builds edpJoyDS.nds with devkitPro's NDS tools (the package group nds-dev).
# After devkitPro's template for ARM9 programs.
#---------------------------------------------------------------------------------
.SUFFIXES:

ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. export DEVKITARM=<path to>devkitARM")
endif

# what the DS menu shows
GAME_TITLE     := edpJoyDS 0.7.1
GAME_SUBTITLE1 := edicpop
GAME_SUBTITLE2 := edicpop.blogspot.com

# devkitPro's rules take the first bash in the PATH; on Windows that can be the one of WSL
export PATH := /usr/bin:$(PATH)

include $(DEVKITARM)/ds_rules

TARGET   := edpJoyDS
BUILD    := build
SOURCES  := src third_party/zlib third_party/tremor
INCLUDES := src
PICTURES := gfx/icons
FONTS    := gfx/fonts
ICON     := gfx/banner.bmp

#---------------------------------------------------------------------------------
# options for code generation
#---------------------------------------------------------------------------------
ARCH     := -march=armv5te -mtune=arm946e-s

CFLAGS   := -g -Wall -O2 -ffunction-sections -fdata-sections $(ARCH) $(INCLUDE) -DARM9
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS  := -g $(ARCH)
LDFLAGS   = -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS     := -lfat -ldswifi9 -lnds9
LIBDIRS  := $(LIBNDS) $(PORTLIBS)

#---------------------------------------------------------------------------------
ifneq ($(BUILD),$(notdir $(CURDIR)))
#---------------------------------------------------------------------------------

export OUTPUT    := $(CURDIR)/$(TARGET)
export GAME_ICON := $(CURDIR)/$(ICON)
export TOPDIR    := $(CURDIR)
export DEPSDIR   := $(CURDIR)/$(BUILD)
export VPATH     := $(foreach dir,$(SOURCES) $(PICTURES) $(FONTS) gfx,$(CURDIR)/$(dir))

CFILES   := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))

export PICTUREFILES := $(notdir $(wildcard $(PICTURES)/*.png))
export FONTFILES    := $(notdir $(wildcard $(FONTS)/*.png))

export LD             := $(CXX)
export OFILES_SOURCES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o)
export OFILES_GFX     := $(PICTUREFILES:.png=.o) $(FONTFILES:.png=.o)
export OFILES         := $(OFILES_SOURCES) $(OFILES_GFX)
export HFILES         := $(OFILES_GFX:.o=.h)

export INCLUDE  := $(foreach dir,$(INCLUDES) third_party/zlib third_party/tremor,-I$(CURDIR)/$(dir)) \
                   $(foreach dir,$(LIBDIRS),-I$(dir)/include) -I$(CURDIR)/$(BUILD)
export LIBPATHS := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)

.PHONY: $(BUILD) clean

$(BUILD):
	@mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	@echo clean ...
	@rm -fr $(BUILD) $(TARGET).elf $(TARGET).nds

#---------------------------------------------------------------------------------
else
#---------------------------------------------------------------------------------

$(OUTPUT).nds: $(OUTPUT).elf $(GAME_ICON)
$(OUTPUT).elf: $(OFILES)

# source files depend on generated headers
$(OFILES_SOURCES): $(HFILES)

# the libraries in third_party are old code: no warnings; Tremor wants signed characters
ZLIB_OFILES   := $(notdir $(patsubst %.c,%.o,$(wildcard $(TOPDIR)/third_party/zlib/*.c)))
TREMOR_OFILES := $(notdir $(patsubst %.c,%.o,$(wildcard $(TOPDIR)/third_party/tremor/*.c)))
$(ZLIB_OFILES):   CFLAGS += -std=gnu99 -w -include unistd.h
$(TREMOR_OFILES): CFLAGS += -std=gnu99 -w -D_ARM_ASSEM_ -fsigned-char

# pictures and fonts: grit writes the data and a header
$(PICTUREFILES:.png=.s): %.s: %.png picture.grit
	@echo $(notdir $<)
	@grit $< -ff../gfx/picture.grit -fts -o$*

$(FONTFILES:.png=.s): %.s: %.png font.grit
	@echo $(notdir $<)
	@grit $< -ff../gfx/font.grit -fts -o$*

$(HFILES): %.h: %.s ;

-include $(DEPSDIR)/*.d

#---------------------------------------------------------------------------------
endif
#---------------------------------------------------------------------------------
