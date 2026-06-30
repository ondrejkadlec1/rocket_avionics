################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../NRF24L01/nrf24l01p.c 

OBJS += \
./NRF24L01/nrf24l01p.o 

C_DEPS += \
./NRF24L01/nrf24l01p.d 


# Each subdirectory must supply rules for building sources it contributes
NRF24L01/%.o NRF24L01/%.su NRF24L01/%.cyclo: ../NRF24L01/%.c NRF24L01/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-NRF24L01

clean-NRF24L01:
	-$(RM) ./NRF24L01/nrf24l01p.cyclo ./NRF24L01/nrf24l01p.d ./NRF24L01/nrf24l01p.o ./NRF24L01/nrf24l01p.su

.PHONY: clean-NRF24L01

