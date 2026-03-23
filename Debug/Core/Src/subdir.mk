################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/Src/ADS131M08.cpp \
../Core/Src/DAC8568.cpp \
../Core/Src/MCP73871.cpp \
../Core/Src/SD.cpp \
../Core/Src/adc.cpp \
../Core/Src/dac.cpp \
../Core/Src/ext_sync.cpp \
../Core/Src/flash_data.cpp \
../Core/Src/humatric_protocol.cpp \
../Core/Src/leds.cpp \
../Core/Src/main.cpp \
../Core/Src/plat.cpp \
../Core/Src/printout.cpp \
../Core/Src/server.cpp \
../Core/Src/temperature_sensor.cpp \
../Core/Src/timer.cpp 

C_SRCS += \
../Core/Src/stm32f4xx_hal_msp.c \
../Core/Src/stm32f4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f4xx.c 

C_DEPS += \
./Core/Src/stm32f4xx_hal_msp.d \
./Core/Src/stm32f4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f4xx.d 

OBJS += \
./Core/Src/ADS131M08.o \
./Core/Src/DAC8568.o \
./Core/Src/MCP73871.o \
./Core/Src/SD.o \
./Core/Src/adc.o \
./Core/Src/dac.o \
./Core/Src/ext_sync.o \
./Core/Src/flash_data.o \
./Core/Src/humatric_protocol.o \
./Core/Src/leds.o \
./Core/Src/main.o \
./Core/Src/plat.o \
./Core/Src/printout.o \
./Core/Src/server.o \
./Core/Src/stm32f4xx_hal_msp.o \
./Core/Src/stm32f4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f4xx.o \
./Core/Src/temperature_sensor.o \
./Core/Src/timer.o 

CPP_DEPS += \
./Core/Src/ADS131M08.d \
./Core/Src/DAC8568.d \
./Core/Src/MCP73871.d \
./Core/Src/SD.d \
./Core/Src/adc.d \
./Core/Src/dac.d \
./Core/Src/ext_sync.d \
./Core/Src/flash_data.d \
./Core/Src/humatric_protocol.d \
./Core/Src/leds.d \
./Core/Src/main.d \
./Core/Src/plat.d \
./Core/Src/printout.d \
./Core/Src/server.d \
./Core/Src/temperature_sensor.d \
./Core/Src/timer.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.cpp Core/Src/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m4 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/ADS131M08.cyclo ./Core/Src/ADS131M08.d ./Core/Src/ADS131M08.o ./Core/Src/ADS131M08.su ./Core/Src/DAC8568.cyclo ./Core/Src/DAC8568.d ./Core/Src/DAC8568.o ./Core/Src/DAC8568.su ./Core/Src/MCP73871.cyclo ./Core/Src/MCP73871.d ./Core/Src/MCP73871.o ./Core/Src/MCP73871.su ./Core/Src/SD.cyclo ./Core/Src/SD.d ./Core/Src/SD.o ./Core/Src/SD.su ./Core/Src/adc.cyclo ./Core/Src/adc.d ./Core/Src/adc.o ./Core/Src/adc.su ./Core/Src/dac.cyclo ./Core/Src/dac.d ./Core/Src/dac.o ./Core/Src/dac.su ./Core/Src/ext_sync.cyclo ./Core/Src/ext_sync.d ./Core/Src/ext_sync.o ./Core/Src/ext_sync.su ./Core/Src/flash_data.cyclo ./Core/Src/flash_data.d ./Core/Src/flash_data.o ./Core/Src/flash_data.su ./Core/Src/humatric_protocol.cyclo ./Core/Src/humatric_protocol.d ./Core/Src/humatric_protocol.o ./Core/Src/humatric_protocol.su ./Core/Src/leds.cyclo ./Core/Src/leds.d ./Core/Src/leds.o ./Core/Src/leds.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/plat.cyclo ./Core/Src/plat.d ./Core/Src/plat.o ./Core/Src/plat.su ./Core/Src/printout.cyclo ./Core/Src/printout.d ./Core/Src/printout.o ./Core/Src/printout.su ./Core/Src/server.cyclo ./Core/Src/server.d ./Core/Src/server.o ./Core/Src/server.su ./Core/Src/stm32f4xx_hal_msp.cyclo ./Core/Src/stm32f4xx_hal_msp.d ./Core/Src/stm32f4xx_hal_msp.o ./Core/Src/stm32f4xx_hal_msp.su ./Core/Src/stm32f4xx_it.cyclo ./Core/Src/stm32f4xx_it.d ./Core/Src/stm32f4xx_it.o ./Core/Src/stm32f4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f4xx.cyclo ./Core/Src/system_stm32f4xx.d ./Core/Src/system_stm32f4xx.o ./Core/Src/system_stm32f4xx.su ./Core/Src/temperature_sensor.cyclo ./Core/Src/temperature_sensor.d ./Core/Src/temperature_sensor.o ./Core/Src/temperature_sensor.su ./Core/Src/timer.cyclo ./Core/Src/timer.d ./Core/Src/timer.o ./Core/Src/timer.su

.PHONY: clean-Core-2f-Src

