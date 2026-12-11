################################################################################
# 自动生成的文件. 不要进行编辑!
################################################################################

ROOT := ..

REDE_HOME := D:/RedeProgram/ReDe6.1.1-ARM-w2202

-include ../../makefile.init

TOOLCHAIN_PREFIX := gnuarm

CPUARCH_PREFIX := arm

RM := rm -rf

CPPFLAGS := 

# 参与构建的所有源都在此定义
-include ../../makefile.conf
-include sources.mk
-include $(SUBDIRS:%=%/subdir.mk)
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C++_UPPER_DEPS)),)
-include $(C++_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(CPP_UPPER_DEPS)),)
-include $(CPP_UPPER_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(CC_UPPER_DEPS)),)
-include $(CC_UPPER_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(CXX_UPPER_DEPS)),)
-include $(CXX_UPPER_DEPS)
endif
endif

-include ../../makefile.defs

# 从这些工具调用到构建变量添加输入和输出

# 所有目标
ifndef CROSS_PREFIX
all:
	@echo_rede 此项目的构建配置为：gnuarm，没有找到相应的应用资源配置与之匹配，请先打开“应用资源配置”编辑页，选择所需的资源配置并保存。
else ifneq ($(TOOLCHAIN_PREFIX),$(CROSS_PREFIX))
all:
	@echo_rede 此项目的构建配置为：gnuarm，但当前相应的应用资源配置为非“$(TOOLCHAIN_PREFIX)”目标平台，请选择匹配的应用资源配置。
else
all: landPn.out
endif

# 工具调用
landPn.out: $(OBJS)
	@echo_rede '构建目标: $@'
	@echo_rede '调用: GCC LD'
	arm-elf-ld -r -o"landPn.out" $(CONFIG_LINK_DYNAMIC_FLAGS) $(OBJS) $(USER_OBJS) $(LIBS)
	@echo_rede ""
	@echo_rede 'Size of $@:'
	@arm-elf-size "$@"
	@echo_rede '完成构建目标: $@'
	@echo_rede ' '

# 其它目标
clean:
	-$(RM) $(C++_UPPER_DEPS)$(OBJS)$(C_DEPS)$(S_DEPS)$(CXX_DEPS)$(S_UPPER_DEPS)$(C++_DEPS)$(ASM_DEPS)$(CC_DEPS)$(ASM_UPPER_DEPS)$(CPP_UPPER_DEPS)$(CPP_DEPS)$(LD)$(CC_UPPER_DEPS)$(C_UPPER_DEPS)$(CXX_UPPER_DEPS) landPn.out
	-@echo_rede ' '

.PHONY: all clean dependents
.SECONDARY:

-include ../../makefile.targets
