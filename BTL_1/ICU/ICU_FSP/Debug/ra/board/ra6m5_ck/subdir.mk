################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/board/ra6m5_ck/board_init.c \
../ra/board/ra6m5_ck/board_leds.c 

C_DEPS += \
./ra/board/ra6m5_ck/board_init.d \
./ra/board/ra6m5_ck/board_leds.d 

CREF += \
DEMO7.cref 

OBJS += \
./ra/board/ra6m5_ck/board_init.o \
./ra/board/ra6m5_ck/board_leds.o 

MAP += \
DEMO7.map 


# Each subdirectory must supply rules for building sources it contributes
ra/board/ra6m5_ck/%.o: ../ra/board/ra6m5_ck/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mlittle-endian -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -fshort-enums -fno-unroll-loops -I"E:\\e2_studio\\DEMO7\\src" -I"." -I"E:\\e2_studio\\DEMO7\\ra\\fsp\\inc" -I"E:\\e2_studio\\DEMO7\\ra\\fsp\\inc\\api" -I"E:\\e2_studio\\DEMO7\\ra\\fsp\\inc\\instances" -I"E:\\e2_studio\\DEMO7\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"E:\\e2_studio\\DEMO7\\ra_gen" -I"E:\\e2_studio\\DEMO7\\ra_cfg\\fsp_cfg\\bsp" -I"E:\\e2_studio\\DEMO7\\ra_cfg\\fsp_cfg" -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

