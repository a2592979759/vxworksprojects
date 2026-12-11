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

BUILD_SPEC = ARMARCH7gnu_SMP
DEBUG_MODE = 1
ifeq ($(DEBUG_MODE),1)
MODE_DIR := Debug
else
MODE_DIR := NonDebug
endif
OBJ_DIR := .
WS_ROOT_DIR := D:/ls20230009vxworks/vx_bootrom
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/test_load_z7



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
DEBUGFLAGS_C-Compiler =  -O2 
DEBUGFLAGS_C++-Compiler =  -O2 
DEBUGFLAGS_Linker =  -O2 
DEBUGFLAGS_Partial-Image-Linker = 
DEBUGFLAGS_Librarian = 
DEBUGFLAGS_Assembler =  -O2 
endif


#Project Targets
PROJECT_TARGETS = test_load_z7/$(MODE_DIR)/test_load_z7.out \
	 test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage.o


#Rules

# test_load_z7
ifeq ($(DEBUG_MODE),1)
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
test_load_z7/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
test_load_z7/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
test_load_z7/$(MODE_DIR)/% : IDE_LIBRARIES = 
test_load_z7/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
test_load_z7/$(MODE_DIR)/% : PROJECT_TYPE = DKM
test_load_z7/$(MODE_DIR)/% : DEFINES = 
test_load_z7/$(MODE_DIR)/% : EXPAND_DBG = 0
test_load_z7/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
test_load_z7/$(MODE_DIR)/% : CPU = ARMARCH7
test_load_z7/$(MODE_DIR)/% : TOOL_FAMILY = gnu
test_load_z7/$(MODE_DIR)/% : TOOL = gnu
test_load_z7/$(MODE_DIR)/% : TOOL_PATH = 
test_load_z7/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
test_load_z7/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
test_load_z7/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
test_load_z7/$(MODE_DIR)/% : LIBPATH = 
test_load_z7/$(MODE_DIR)/% : LIBS = 
test_load_z7/$(MODE_DIR)/% : OBJ_DIR := test_load_z7/$(MODE_DIR)

OBJECTS_test_load_z7 = test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage.o

ifeq ($(TARGET_JOBS),1)
test_load_z7/$(MODE_DIR)/test_load_z7.out : $(OBJECTS_test_load_z7)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";nmarm $(OBJECTS_test_load_z7) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -fdollars-in-identifiers -Wall   $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL -T $(WIND_BASE)/target/h/tool/gnu/ldscripts/link.OUT -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_test_load_z7) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
test_load_z7/$(MODE_DIR)/test_load_z7.out : test_load_z7/$(MODE_DIR)/test_load_z7.out_jobs

endif
test_load_z7/$(MODE_DIR)/test_load_z7_compile_file : $(FILE) ;

_clean :: test_load_z7/$(MODE_DIR)/test_load_z7_clean

test_load_z7/$(MODE_DIR)/test_load_z7_clean : 
	$(TRACE_FLAG)if [ -d "test_load_z7" ]; then cd "test_load_z7"; rm -rf $(MODE_DIR); fi


# test_load_z7_partialImage
ifeq ($(DEBUG_MODE),1)
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
test_load_z7_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
test_load_z7_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
test_load_z7_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
test_load_z7_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
test_load_z7_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
test_load_z7_partialImage/$(MODE_DIR)/% : DEFINES = 
test_load_z7_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
test_load_z7_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
test_load_z7_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
test_load_z7_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = gnu
test_load_z7_partialImage/$(MODE_DIR)/% : TOOL = gnu
test_load_z7_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
test_load_z7_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
test_load_z7_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
test_load_z7_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
test_load_z7_partialImage/$(MODE_DIR)/% : LIBPATH = 
test_load_z7_partialImage/$(MODE_DIR)/% : LIBS = 
test_load_z7_partialImage/$(MODE_DIR)/% : OBJ_DIR := test_load_z7_partialImage/$(MODE_DIR)

test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/emio_gpio.o : $(PRJ_ROOT_DIR)/emio_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/loadingZ7.o : $(PRJ_ROOT_DIR)/loadingZ7.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP -std=c99 -mlong-calls $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_test_load_z7_partialImage = test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/emio_gpio.o \
	 test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/loadingZ7.o

ifeq ($(TARGET_JOBS),1)
test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage.o : $(OBJECTS_test_load_z7_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL  -o "$@" $(OBJECTS_test_load_z7_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage.o : test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage.o_jobs

endif
test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage_compile_file : $(FILE) ;

_clean :: test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage_clean

test_load_z7_partialImage/$(MODE_DIR)/test_load_z7_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "test_load_z7_partialImage" ]; then cd "test_load_z7_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/emio_gpio.d test_load_z7_partialImage/$(MODE_DIR)/Objects/test_load_z7/loadingZ7.d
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
