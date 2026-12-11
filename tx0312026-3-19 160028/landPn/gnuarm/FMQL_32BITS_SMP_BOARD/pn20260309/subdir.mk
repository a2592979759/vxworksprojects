################################################################################
# 自动生成的文件. 不要进行编辑!
################################################################################

# 从这些工具调用到构建变量添加输入和输出
C_SRCS += \
../../pn20260309/LandPnCal.c \
../../pn20260309/landMac.c 

OBJS += \
./pn20260309/LandPnCal.o \
./pn20260309/landMac.o 

C_DEPS += \
./pn20260309/LandPnCal.d \
./pn20260309/landMac.d 


# 每个子目录必须提供它所参与的构建源的规则
pn20260309/%.o: ../../pn20260309/%.c
	@echo_rede '构建文件: $<'
	@echo_rede '调用: GCC C Compiler'
	arm-elf-gcc -O0 -gdwarf-2 -Wall -c -fmessage-length=0 -mlong-calls $(CONFIG_COMPLILE_FLAGS) $(CPPFLAGS) -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d)" -MT"$@" -o"$@" "$<"
	@echo_rede '完成构建: $<'
	@echo_rede ' '


