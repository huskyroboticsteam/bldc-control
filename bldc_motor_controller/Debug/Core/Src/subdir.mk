################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/6xDriver.c \
../Core/Src/CANDriver.c \
../Core/Src/PID.c \
../Core/Src/SPI_Driver.c \
../Core/Src/hallSensor.c \
../Core/Src/ma600.c \
../Core/Src/main.c \
../Core/Src/motorLoop.c \
../Core/Src/stm32g4xx_hal_msp.c \
../Core/Src/stm32g4xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32g4xx.c 

OBJS += \
./Core/Src/6xDriver.o \
./Core/Src/CANDriver.o \
./Core/Src/PID.o \
./Core/Src/SPI_Driver.o \
./Core/Src/hallSensor.o \
./Core/Src/ma600.o \
./Core/Src/main.o \
./Core/Src/motorLoop.o \
./Core/Src/stm32g4xx_hal_msp.o \
./Core/Src/stm32g4xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32g4xx.o 

C_DEPS += \
./Core/Src/6xDriver.d \
./Core/Src/CANDriver.d \
./Core/Src/PID.d \
./Core/Src/SPI_Driver.d \
./Core/Src/hallSensor.d \
./Core/Src/ma600.d \
./Core/Src/main.d \
./Core/Src/motorLoop.d \
./Core/Src/stm32g4xx_hal_msp.d \
./Core/Src/stm32g4xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32g4xx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG '-DCHIP_TYPE = CHIP_TYPE_STM32_G4XX' -DUSE_HAL_DRIVER -DSTM32G474xx -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I../kittyFolder -I../Libraries/CAN26 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/6xDriver.cyclo ./Core/Src/6xDriver.d ./Core/Src/6xDriver.o ./Core/Src/6xDriver.su ./Core/Src/CANDriver.cyclo ./Core/Src/CANDriver.d ./Core/Src/CANDriver.o ./Core/Src/CANDriver.su ./Core/Src/PID.cyclo ./Core/Src/PID.d ./Core/Src/PID.o ./Core/Src/PID.su ./Core/Src/SPI_Driver.cyclo ./Core/Src/SPI_Driver.d ./Core/Src/SPI_Driver.o ./Core/Src/SPI_Driver.su ./Core/Src/hallSensor.cyclo ./Core/Src/hallSensor.d ./Core/Src/hallSensor.o ./Core/Src/hallSensor.su ./Core/Src/ma600.cyclo ./Core/Src/ma600.d ./Core/Src/ma600.o ./Core/Src/ma600.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/motorLoop.cyclo ./Core/Src/motorLoop.d ./Core/Src/motorLoop.o ./Core/Src/motorLoop.su ./Core/Src/stm32g4xx_hal_msp.cyclo ./Core/Src/stm32g4xx_hal_msp.d ./Core/Src/stm32g4xx_hal_msp.o ./Core/Src/stm32g4xx_hal_msp.su ./Core/Src/stm32g4xx_it.cyclo ./Core/Src/stm32g4xx_it.d ./Core/Src/stm32g4xx_it.o ./Core/Src/stm32g4xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32g4xx.cyclo ./Core/Src/system_stm32g4xx.d ./Core/Src/system_stm32g4xx.o ./Core/Src/system_stm32g4xx.su

.PHONY: clean-Core-2f-Src

