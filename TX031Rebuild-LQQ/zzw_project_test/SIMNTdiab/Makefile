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

BUILD_SPEC = SIMNTdiab
DEBUG_MODE = 1
ifeq ($(DEBUG_MODE),1)
MODE_DIR := Debug
else
MODE_DIR := NonDebug
endif
OBJ_DIR := .
WS_ROOT_DIR := E:/vxworksProject/TX031Rebuild-LQQ
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/zzw_project_test



#Global Build Macros
PROJECT_TYPE = DKM
DEFINES = 
EXPAND_DBG = 0


#BuildSpec specific Build Macros
VX_CPU_FAMILY = simpc
CPU = SIMNT
TOOL_FAMILY = diab
TOOL = diab
TOOL_PATH = 
CC_ARCH_SPEC = -tX86LH:vxworks69
VSB_DIR = $(WIND_BASE)/target/lib
VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
LIBPATH = 
LIBS = 

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 

IDE_LIBRARIES = 

IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\"   -DIP_PORT_VXWORKS=69 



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
PROJECT_TARGETS = zzw_project_test/$(MODE_DIR)/zzw_project_test.out \
	 zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage.o


#Rules

# zzw_project_test
ifeq ($(DEBUG_MODE),1)
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zzw_project_test/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
zzw_project_test/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
zzw_project_test/$(MODE_DIR)/% : IDE_LIBRARIES = 
zzw_project_test/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\"   -DIP_PORT_VXWORKS=69 
zzw_project_test/$(MODE_DIR)/% : PROJECT_TYPE = DKM
zzw_project_test/$(MODE_DIR)/% : DEFINES = 
zzw_project_test/$(MODE_DIR)/% : EXPAND_DBG = 0
zzw_project_test/$(MODE_DIR)/% : VX_CPU_FAMILY = simpc
zzw_project_test/$(MODE_DIR)/% : CPU = SIMNT
zzw_project_test/$(MODE_DIR)/% : TOOL_FAMILY = diab
zzw_project_test/$(MODE_DIR)/% : TOOL = diab
zzw_project_test/$(MODE_DIR)/% : TOOL_PATH = 
zzw_project_test/$(MODE_DIR)/% : CC_ARCH_SPEC = -tX86LH:vxworks69
zzw_project_test/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
zzw_project_test/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
zzw_project_test/$(MODE_DIR)/% : LIBPATH = 
zzw_project_test/$(MODE_DIR)/% : LIBS = 
zzw_project_test/$(MODE_DIR)/% : OBJ_DIR := zzw_project_test/$(MODE_DIR)

OBJECTS_zzw_project_test = zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage.o

ifeq ($(TARGET_JOBS),1)
zzw_project_test/$(MODE_DIR)/zzw_project_test.out : $(OBJECTS_zzw_project_test)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";ddump -Ng $(OBJECTS_zzw_project_test) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c pentium -tags $(VSB_DIR)/tags/simpc/SIMNT/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dcc $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -Xdollar-in-ident -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations  $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dld -tX86LH:vxworks69 -X -r5 -f 0x90,1,1 -r4 -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_zzw_project_test) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
zzw_project_test/$(MODE_DIR)/zzw_project_test.out : zzw_project_test/$(MODE_DIR)/zzw_project_test.out_jobs

endif
zzw_project_test/$(MODE_DIR)/zzw_project_test_compile_file : $(FILE) ;

_clean :: zzw_project_test/$(MODE_DIR)/zzw_project_test_clean

zzw_project_test/$(MODE_DIR)/zzw_project_test_clean : 
	$(TRACE_FLAG)if [ -d "zzw_project_test" ]; then cd "zzw_project_test"; rm -rf $(MODE_DIR); fi


# zzw_project_test_partialImage
ifeq ($(DEBUG_MODE),1)
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
zzw_project_test_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
zzw_project_test_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
zzw_project_test_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
zzw_project_test_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\"   -DIP_PORT_VXWORKS=69 
zzw_project_test_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
zzw_project_test_partialImage/$(MODE_DIR)/% : DEFINES = 
zzw_project_test_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
zzw_project_test_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = simpc
zzw_project_test_partialImage/$(MODE_DIR)/% : CPU = SIMNT
zzw_project_test_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = diab
zzw_project_test_partialImage/$(MODE_DIR)/% : TOOL = diab
zzw_project_test_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
zzw_project_test_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -tX86LH:vxworks69
zzw_project_test_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
zzw_project_test_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
zzw_project_test_partialImage/$(MODE_DIR)/% : LIBPATH = 
zzw_project_test_partialImage/$(MODE_DIR)/% : LIBS = 
zzw_project_test_partialImage/$(MODE_DIR)/% : OBJ_DIR := zzw_project_test_partialImage/$(MODE_DIR)

zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/main.o : $(PRJ_ROOT_DIR)/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1458).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(1458).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1556).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(1556).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(2792).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(2792).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(4305).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(4305).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(5912).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(5912).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6281).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(6281).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6326).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(6326).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(7761).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(7761).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(849).o : $(PRJ_ROOT_DIR)/zzwTestProjectV2.si4project/Backup/main(849).c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_zzw_project_test_partialImage = zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/main.o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1458).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1556).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(2792).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(4305).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(5912).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6281).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6326).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(7761).o \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(849).o

ifeq ($(TARGET_JOBS),1)
zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage.o : $(OBJECTS_zzw_project_test_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dld -tX86LH:vxworks69 -X -r5 -f 0x90,1,1  -o "$@" $(OBJECTS_zzw_project_test_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage.o : zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage.o_jobs

endif
zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage_compile_file : $(FILE) ;

_clean :: zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage_clean

zzw_project_test_partialImage/$(MODE_DIR)/zzw_project_test_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "zzw_project_test_partialImage" ]; then cd "zzw_project_test_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/main.d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1458).d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(1556).d \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(2792).d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(4305).d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(5912).d \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6281).d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(6326).d zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(7761).d \
	 zzw_project_test_partialImage/$(MODE_DIR)/Objects/zzw_project_test/zzwTestProjectV2.si4project/Backup/main(849).d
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
