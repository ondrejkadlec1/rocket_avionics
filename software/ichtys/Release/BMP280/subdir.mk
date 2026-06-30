################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BMP280/bmp280.c 

OBJS += \
./BMP280/bmp280.o 

C_DEPS += \
./BMP280/bmp280.d 


# Each subdirectory must supply rules for building sources it contributes
BMP280/%.o BMP280/%.su BMP280/%.cyclo: ../BMP280/%.c BMP280/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-BMP280

clean-BMP280:
	-$(RM) ./BMP280/bmp280.cyclo ./BMP280/bmp280.d ./BMP280/bmp280.o ./BMP280/bmp280.su

.PHONY: clean-BMP280

