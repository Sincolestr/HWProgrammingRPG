################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../startup/startup_stm32l476xx.s 

C_SRCS += \
../startup/sysmem.c 

OBJS += \
./startup/startup_stm32l476xx.o \
./startup/sysmem.o 

C_DEPS += \
./startup/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
startup/%.o: ../startup/%.s
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Assembler'
	@echo $(PWD)
	arm-none-eabi-as -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -g -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

startup/%.o: ../startup/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: MCU GCC Compiler'
	@echo $(PWD)
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -std=c99 -fgnu89-inline -Wno-psabi -std=gnu99 -DUSE_HAL_DRIVER -DSTM32L476xx -I"C:/Users/jacks/workspace/RPGFinal/Core/Inc" -I"C:/Users/jacks/workspace/RPGFinal/Drivers/STM32L4xx_HAL_Driver/Inc" -I"C:/Users/jacks/workspace/RPGFinal/Drivers/CMSIS/Device/ST/STM32L4xx/Include" -I"C:/Users/jacks/workspace/RPGFinal/Drivers/CMSIS/Include"  -includestm32l476xx.h -Og -fasm -g3 -Wall -fmessage-length=0 -ffunction-sections -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


