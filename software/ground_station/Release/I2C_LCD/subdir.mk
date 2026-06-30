################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../I2C_LCD/I2C_LCD.c \
../I2C_LCD/I2C_LCD_cfg.c \
../I2C_LCD/Util.c 

OBJS += \
./I2C_LCD/I2C_LCD.o \
./I2C_LCD/I2C_LCD_cfg.o \
./I2C_LCD/Util.o 

C_DEPS += \
./I2C_LCD/I2C_LCD.d \
./I2C_LCD/I2C_LCD_cfg.d \
./I2C_LCD/Util.d 


# Each subdirectory must supply rules for building sources it contributes
I2C_LCD/%.o I2C_LCD/%.su I2C_LCD/%.cyclo: ../I2C_LCD/%.c I2C_LCD/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-I2C_LCD

clean-I2C_LCD:
	-$(RM) ./I2C_LCD/I2C_LCD.cyclo ./I2C_LCD/I2C_LCD.d ./I2C_LCD/I2C_LCD.o ./I2C_LCD/I2C_LCD.su ./I2C_LCD/I2C_LCD_cfg.cyclo ./I2C_LCD/I2C_LCD_cfg.d ./I2C_LCD/I2C_LCD_cfg.o ./I2C_LCD/I2C_LCD_cfg.su ./I2C_LCD/Util.cyclo ./I2C_LCD/Util.d ./I2C_LCD/Util.o ./I2C_LCD/Util.su

.PHONY: clean-I2C_LCD

