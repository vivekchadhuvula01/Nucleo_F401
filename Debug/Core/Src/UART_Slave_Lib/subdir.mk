################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/UART_Slave_Lib/UART_Slave_Functions.c \
../Core/Src/UART_Slave_Lib/UART_Slave_Variables.c \
../Core/Src/UART_Slave_Lib/delay.c 

OBJS += \
./Core/Src/UART_Slave_Lib/UART_Slave_Functions.o \
./Core/Src/UART_Slave_Lib/UART_Slave_Variables.o \
./Core/Src/UART_Slave_Lib/delay.o 

C_DEPS += \
./Core/Src/UART_Slave_Lib/UART_Slave_Functions.d \
./Core/Src/UART_Slave_Lib/UART_Slave_Variables.d \
./Core/Src/UART_Slave_Lib/delay.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/UART_Slave_Lib/%.o Core/Src/UART_Slave_Lib/%.su Core/Src/UART_Slave_Lib/%.cyclo: ../Core/Src/UART_Slave_Lib/%.c Core/Src/UART_Slave_Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xE -DUSE_FULL_LL_DRIVER -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/Src/BASE64 -I../Core/Src/F401_I2C_Slave_Lib -I../Core/Src/UART_Slave_Lib -I../Core/Src/RTC_Lib -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-UART_Slave_Lib

clean-Core-2f-Src-2f-UART_Slave_Lib:
	-$(RM) ./Core/Src/UART_Slave_Lib/UART_Slave_Functions.cyclo ./Core/Src/UART_Slave_Lib/UART_Slave_Functions.d ./Core/Src/UART_Slave_Lib/UART_Slave_Functions.o ./Core/Src/UART_Slave_Lib/UART_Slave_Functions.su ./Core/Src/UART_Slave_Lib/UART_Slave_Variables.cyclo ./Core/Src/UART_Slave_Lib/UART_Slave_Variables.d ./Core/Src/UART_Slave_Lib/UART_Slave_Variables.o ./Core/Src/UART_Slave_Lib/UART_Slave_Variables.su ./Core/Src/UART_Slave_Lib/delay.cyclo ./Core/Src/UART_Slave_Lib/delay.d ./Core/Src/UART_Slave_Lib/delay.o ./Core/Src/UART_Slave_Lib/delay.su

.PHONY: clean-Core-2f-Src-2f-UART_Slave_Lib

