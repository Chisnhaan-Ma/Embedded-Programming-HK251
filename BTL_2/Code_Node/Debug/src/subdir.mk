################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Gpio.c \
../src/RTC.c \
../src/Timer.c \
../src/Uart.c \
../src/hal_entry.c \
../src/hal_warmstart.c \
../src/sensor.c 

C_DEPS += \
./src/Gpio.d \
./src/RTC.d \
./src/Timer.d \
./src/Uart.d \
./src/hal_entry.d \
./src/hal_warmstart.d \
./src/sensor.d 

OBJS += \
./src/Gpio.o \
./src/RTC.o \
./src/Timer.o \
./src/Uart.o \
./src/hal_entry.o \
./src/hal_warmstart.o \
./src/sensor.o 

SREC += \
Project.srec 

MAP += \
Project.map 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"D:/e2_studio_source/Project/ra_gen" -I"." -I"D:/e2_studio_source/Project/ra_cfg/fsp_cfg/bsp" -I"D:/e2_studio_source/Project/ra_cfg/fsp_cfg" -I"D:/e2_studio_source/Project/src" -I"D:/e2_studio_source/Project/ra/fsp/inc" -I"D:/e2_studio_source/Project/ra/fsp/inc/api" -I"D:/e2_studio_source/Project/ra/fsp/inc/instances" -I"D:/e2_studio_source/Project/ra/arm/CMSIS_6/CMSIS/Core/Include" -std=c99 -Wno-stringop-overflow -Wno-format-truncation --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"

