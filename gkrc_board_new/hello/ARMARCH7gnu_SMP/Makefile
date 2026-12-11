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
WS_ROOT_DIR := G:/Projectzhouyu/LS20250905/gkrc_board_new
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/hello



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
PROJECT_TARGETS = hello/$(MODE_DIR)/hello.out \
	 hello_partialImage/$(MODE_DIR)/hello_partialImage.o


#Rules

# hello
ifeq ($(DEBUG_MODE),1)
hello/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
hello/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
hello/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
hello/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
hello/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
hello/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
hello/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
hello/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
hello/$(MODE_DIR)/% : IDE_LIBRARIES = 
hello/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
hello/$(MODE_DIR)/% : PROJECT_TYPE = DKM
hello/$(MODE_DIR)/% : DEFINES = 
hello/$(MODE_DIR)/% : EXPAND_DBG = 0
hello/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
hello/$(MODE_DIR)/% : CPU = ARMARCH7
hello/$(MODE_DIR)/% : TOOL_FAMILY = gnu
hello/$(MODE_DIR)/% : TOOL = gnu
hello/$(MODE_DIR)/% : TOOL_PATH = 
hello/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
hello/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
hello/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
hello/$(MODE_DIR)/% : LIBPATH = 
hello/$(MODE_DIR)/% : LIBS = 
hello/$(MODE_DIR)/% : OBJ_DIR := hello/$(MODE_DIR)

OBJECTS_hello = hello_partialImage/$(MODE_DIR)/hello_partialImage.o

ifeq ($(TARGET_JOBS),1)
hello/$(MODE_DIR)/hello.out : $(OBJECTS_hello)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";nmarm $(OBJECTS_hello) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -fdollars-in-identifiers -Wall   $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL -T $(WIND_BASE)/target/h/tool/gnu/ldscripts/link.OUT -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_hello) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
hello/$(MODE_DIR)/hello.out : hello/$(MODE_DIR)/hello.out_jobs

endif
hello/$(MODE_DIR)/hello_compile_file : $(FILE) ;

_clean :: hello/$(MODE_DIR)/hello_clean

hello/$(MODE_DIR)/hello_clean : 
	$(TRACE_FLAG)if [ -d "hello" ]; then cd "hello"; rm -rf $(MODE_DIR); fi


# hello_partialImage
ifeq ($(DEBUG_MODE),1)
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -O2 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -O2 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -O2 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
hello_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -O2 
endif
hello_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip 
hello_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
hello_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_WRS_VX_SMP -D_WRS_CONFIG_SMP -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
hello_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
hello_partialImage/$(MODE_DIR)/% : DEFINES = 
hello_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
hello_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
hello_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
hello_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = gnu
hello_partialImage/$(MODE_DIR)/% : TOOL = gnu
hello_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
hello_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -fno-builtin -t7 -mfpu=vfp -mfloat-abi=softfp
hello_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib_smp
hello_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
hello_partialImage/$(MODE_DIR)/% : LIBPATH = 
hello_partialImage/$(MODE_DIR)/% : LIBS = 
hello_partialImage/$(MODE_DIR)/% : OBJ_DIR := hello_partialImage/$(MODE_DIR)

hello_partialImage/$(MODE_DIR)/Objects/hello/main.o : $(PRJ_ROOT_DIR)/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -ansi -fno-zero-initialized-in-bss  -Wall    -MD -MP $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_hello_partialImage = hello_partialImage/$(MODE_DIR)/Objects/hello/main.o

ifeq ($(TARGET_JOBS),1)
hello_partialImage/$(MODE_DIR)/hello_partialImage.o : $(OBJECTS_hello_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)ccarm -r -nostdlib -Wl,-X -Wl,-EL  -o "$@" $(OBJECTS_hello_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
hello_partialImage/$(MODE_DIR)/hello_partialImage.o : hello_partialImage/$(MODE_DIR)/hello_partialImage.o_jobs

endif
hello_partialImage/$(MODE_DIR)/hello_partialImage_compile_file : $(FILE) ;

_clean :: hello_partialImage/$(MODE_DIR)/hello_partialImage_clean

hello_partialImage/$(MODE_DIR)/hello_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "hello_partialImage" ]; then cd "hello_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := hello_partialImage/$(MODE_DIR)/Objects/hello/main.d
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
