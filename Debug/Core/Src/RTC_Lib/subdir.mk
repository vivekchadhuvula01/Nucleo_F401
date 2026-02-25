################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/RTC_Lib/RTC_Lib.c 

OBJS += \
./Core/Src/RTC_Lib/RTC_Lib.o 

C_DEPS += \
./Core/Src/RTC_Lib/RTC_Lib.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/RTC_Lib/%.o Core/Src/RTC_Lib/%.su Core/Src/RTC_Lib/%.cyclo: ../Core/Src/RTC_Lib/%.c Core/Src/RTC_Lib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xE -DUSE_FULL_LL_DRIVER -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Core/Src/BASE64 -I../Core/Src/F401_I2C_Slave_Lib -I../Core/Src/UART_Slave_Lib -I../Core/Src/RTC_Lib -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-RTC_Lib

clean-Core-2f-Src-2f-RTC_Lib:
	-$(RM) ./Core/Src/RTC_Lib/RTC_Lib.cyclo ./Core/Src/RTC_Lib/RTC_Lib.d ./Core/Src/RTC_Lib/RTC_Lib.o ./Core/Src/RTC_Lib/RTC_Lib.su

.PHONY: clean-Core-2f-Src-2f-RTC_Lib

