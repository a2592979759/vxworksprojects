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

BUILD_SPEC = ARMARCH7diab
DEBUG_MODE = 1
ifeq ($(DEBUG_MODE),1)
MODE_DIR := Debug
else
MODE_DIR := NonDebug
endif
OBJ_DIR := .
WS_ROOT_DIR := E:/vxworksProject/LS0905PSvx1
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/LS0905PSPro



#Global Build Macros
PROJECT_TYPE = DKM
DEFINES = 
EXPAND_DBG = 0


#BuildSpec specific Build Macros
VX_CPU_FAMILY = arm
CPU = ARMARCH7
TOOL_FAMILY = diab
TOOL = diab
TOOL_PATH = 
CC_ARCH_SPEC = -tARMV7LV:vxworks69
VSB_DIR = $(WIND_BASE)/target/lib
VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LIBPATH = 
LIBS = 

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/ap -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/base -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gic -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gpio -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/mac -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/route -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/src -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/wnl 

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
DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
DEBUGFLAGS_Linker =  -XO -Xsize-opt 
DEBUGFLAGS_Partial-Image-Linker = 
DEBUGFLAGS_Librarian = 
DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif


#Project Targets
PROJECT_TARGETS = LS0905PSPro/$(MODE_DIR)/LS0905PSPro.out \
	 LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage.o


#Rules

# LS0905PSPro
ifeq ($(DEBUG_MODE),1)
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
LS0905PSPro/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
LS0905PSPro/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/ap -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/base -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gic -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gpio -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/mac -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/route -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/src -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/wnl 
LS0905PSPro/$(MODE_DIR)/% : IDE_LIBRARIES = 
LS0905PSPro/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
LS0905PSPro/$(MODE_DIR)/% : PROJECT_TYPE = DKM
LS0905PSPro/$(MODE_DIR)/% : DEFINES = 
LS0905PSPro/$(MODE_DIR)/% : EXPAND_DBG = 0
LS0905PSPro/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
LS0905PSPro/$(MODE_DIR)/% : CPU = ARMARCH7
LS0905PSPro/$(MODE_DIR)/% : TOOL_FAMILY = diab
LS0905PSPro/$(MODE_DIR)/% : TOOL = diab
LS0905PSPro/$(MODE_DIR)/% : TOOL_PATH = 
LS0905PSPro/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
LS0905PSPro/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
LS0905PSPro/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LS0905PSPro/$(MODE_DIR)/% : LIBPATH = 
LS0905PSPro/$(MODE_DIR)/% : LIBS = 
LS0905PSPro/$(MODE_DIR)/% : OBJ_DIR := LS0905PSPro/$(MODE_DIR)

OBJECTS_LS0905PSPro = LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage.o

ifeq ($(TARGET_JOBS),1)
LS0905PSPro/$(MODE_DIR)/LS0905PSPro.out : $(OBJECTS_LS0905PSPro)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";ddump -Ng $(OBJECTS_LS0905PSPro) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dcc $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -Xdollar-in-ident -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations  $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5 -r4 -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_LS0905PSPro) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
LS0905PSPro/$(MODE_DIR)/LS0905PSPro.out : LS0905PSPro/$(MODE_DIR)/LS0905PSPro.out_jobs

endif
LS0905PSPro/$(MODE_DIR)/LS0905PSPro_compile_file : $(FILE) ;

_clean :: LS0905PSPro/$(MODE_DIR)/LS0905PSPro_clean

LS0905PSPro/$(MODE_DIR)/LS0905PSPro_clean : 
	$(TRACE_FLAG)if [ -d "LS0905PSPro" ]; then cd "LS0905PSPro"; rm -rf $(MODE_DIR); fi


# LS0905PSPro_partialImage
ifeq ($(DEBUG_MODE),1)
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
LS0905PSPro_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/ap -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/base -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gic -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/gpio -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/mac -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/route -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/src -IE:/vxworksProject/LS0905PSvx1/LS0905PSPro/wnl 
LS0905PSPro_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
LS0905PSPro_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
LS0905PSPro_partialImage/$(MODE_DIR)/% : DEFINES = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
LS0905PSPro_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
LS0905PSPro_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
LS0905PSPro_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = diab
LS0905PSPro_partialImage/$(MODE_DIR)/% : TOOL = diab
LS0905PSPro_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
LS0905PSPro_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
LS0905PSPro_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LS0905PSPro_partialImage/$(MODE_DIR)/% : LIBPATH = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : LIBS = 
LS0905PSPro_partialImage/$(MODE_DIR)/% : OBJ_DIR := LS0905PSPro_partialImage/$(MODE_DIR)

LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/ap_getcmd.o : $(PRJ_ROOT_DIR)/ap/ap_getcmd.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/set_node_id_and_ip.o : $(PRJ_ROOT_DIR)/ap/set_node_id_and_ip.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/udp_port_func.o : $(PRJ_ROOT_DIR)/ap/udp_port_func.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/commonvx.o : $(PRJ_ROOT_DIR)/base/commonvx.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/syscalls.o : $(PRJ_ROOT_DIR)/base/syscalls.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gic/vxGic.o : $(PRJ_ROOT_DIR)/gic/vxGic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmql_gpio.o : $(PRJ_ROOT_DIR)/gpio/fmql_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmsh_gpio.o : $(PRJ_ROOT_DIR)/gpio/fmsh_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_downlink.o : $(PRJ_ROOT_DIR)/mac/hm_downlink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_rtt.o : $(PRJ_ROOT_DIR)/mac/hm_rtt.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_time_control.o : $(PRJ_ROOT_DIR)/mac/hm_time_control.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_uplink.o : $(PRJ_ROOT_DIR)/mac/hm_uplink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_data.o : $(PRJ_ROOT_DIR)/mac/mac_data.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_fre_hopping.o : $(PRJ_ROOT_DIR)/mac/mac_fre_hopping.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_frequency_hopper.o : $(PRJ_ROOT_DIR)/mac/mac_frequency_hopper.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_main_task.o : $(PRJ_ROOT_DIR)/mac/mac_main_task.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_task_init.o : $(PRJ_ROOT_DIR)/mac/mac_task_init.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_IAR_route.o : $(PRJ_ROOT_DIR)/route/hm_IAR_route.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_ICR_route.o : $(PRJ_ROOT_DIR)/route/hm_ICR_route.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/bram.o : $(PRJ_ROOT_DIR)/src/bram.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/gpio_emio.o : $(PRJ_ROOT_DIR)/src/gpio_emio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/mac.o : $(PRJ_ROOT_DIR)/src/mac.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/main.o : $(PRJ_ROOT_DIR)/src/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/pldriver.o : $(PRJ_ROOT_DIR)/src/pldriver.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/scData.o : $(PRJ_ROOT_DIR)/src/scData.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/softwareVersion.o : $(PRJ_ROOT_DIR)/src/softwareVersion.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_com.o : $(PRJ_ROOT_DIR)/wnl/hl_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_dtss_dllist.o : $(PRJ_ROOT_DIR)/wnl/hl_dtss_dllist.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_protocolmanage.o : $(PRJ_ROOT_DIR)/wnl/hl_protocolmanage.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_com.o : $(PRJ_ROOT_DIR)/wnl/mac_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_packpdu.o : $(PRJ_ROOT_DIR)/wnl/mac_packpdu.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_parsepdu.o : $(PRJ_ROOT_DIR)/wnl/mac_parsepdu.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/rlc.o : $(PRJ_ROOT_DIR)/wnl/rlc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc.o : $(PRJ_ROOT_DIR)/wnl/wnc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_route.o : $(PRJ_ROOT_DIR)/wnl/wnc_route.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_com.o : $(PRJ_ROOT_DIR)/wnl/wnc_rrm_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_data_proc.o : $(PRJ_ROOT_DIR)/wnl/wnc_rrm_data_proc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_dpch_state_maintain.o : $(PRJ_ROOT_DIR)/wnl/wnc_rrm_dpch_state_maintain.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_ntr_dllist.o : $(PRJ_ROOT_DIR)/wnl/wnc_rrm_ntr_dllist.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_res_proc.o : $(PRJ_ROOT_DIR)/wnl/wnc_rrm_res_proc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnu.o : $(PRJ_ROOT_DIR)/wnl/wnu.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c89  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_LS0905PSPro_partialImage = LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/ap_getcmd.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/set_node_id_and_ip.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/udp_port_func.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/commonvx.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/syscalls.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gic/vxGic.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmql_gpio.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmsh_gpio.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_downlink.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_rtt.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_time_control.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_uplink.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_data.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_fre_hopping.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_frequency_hopper.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_main_task.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_task_init.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_IAR_route.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_ICR_route.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/bram.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/gpio_emio.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/mac.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/main.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/pldriver.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/scData.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/softwareVersion.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_com.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_dtss_dllist.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_protocolmanage.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_com.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_packpdu.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_parsepdu.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/rlc.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_route.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_com.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_data_proc.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_dpch_state_maintain.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_ntr_dllist.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_res_proc.o \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnu.o

ifeq ($(TARGET_JOBS),1)
LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage.o : $(OBJECTS_LS0905PSPro_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5  -o "$@" $(OBJECTS_LS0905PSPro_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage.o : LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage.o_jobs

endif
LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage_compile_file : $(FILE) ;

_clean :: LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage_clean

LS0905PSPro_partialImage/$(MODE_DIR)/LS0905PSPro_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "LS0905PSPro_partialImage" ]; then cd "LS0905PSPro_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/ap_getcmd.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/set_node_id_and_ip.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/ap/udp_port_func.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/commonvx.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/base/syscalls.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gic/vxGic.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmql_gpio.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/gpio/fmsh_gpio.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_downlink.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_rtt.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_time_control.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/hm_uplink.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_data.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_fre_hopping.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_frequency_hopper.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_main_task.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/mac/mac_task_init.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_IAR_route.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/route/hm_ICR_route.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/bram.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/gpio_emio.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/mac.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/main.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/pldriver.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/scData.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/src/softwareVersion.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_com.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_dtss_dllist.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/hl_protocolmanage.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_com.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_packpdu.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/mac_parsepdu.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/rlc.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_route.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_com.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_data_proc.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_dpch_state_maintain.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_ntr_dllist.d \
	 LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnc_rrm_res_proc.d LS0905PSPro_partialImage/$(MODE_DIR)/Objects/LS0905PSPro/wnl/wnu.d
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
