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
WS_ROOT_DIR := E:/vxworksProject/064_PS_ZZW_Project
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/gkrc_soc1_app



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

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/commonHeader -I$(PRJ_ROOT_DIR)/HARDWARE -I$(PRJ_ROOT_DIR)/NETWORK/TCP -I$(PRJ_ROOT_DIR)/NETWORK/UDP -I$(PRJ_ROOT_DIR)/SOFTWARE -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ 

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
PROJECT_TARGETS = gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app.out \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage.o


#Rules

# gkrc_soc1_app
ifeq ($(DEBUG_MODE),1)
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
gkrc_soc1_app/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
gkrc_soc1_app/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/commonHeader -I$(PRJ_ROOT_DIR)/HARDWARE -I$(PRJ_ROOT_DIR)/NETWORK/TCP -I$(PRJ_ROOT_DIR)/NETWORK/UDP -I$(PRJ_ROOT_DIR)/SOFTWARE -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ 
gkrc_soc1_app/$(MODE_DIR)/% : IDE_LIBRARIES = 
gkrc_soc1_app/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
gkrc_soc1_app/$(MODE_DIR)/% : PROJECT_TYPE = DKM
gkrc_soc1_app/$(MODE_DIR)/% : DEFINES = 
gkrc_soc1_app/$(MODE_DIR)/% : EXPAND_DBG = 0
gkrc_soc1_app/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
gkrc_soc1_app/$(MODE_DIR)/% : CPU = ARMARCH7
gkrc_soc1_app/$(MODE_DIR)/% : TOOL_FAMILY = gnu
gkrc_soc1_app/$(MODE_DIR)/% : TOOL = gnu
gkrc_soc1_app/$(MODE_DIR)/% : TOOL_PATH = 
gkrc_soc1_app/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
gkrc_soc1_app/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
gkrc_soc1_app/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
gkrc_soc1_app/$(MODE_DIR)/% : LIBPATH = 
gkrc_soc1_app/$(MODE_DIR)/% : LIBS = 
gkrc_soc1_app/$(MODE_DIR)/% : OBJ_DIR := gkrc_soc1_app/$(MODE_DIR)

OBJECTS_gkrc_soc1_app = gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage.o

ifeq ($(TARGET_JOBS),1)
gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app.out : $(OBJECTS_gkrc_soc1_app)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";nmarm $(OBJECTS_gkrc_soc1_app) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -fdollars-in-identifiers -Wall   $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL -T $(WIND_BASE)/target/h/tool/gnu/ldscripts/link.OUT -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_gkrc_soc1_app) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app.out : gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app.out_jobs

endif
gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app_compile_file : $(FILE) ;

_clean :: gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app_clean

gkrc_soc1_app/$(MODE_DIR)/gkrc_soc1_app_clean : 
	$(TRACE_FLAG)if [ -d "gkrc_soc1_app" ]; then cd "gkrc_soc1_app"; rm -rf $(MODE_DIR); fi


# gkrc_soc1_app_partialImage
ifeq ($(DEBUG_MODE),1)
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/commonHeader -I$(PRJ_ROOT_DIR)/HARDWARE -I$(PRJ_ROOT_DIR)/NETWORK/TCP -I$(PRJ_ROOT_DIR)/NETWORK/UDP -I$(PRJ_ROOT_DIR)/SOFTWARE -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : DEFINES = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = gnu
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : TOOL = gnu
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : LIBPATH = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : LIBS = 
gkrc_soc1_app_partialImage/$(MODE_DIR)/% : OBJ_DIR := gkrc_soc1_app_partialImage/$(MODE_DIR)

gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/CRC.o : $(PRJ_ROOT_DIR)/CRC.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/bram.o : $(PRJ_ROOT_DIR)/HARDWARE/bram.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/gpioDriver.o : $(PRJ_ROOT_DIR)/HARDWARE/gpioDriver.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/interruptGic.o : $(PRJ_ROOT_DIR)/HARDWARE/interruptGic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/loadFPGA.o : $(PRJ_ROOT_DIR)/HARDWARE/loadFPGA.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/TCP/tcpServer.o : $(PRJ_ROOT_DIR)/NETWORK/TCP/tcpServer.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/UDP/udpFunction.o : $(PRJ_ROOT_DIR)/NETWORK/UDP/udpFunction.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/getSoftVersion.o : $(PRJ_ROOT_DIR)/SOFTWARE/getSoftVersion.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/softCrc.o : $(PRJ_ROOT_DIR)/SOFTWARE/softCrc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/ap/ap_getcmd.o : $(PRJ_ROOT_DIR)/ap/ap_getcmd.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/base_com.o : $(PRJ_ROOT_DIR)/base_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_downlink.o : $(PRJ_ROOT_DIR)/mac/hm_downlink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_time_control.o : $(PRJ_ROOT_DIR)/mac/hm_time_control.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_uplink.o : $(PRJ_ROOT_DIR)/mac/hm_uplink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_com.o : $(PRJ_ROOT_DIR)/mac/mac_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_main_task.o : $(PRJ_ROOT_DIR)/mac/mac_main_task.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_process.o : $(PRJ_ROOT_DIR)/mac/mac_recv_process.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_task.o : $(PRJ_ROOT_DIR)/mac/mac_recv_task.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/wnc_route.o : $(PRJ_ROOT_DIR)/mac/wnc_route.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/main.o : $(PRJ_ROOT_DIR)/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/task_init.o : $(PRJ_ROOT_DIR)/task_init.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/testFunction.o : $(PRJ_ROOT_DIR)/testFunction.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_gkrc_soc1_app_partialImage = gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/CRC.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/bram.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/gpioDriver.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/interruptGic.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/loadFPGA.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/TCP/tcpServer.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/UDP/udpFunction.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/getSoftVersion.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/softCrc.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/ap/ap_getcmd.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/base_com.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_downlink.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_time_control.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_uplink.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_com.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_main_task.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_process.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_task.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/wnc_route.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/main.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/task_init.o \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/testFunction.o

ifeq ($(TARGET_JOBS),1)
gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage.o : $(OBJECTS_gkrc_soc1_app_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL  -o "$@" $(OBJECTS_gkrc_soc1_app_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage.o : gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage.o_jobs

endif
gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage_compile_file : $(FILE) ;

_clean :: gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage_clean

gkrc_soc1_app_partialImage/$(MODE_DIR)/gkrc_soc1_app_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "gkrc_soc1_app_partialImage" ]; then cd "gkrc_soc1_app_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/CRC.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/bram.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/gpioDriver.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/interruptGic.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/HARDWARE/loadFPGA.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/TCP/tcpServer.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/NETWORK/UDP/udpFunction.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/getSoftVersion.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/SOFTWARE/softCrc.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/ap/ap_getcmd.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/base_com.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_downlink.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_time_control.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/hm_uplink.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_com.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_main_task.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_process.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/mac_recv_task.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/mac/wnc_route.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/main.d gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/task_init.d \
	 gkrc_soc1_app_partialImage/$(MODE_DIR)/Objects/gkrc_soc1_app/testFunction.d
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
