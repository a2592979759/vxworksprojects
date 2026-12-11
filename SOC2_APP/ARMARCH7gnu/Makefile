# Wind River Workbench generated Makefile.
# Do not edit!!!
#
# The file ".wrmakefile" is the template used by the Wind River Workbench to
# generate the makefiles of this project. Add user-specific build targets and
# make rules only(!) in this project's ".wrmakefile" file. These will then be
# automatically dumped into the makefiles.

WIND_HOME := $(subst \,/,$(WIND_HOME))
WIND_BASE := $(subst \,/,$(WIND_BASE))
WIND_USR := $(subst \,/,$(WIND_USR))
WRVX_COMPBASE := $(subst \,/,$(WRVX_COMPBASE))

all : pre_build main_all post_build

_clean ::
	@echo "make: removing targets and objects of `pwd`"

TRACE=0
TRACEON=$(TRACE:0=@)
TRACE_FLAG=$(TRACEON:1=)

JOBS?=1
TARGET_JOBS?=$(JOBS)

MAKEFILE := Makefile

FLEXIBLE_BUILD := 1

BUILD_SPEC = ARMARCH7gnu
DEBUG_MODE = 1
ifeq ($(DEBUG_MODE),1)
MODE_DIR := Debug
else
MODE_DIR := NonDebug
endif
OBJ_DIR := .
WS_ROOT_DIR := G:/ls20241231/PS_project
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/SOC2_APP



#Global Build Macros
PROJECT_TYPE = DKM
DEFINES = 
EXPAND_DBG = 0


#BuildSpec specific Build Macros
VX_CPU_FAMILY = arm
CPU = ARMARCH7
TOOL_FAMILY = gnu
TOOL = gnu
TOOL_PATH = 
CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
VSB_DIR = $(WIND_BASE)/target/lib
VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LIBPATH = 
LIBS = 

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 

IDE_LIBRARIES = 

IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 



#BuildTool flags
ifeq ($(DEBUG_MODE),1)
DEBUGFLAGS_C-Compiler = -g
DEBUGFLAGS_C++-Compiler = -g
DEBUGFLAGS_Linker = -g
DEBUGFLAGS_Partial-Image-Linker = 
DEBUGFLAGS_Librarian = 
DEBUGFLAGS_Assembler = -g
else
DEBUGFLAGS_C-Compiler =  -O2 
DEBUGFLAGS_C++-Compiler =  -O2 
DEBUGFLAGS_Linker =  -O2 
DEBUGFLAGS_Partial-Image-Linker = 
DEBUGFLAGS_Librarian = 
DEBUGFLAGS_Assembler =  -O2 
endif


#Project Targets
PROJECT_TARGETS = SOC2_APP/$(MODE_DIR)/SOC2_APP.out \
	 SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage.o


#Rules

# SOC2_APP
ifeq ($(DEBUG_MODE),1)
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
SOC2_APP/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
SOC2_APP/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
SOC2_APP/$(MODE_DIR)/% : IDE_LIBRARIES = 
SOC2_APP/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
SOC2_APP/$(MODE_DIR)/% : PROJECT_TYPE = DKM
SOC2_APP/$(MODE_DIR)/% : DEFINES = 
SOC2_APP/$(MODE_DIR)/% : EXPAND_DBG = 0
SOC2_APP/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
SOC2_APP/$(MODE_DIR)/% : CPU = ARMARCH7
SOC2_APP/$(MODE_DIR)/% : TOOL_FAMILY = gnu
SOC2_APP/$(MODE_DIR)/% : TOOL = gnu
SOC2_APP/$(MODE_DIR)/% : TOOL_PATH = 
SOC2_APP/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
SOC2_APP/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
SOC2_APP/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
SOC2_APP/$(MODE_DIR)/% : LIBPATH = 
SOC2_APP/$(MODE_DIR)/% : LIBS = 
SOC2_APP/$(MODE_DIR)/% : OBJ_DIR := SOC2_APP/$(MODE_DIR)

OBJECTS_SOC2_APP = SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage.o

ifeq ($(TARGET_JOBS),1)
SOC2_APP/$(MODE_DIR)/SOC2_APP.out : $(OBJECTS_SOC2_APP)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";nmarm $(OBJECTS_SOC2_APP) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -fdollars-in-identifiers -Wall   $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL -T $(WIND_BASE)/target/h/tool/gnu/ldscripts/link.OUT -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_SOC2_APP) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
SOC2_APP/$(MODE_DIR)/SOC2_APP.out : SOC2_APP/$(MODE_DIR)/SOC2_APP.out_jobs

endif
SOC2_APP/$(MODE_DIR)/SOC2_APP_compile_file : $(FILE) ;

_clean :: SOC2_APP/$(MODE_DIR)/SOC2_APP_clean

SOC2_APP/$(MODE_DIR)/SOC2_APP_clean : 
	$(TRACE_FLAG)if [ -d "SOC2_APP" ]; then cd "SOC2_APP"; rm -rf $(MODE_DIR); fi


# SOC2_APP_partialImage
ifeq ($(DEBUG_MODE),1)
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
SOC2_APP_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
SOC2_APP_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
SOC2_APP_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
SOC2_APP_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
SOC2_APP_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
SOC2_APP_partialImage/$(MODE_DIR)/% : DEFINES = 
SOC2_APP_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
SOC2_APP_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
SOC2_APP_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
SOC2_APP_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = gnu
SOC2_APP_partialImage/$(MODE_DIR)/% : TOOL = gnu
SOC2_APP_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
SOC2_APP_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
SOC2_APP_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
SOC2_APP_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
SOC2_APP_partialImage/$(MODE_DIR)/% : LIBPATH = 
SOC2_APP_partialImage/$(MODE_DIR)/% : LIBS = 
SOC2_APP_partialImage/$(MODE_DIR)/% : OBJ_DIR := SOC2_APP_partialImage/$(MODE_DIR)

SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/bram.o : $(PRJ_ROOT_DIR)/bram.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/crc.o : $(PRJ_ROOT_DIR)/crc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/emio_gpio.o : $(PRJ_ROOT_DIR)/emio_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/loadingZ7.o : $(PRJ_ROOT_DIR)/loadingZ7.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/mac.o : $(PRJ_ROOT_DIR)/mac.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/main.o : $(PRJ_ROOT_DIR)/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/system.o : $(PRJ_ROOT_DIR)/system.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/client.o : $(PRJ_ROOT_DIR)/tcp/client.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/server.o : $(PRJ_ROOT_DIR)/tcp/server.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/socket.o : $(PRJ_ROOT_DIR)/tcp/socket.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ad_da.o : $(PRJ_ROOT_DIR)/test/ad_da.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ddr.o : $(PRJ_ROOT_DIR)/test/ddr.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/flash.o : $(PRJ_ROOT_DIR)/test/flash.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gpio.o : $(PRJ_ROOT_DIR)/test/gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gt.o : $(PRJ_ROOT_DIR)/test/gt.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/iic.o : $(PRJ_ROOT_DIR)/test/iic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/lvds.o : $(PRJ_ROOT_DIR)/test/lvds.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/sfp.o : $(PRJ_ROOT_DIR)/test/sfp.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/soc.o : $(PRJ_ROOT_DIR)/test/soc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/uart.o : $(PRJ_ROOT_DIR)/test/uart.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/testlog.o : $(PRJ_ROOT_DIR)/testlog.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/uartlite.o : $(PRJ_ROOT_DIR)/uartlite.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/version.o : $(PRJ_ROOT_DIR)/version.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_SOC2_APP_partialImage = SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/bram.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/crc.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/emio_gpio.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/loadingZ7.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/mac.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/main.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/system.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/client.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/server.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/socket.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ad_da.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ddr.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/flash.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gpio.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gt.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/iic.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/lvds.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/sfp.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/soc.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/uart.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/testlog.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/uartlite.o \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/version.o

ifeq ($(TARGET_JOBS),1)
SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage.o : $(OBJECTS_SOC2_APP_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL  -o "$@" $(OBJECTS_SOC2_APP_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage.o : SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage.o_jobs

endif
SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage_compile_file : $(FILE) ;

_clean :: SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage_clean

SOC2_APP_partialImage/$(MODE_DIR)/SOC2_APP_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "SOC2_APP_partialImage" ]; then cd "SOC2_APP_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/bram.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/crc.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/emio_gpio.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/loadingZ7.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/mac.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/main.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/system.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/client.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/server.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/tcp/socket.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ad_da.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/ddr.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/flash.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gpio.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/gt.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/iic.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/lvds.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/sfp.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/soc.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/test/uart.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/testlog.d \
	 SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/uartlite.d SOC2_APP_partialImage/$(MODE_DIR)/Objects/SOC2_APP/version.d
-include $(DEP_FILES)


WIND_SCOPETOOLS_BASE := $(subst \,/,$(WIND_SCOPETOOLS_BASE))

clean_scopetools :
	$(TRACE_FLAG)rm -rf $(PRJ_ROOT_DIR)/.coveragescope/db

CLEAN_STEP := clean_scopetools


-include $(PRJ_ROOT_DIR)/*.makefile

-include *.makefile

TARGET_JOBS_RULE=$(MAKE) -f $(MAKEFILE) --jobs $(TARGET_JOBS) $(MFLAGS) $* TARGET_JOBS=1
ifeq ($(JOBS),1)
main_all : external_build  $(PROJECT_TARGETS)
	@echo "make: built targets of `pwd`"
else
main_all : external_build 
	@$(MAKE) -f $(MAKEFILE) --jobs $(JOBS) $(MFLAGS) $(PROJECT_TARGETS) TARGET_JOBS=1 &&\
	echo "make: built targets of `pwd`"
endif 

# entry point for extending the build
external_build ::
	@echo ""

# main entry point for pre processing prior to the build
pre_build :: $(PRE_BUILD_STEP) generate_sources
	@echo ""

# entry point for generating sources prior to the build
generate_sources ::
	@echo ""

# main entry point for post processing after the build
post_build :: $(POST_BUILD_STEP) deploy_output
	@echo ""

# entry point for deploying output after the build
deploy_output ::
	@echo ""

clean :: external_clean $(CLEAN_STEP) _clean

# entry point for extending the build clean
external_clean ::
	@echo ""
