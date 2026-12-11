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
WS_ROOT_DIR := E:/vxworksProject/TX031Rebuild-LQQ
PRJ_ROOT_DIR := $(WS_ROOT_DIR)/appgpsrecv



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

IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/src -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/axi_spi_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/bsp_instance_handles -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/gpio_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/irq_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/ps_iic_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_bsp_com_lib -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7 -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic -I$(PRJ_ROOT_DIR)/web_function -I$(PRJ_ROOT_DIR)/web_function/cJSON -I$(PRJ_ROOT_DIR)/web_function/src 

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
PROJECT_TARGETS = appgpsrecv/$(MODE_DIR)/appgpsrecv.out \
	 appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage.o


#Rules

# appgpsrecv
ifeq ($(DEBUG_MODE),1)
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
appgpsrecv/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
appgpsrecv/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/src -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/axi_spi_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/bsp_instance_handles -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/gpio_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/irq_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/ps_iic_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_bsp_com_lib -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7 -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic -I$(PRJ_ROOT_DIR)/web_function -I$(PRJ_ROOT_DIR)/web_function/cJSON -I$(PRJ_ROOT_DIR)/web_function/src 
appgpsrecv/$(MODE_DIR)/% : IDE_LIBRARIES = 
appgpsrecv/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
appgpsrecv/$(MODE_DIR)/% : PROJECT_TYPE = DKM
appgpsrecv/$(MODE_DIR)/% : DEFINES = 
appgpsrecv/$(MODE_DIR)/% : EXPAND_DBG = 0
appgpsrecv/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
appgpsrecv/$(MODE_DIR)/% : CPU = ARMARCH7
appgpsrecv/$(MODE_DIR)/% : TOOL_FAMILY = diab
appgpsrecv/$(MODE_DIR)/% : TOOL = diab
appgpsrecv/$(MODE_DIR)/% : TOOL_PATH = 
appgpsrecv/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
appgpsrecv/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
appgpsrecv/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
appgpsrecv/$(MODE_DIR)/% : LIBPATH = 
appgpsrecv/$(MODE_DIR)/% : LIBS = 
appgpsrecv/$(MODE_DIR)/% : OBJ_DIR := appgpsrecv/$(MODE_DIR)

OBJECTS_appgpsrecv = appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage.o

ifeq ($(TARGET_JOBS),1)
appgpsrecv/$(MODE_DIR)/appgpsrecv.out : $(OBJECTS_appgpsrecv)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@";rm -f "$@";ddump -Ng $(OBJECTS_appgpsrecv) | tclsh $(WIND_BASE)/host/resource/hutils/tcl/munch.tcl -c arm -tags $(VSB_DIR)/tags/arm/ARMARCH7/common/dkm.tags > $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dcc $(DEBUGFLAGS_Linker) $(CC_ARCH_SPEC) -Xdollar-in-ident -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations  $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES)  $(IDE_DEFINES) $(DEFINES) -o $(OBJ_DIR)/ctdt.o -c $(OBJ_DIR)/ctdt.c; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5 -r4 -o "$@" $(OBJ_DIR)/ctdt.o $(OBJECTS_appgpsrecv) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
appgpsrecv/$(MODE_DIR)/appgpsrecv.out : appgpsrecv/$(MODE_DIR)/appgpsrecv.out_jobs

endif
appgpsrecv/$(MODE_DIR)/appgpsrecv_compile_file : $(FILE) ;

_clean :: appgpsrecv/$(MODE_DIR)/appgpsrecv_clean

appgpsrecv/$(MODE_DIR)/appgpsrecv_clean : 
	$(TRACE_FLAG)if [ -d "appgpsrecv" ]; then cd "appgpsrecv"; rm -rf $(MODE_DIR); fi


# appgpsrecv_partialImage
ifeq ($(DEBUG_MODE),1)
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler = -g
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler = -g
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker = -g
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler = -g
else
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C-Compiler =  -XO -Xsize-opt 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_C++-Compiler =  -XO -Xsize-opt 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Linker =  -XO -Xsize-opt 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Partial-Image-Linker = 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Librarian = 
appgpsrecv_partialImage/$(MODE_DIR)/% : DEBUGFLAGS_Assembler =  -XO -Xsize-opt 
endif
appgpsrecv_partialImage/$(MODE_DIR)/% : IDE_INCLUDES = -I$(WIND_BASE)/target/h -I$(WIND_BASE)/target/h/wrn/coreip -I$(PRJ_ROOT_DIR)/mac -I$(PRJ_ROOT_DIR)/ap -I$(PRJ_ROOT_DIR)/src -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/axi_spi_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/bsp_instance_handles -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/gpio_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/irq_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/ps_iic_handle -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_bsp_com_lib -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7 -I$(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic -I$(PRJ_ROOT_DIR)/web_function -I$(PRJ_ROOT_DIR)/web_function/cJSON -I$(PRJ_ROOT_DIR)/web_function/src 
appgpsrecv_partialImage/$(MODE_DIR)/% : IDE_LIBRARIES = 
appgpsrecv_partialImage/$(MODE_DIR)/% : IDE_DEFINES = -DCPU=_VX_$(CPU) -DTOOL_FAMILY=$(TOOL_FAMILY) -DTOOL=$(TOOL) -D_WRS_KERNEL -D_VSB_CONFIG_FILE=\"$(VSB_DIR)/h/config/vsbConfig.h\" -DARMEL -DARMEL  -DARM_USE_VFP -DARM_USE_VFP -DIP_PORT_VXWORKS=69 
appgpsrecv_partialImage/$(MODE_DIR)/% : PROJECT_TYPE = DKM
appgpsrecv_partialImage/$(MODE_DIR)/% : DEFINES = 
appgpsrecv_partialImage/$(MODE_DIR)/% : EXPAND_DBG = 0
appgpsrecv_partialImage/$(MODE_DIR)/% : VX_CPU_FAMILY = arm
appgpsrecv_partialImage/$(MODE_DIR)/% : CPU = ARMARCH7
appgpsrecv_partialImage/$(MODE_DIR)/% : TOOL_FAMILY = diab
appgpsrecv_partialImage/$(MODE_DIR)/% : TOOL = diab
appgpsrecv_partialImage/$(MODE_DIR)/% : TOOL_PATH = 
appgpsrecv_partialImage/$(MODE_DIR)/% : CC_ARCH_SPEC = -tARMV7LV:vxworks69
appgpsrecv_partialImage/$(MODE_DIR)/% : VSB_DIR = $(WIND_BASE)/target/lib
appgpsrecv_partialImage/$(MODE_DIR)/% : VSB_CONFIG_FILE = $(VSB_DIR)/h/config/vsbConfig.h
appgpsrecv_partialImage/$(MODE_DIR)/% : LIBPATH = 
appgpsrecv_partialImage/$(MODE_DIR)/% : LIBS = 
appgpsrecv_partialImage/$(MODE_DIR)/% : OBJ_DIR := appgpsrecv_partialImage/$(MODE_DIR)

appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_getcmd.o : $(PRJ_ROOT_DIR)/ap/ap_getcmd.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_reportcmd.o : $(PRJ_ROOT_DIR)/ap/ap_reportcmd.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/zzw_control.o : $(PRJ_ROOT_DIR)/ap/zzw_control.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmql_gpio.o : $(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmql_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmsh_gpio.o : $(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmsh_gpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic/vx_fmsh_gic.o : $(PRJ_ROOT_DIR)/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic/vx_fmsh_gic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/axi_spi_handle/axi_spi_handle.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/axi_spi_handle/axi_spi_handle.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/bsp_instance_handles/bsp_instance_handles.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/bsp_instance_handles/bsp_instance_handles.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/gpio_handle/gpio_handle.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/gpio_handle/gpio_handle.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/interrupt.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/irq_handle/interrupt.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/irq_handle.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/irq_handle/irq_handle.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/ps_iic_handle/ps_iic_handle.o : $(PRJ_ROOT_DIR)/drivers_and_handles/total_bsp_handles/ps_iic_handle/ps_iic_handle.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/AXI_GPIO.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/AXI_GPIO.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_extra.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_extra.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_g.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_g.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_intr.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_intr.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_selftest.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_selftest.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_sinit.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_sinit.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/AXI_IIC.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/AXI_IIC.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_dyn_master.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_dyn_master.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_g.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_g.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_intr.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_intr.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_l.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_l.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_master.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_master.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_multi_master.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_multi_master.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_options.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_options.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_selftest.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_selftest.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_sinit.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_sinit.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_slave.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_slave.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_stats.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_stats.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/AXI_SPI.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/AXI_SPI.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_g.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_g.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_options.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_options.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_selftest.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_selftest.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_sinit.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_sinit.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_stats.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_stats.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/reg.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/reg.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/xil_zynq_gic.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/xil_zynq_gic.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver/gpio_driver.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver/gpio_driver.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7/xil_zynq_load_z7.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7/xil_zynq_load_z7.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/PS_IIC.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/PS_IIC.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_g.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_g.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_hw.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_hw.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_intr.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_intr.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_master.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_master.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_options.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_options.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_selftest.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_selftest.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_sinit.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_sinit.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_slave.o : $(PRJ_ROOT_DIR)/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_slave.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_downlink.o : $(PRJ_ROOT_DIR)/mac/hm_downlink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_time_control.o : $(PRJ_ROOT_DIR)/mac/hm_time_control.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_uplink.o : $(PRJ_ROOT_DIR)/mac/hm_uplink.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_main_task.o : $(PRJ_ROOT_DIR)/mac/mac_main_task.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_task_init.o : $(PRJ_ROOT_DIR)/mac/mac_task_init.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/wire_order_creat.o : $(PRJ_ROOT_DIR)/mac/wire_order_creat.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/CRC.o : $(PRJ_ROOT_DIR)/src/CRC.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/base_com.o : $(PRJ_ROOT_DIR)/src/base_com.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/hop_freq_sequence.o : $(PRJ_ROOT_DIR)/src/hop_freq_sequence.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/main.o : $(PRJ_ROOT_DIR)/src/main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON.o : $(PRJ_ROOT_DIR)/web_function/cJSON/cJSON.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON_Utils.o : $(PRJ_ROOT_DIR)/web_function/cJSON/cJSON_Utils.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/porting.o : $(PRJ_ROOT_DIR)/web_function/src/porting.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_board_port.o : $(PRJ_ROOT_DIR)/web_function/src/zynq_board_port.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_cjson_adapter.o : $(PRJ_ROOT_DIR)/web_function/src/zynq_cjson_adapter.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_main.o : $(PRJ_ROOT_DIR)/web_function/src/zynq_main.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_files.o : $(PRJ_ROOT_DIR)/web_function/src/zynq_web_files.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_server.o : $(PRJ_ROOT_DIR)/web_function/src/zynq_web_server.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/web_task_start.o : $(PRJ_ROOT_DIR)/web_function/web_task_start.c $(FORCE_FILE_BUILD)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dcc $(DEBUGFLAGS_C-Compiler) $(CC_ARCH_SPEC) -W:c:,-Xclib-optim-off -W:c++:,-Xclib-optim-off -Xansi -Xlocal-data-area-static-only  -W:c++:.CPP -Xfp-fast  -Xc-new -Xdialect-c99  -ei1518,4177,4223,4301,4550,5409,1606 -ei4193,4826,4381,4237,1573,4007,4082,4177,4223,4260,4550,5361,5828,2273,5387,5388 -ei1522,4092,4111,4152,4167,4171,4174,4186,4188,4191,4192,4223,4231,4236,4284,4375,4494,4513,5152,5457 -Xforce-declarations   -Xmake-dependency=0xd -mlongcall $(IDE_DEFINES) $(DEFINES) $(ADDED_CFLAGS) $(IDE_INCLUDES) $(ADDED_INCLUDES) -o "$@" -c "$<"


OBJECTS_appgpsrecv_partialImage = appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_getcmd.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_reportcmd.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/zzw_control.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmql_gpio.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmsh_gpio.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic/vx_fmsh_gic.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/axi_spi_handle/axi_spi_handle.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/bsp_instance_handles/bsp_instance_handles.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/gpio_handle/gpio_handle.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/interrupt.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/irq_handle.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/ps_iic_handle/ps_iic_handle.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/AXI_GPIO.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_extra.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_g.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_intr.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_selftest.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_sinit.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/AXI_IIC.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_dyn_master.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_g.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_intr.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_l.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_master.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_multi_master.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_options.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_selftest.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_sinit.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_slave.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_stats.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/AXI_SPI.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_g.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_options.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_selftest.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_sinit.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_stats.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/reg.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/xil_zynq_gic.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver/gpio_driver.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7/xil_zynq_load_z7.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/PS_IIC.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_g.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_hw.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_intr.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_master.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_options.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_selftest.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_sinit.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_slave.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_downlink.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_time_control.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_uplink.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_main_task.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_task_init.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/wire_order_creat.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/CRC.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/base_com.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/hop_freq_sequence.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/main.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON_Utils.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/porting.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_board_port.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_cjson_adapter.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_main.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_files.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_server.o \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/web_task_start.o

ifeq ($(TARGET_JOBS),1)
appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage.o : $(OBJECTS_appgpsrecv_partialImage)
	$(TRACE_FLAG)if [ ! -d "`dirname "$@"`" ]; then mkdir -p "`dirname "$@"`"; fi;echo "building $@"; $(TOOL_PATH)dld -tARMV7LV:vxworks69 -X -r5  -o "$@" $(OBJECTS_appgpsrecv_partialImage) $(ADDED_OBJECTS) $(IDE_LIBRARIES) $(LIBPATH) $(LIBS) $(ADDED_LIBPATH) $(ADDED_LIBS) && if [ "$(EXPAND_DBG)" = "1" ]; then plink "$@";fi

else
appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage.o : appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage.o_jobs

endif
appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage_compile_file : $(FILE) ;

_clean :: appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage_clean

appgpsrecv_partialImage/$(MODE_DIR)/appgpsrecv_partialImage_clean : 
	$(TRACE_FLAG)if [ -d "appgpsrecv_partialImage" ]; then cd "appgpsrecv_partialImage"; rm -rf $(MODE_DIR); fi

force : 

TARGET_JOBS_RULE?=echo "Update the makefile template via File > Import > Build Settings : Update makefile template";exit 1
%_jobs : 
	$(TRACE_FLAG)$(TARGET_JOBS_RULE)

DEP_FILES := appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_getcmd.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/ap_reportcmd.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/ap/zzw_control.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmql_gpio.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/fmsh_gpio/fmsh_gpio.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/fmsh_bsp_drivers/vx_fmsh_gic/vx_fmsh_gic.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/axi_spi_handle/axi_spi_handle.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/bsp_instance_handles/bsp_instance_handles.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/gpio_handle/gpio_handle.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/interrupt.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/irq_handle/irq_handle.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/total_bsp_handles/ps_iic_handle/ps_iic_handle.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/AXI_GPIO.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_extra.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_g.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_intr.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_selftest.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_gpio/xgpio_sinit.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/AXI_IIC.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_dyn_master.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_g.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_intr.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_l.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_master.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_multi_master.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_options.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_selftest.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_sinit.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_slave.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_iic/xiic_stats.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/AXI_SPI.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_g.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_options.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_selftest.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_sinit.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_axi_spi/xspi_stats.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/reg.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gic/xil_zynq_gic.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_gpio_driver/gpio_driver.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_load_z7/xil_zynq_load_z7.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/PS_IIC.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_g.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_hw.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_intr.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_master.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_options.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_selftest.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_sinit.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/drivers_and_handles/xil_zynq_bsp_drivers/xil_zynq_ps_iic/xiicps_slave.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_downlink.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_time_control.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/hm_uplink.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_main_task.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/mac_task_init.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/mac/wire_order_creat.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/CRC.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/base_com.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/hop_freq_sequence.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/src/main.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/cJSON/cJSON_Utils.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/porting.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_board_port.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_cjson_adapter.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_main.d \
	 appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_files.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/src/zynq_web_server.d appgpsrecv_partialImage/$(MODE_DIR)/Objects/appgpsrecv/web_function/web_task_start.d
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
