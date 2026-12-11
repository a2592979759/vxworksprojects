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

BUILD_SPEC = ARMARCH7diab_SMP
DEBUG_MODE = 1
ifeq ($(DEBUG_MODE),1)
MODE_DIR := Debug
else
MODE_DIR := NonDebug
endif
OBJ_DIR := .
WS_ROOT_DIR := E:/vxworksProject/TX031Rebuild-LQQ
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/gkrc-zj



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
VSB_DIR = $(WIND_BASE)/target/lib_smp
VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LIBPATH = 
LIBS = 

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 

IDE_LIBRARIES = 

IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 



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
PROJECT_TARGETS = zjsz-app/$(MODE_DIR)/zjsz-app.out \
	 zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage.o


#Rules

# zjsz-app
ifeq ($(DEBUG_MODE),1)
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zjsz-app/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
zjsz-app/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
zjsz-app/$(MODE_DIR)/% : IDE_LIBRARIES = 
zjsz-app/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
zjsz-app/$(MODE_DIR)/% : PROJECT_TYPE = DKM
zjsz-app/$(MODE_DIR)/% : DEFINES = 
zjsz-app/$(MODE_DIR)/% : EXPAND_DBG = 0
zjsz-app/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
zjsz-app/$(MODE_DIR)/% : CPU = ARMARCH7
zjsz-app/$(MODE_DIR)/% : TOOL_FAMILY = diab
zjsz-app/$(MODE_DIR)/% : TOOL = diab
zjsz-app/$(MODE_DIR)/% : TOOL_PATH = 
zjsz-app/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
zjsz-app/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
zjsz-app/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
zjsz-app/$(MODE_DIR)/% : LIBPATH = 
zjsz-app/$(MODE_DIR)/% : LIBS = 
zjsz-app/$(MODE_DIR)/% : OBJ_DIR := zjsz-app/$(MODE_DIR)

OBJECTS_zjsz-app = zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage.o

ifeq ($(TARGET_JOBS),1)
zjsz-app/$(MODE_DIR)/zjsz-app.out : $(OBJECTS_zjsz-app)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";ddump -Ng $(OBJECTS_zjsz-app) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dcc $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -Xdollar-in-ident -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations  $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5 -r4 -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_zjsz-app) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
zjsz-app/$(MODE_DIR)/zjsz-app.out : zjsz-app/$(MODE_DIR)/zjsz-app.out_jobs

endif
zjsz-app/$(MODE_DIR)/zjsz-app_compile_file : $(FILE) ;

_clean :: zjsz-app/$(MODE_DIR)/zjsz-app_clean

zjsz-app/$(MODE_DIR)/zjsz-app_clean : 
	$(TRACE_FLAG)if [ -d "zjsz-app" ]; then cd "zjsz-app"; rm -rf $(MODE_DIR); fi


# zjsz-app_partialImage
ifeq ($(DEBUG_MODE),1)
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zjsz-app_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
zjsz-app_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
zjsz-app_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
zjsz-app_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
zjsz-app_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
zjsz-app_partialImage/$(MODE_DIR)/% : DEFINES = 
zjsz-app_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
zjsz-app_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
zjsz-app_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
zjsz-app_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = diab
zjsz-app_partialImage/$(MODE_DIR)/% : TOOL = diab
zjsz-app_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
zjsz-app_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
zjsz-app_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
zjsz-app_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
zjsz-app_partialImage/$(MODE_DIR)/% : LIBPATH = 
zjsz-app_partialImage/$(MODE_DIR)/% : LIBS = 
zjsz-app_partialImage/$(MODE_DIR)/% : OBJ_DIR := zjsz-app_partialImage/$(MODE_DIR)

zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/FiberRecv.o : $(PRJ_ROOT_DIR)/FiberRecv.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/autoTest.o : $(PRJ_ROOT_DIR)/autoTest.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/bram.o : $(PRJ_ROOT_DIR)/bram.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common.o : $(PRJ_ROOT_DIR)/common.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common_allfile.o : $(PRJ_ROOT_DIR)/common_allfile.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/crc.o : $(PRJ_ROOT_DIR)/crc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/ddr.o : $(PRJ_ROOT_DIR)/ddr.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/debugSysLog.o : $(PRJ_ROOT_DIR)/debugSysLog.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/dma.o : $(PRJ_ROOT_DIR)/dma.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpio_emio.o : $(PRJ_ROOT_DIR)/gpio_emio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpreg.o : $(PRJ_ROOT_DIR)/gpreg.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/interlvPara.o : $(PRJ_ROOT_DIR)/interlvPara.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/mac.o : $(PRJ_ROOT_DIR)/mac.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/main.o : $(PRJ_ROOT_DIR)/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pldriver.o : $(PRJ_ROOT_DIR)/pldriver.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pn_calc.o : $(PRJ_ROOT_DIR)/pn_calc.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/public_debug.o : $(PRJ_ROOT_DIR)/public_debug.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/remoteUpdate.o : $(PRJ_ROOT_DIR)/remoteUpdate.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/scData.o : $(PRJ_ROOT_DIR)/scData.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/selectMap.o : $(PRJ_ROOT_DIR)/selectMap.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/tcpServer.o : $(PRJ_ROOT_DIR)/tcpServer.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/testFun.o : $(PRJ_ROOT_DIR)/testFun.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -Xcode-absolute-far $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_zjsz-app_partialImage = zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/FiberRecv.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/autoTest.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/bram.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common_allfile.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/crc.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/ddr.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/debugSysLog.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/dma.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpio_emio.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpreg.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/interlvPara.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/mac.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/main.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pldriver.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pn_calc.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/public_debug.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/remoteUpdate.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/scData.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/selectMap.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/tcpServer.o \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/testFun.o

ifeq ($(TARGET_JOBS),1)
zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage.o : $(OBJECTS_zjsz-app_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5  -o "$@" $(OBJECTS_zjsz-app_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage.o : zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage.o_jobs

endif
zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage_compile_file : $(FILE) ;

_clean :: zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage_clean

zjsz-app_partialImage/$(MODE_DIR)/zjsz-app_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "zjsz-app_partialImage" ]; then cd "zjsz-app_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/FiberRecv.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/autoTest.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/bram.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/common_allfile.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/crc.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/ddr.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/debugSysLog.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/dma.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpio_emio.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/gpreg.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/interlvPara.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/mac.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/main.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pldriver.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/pn_calc.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/public_debug.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/remoteUpdate.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/scData.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/selectMap.d zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/tcpServer.d \
	 zjsz-app_partialImage/$(MODE_DIR)/Objects/gkrc-zj/testFun.d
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
