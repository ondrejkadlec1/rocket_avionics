################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../MPU6050/MPU6050.c 

OBJS += \
./MPU6050/MPU6050.o 

C_DEPS += \
./MPU6050/MPU6050.d 


# Each subdirectory must supply rules for building sources it contributes
MPU6050/%.o MPU6050/%.su MPU6050/%.cyclo: ../MPU6050/%.c MPU6050/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-MPU6050

clean-MPU6050:
	-$(RM) ./MPU6050/MPU6050.cyclo ./MPU6050/MPU6050.d ./MPU6050/MPU6050.o ./MPU6050/MPU6050.su

.PHONY: clean-MPU6050

