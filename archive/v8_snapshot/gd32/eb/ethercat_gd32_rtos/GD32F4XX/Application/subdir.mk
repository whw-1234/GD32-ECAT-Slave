################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/GD32_ECAT_Slave/gd32/rtos/app_buzzer.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_ecat.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_key.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_main.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_rtos.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_rtos_main.c \
D:/GD32_ECAT_Slave/gd32/rtos/app_wdg.c \
D:/GD32_ECAT_Slave/gd32/rtos/gd32f4xx_it.c \
D:/GD32_ECAT_Slave/gd32/rtos/main.c \
D:/GD32_ECAT_Slave/gd32/rtos/sys_glue.c 

C_DEPS += \
./Application/app_buzzer.d \
./Application/app_ecat.d \
./Application/app_key.d \
./Application/app_main.d \
./Application/app_rtos.d \
./Application/app_rtos_main.d \
./Application/app_wdg.d \
./Application/gd32f4xx_it.d \
./Application/main.d \
./Application/sys_glue.d 

OBJS += \
./Application/app_buzzer.o \
./Application/app_ecat.o \
./Application/app_key.o \
./Application/app_main.o \
./Application/app_rtos.o \
./Application/app_rtos_main.o \
./Application/app_wdg.o \
./Application/gd32f4xx_it.o \
./Application/main.o \
./Application/sys_glue.o 


# Each subdirectory must supply rules for building sources it contributes
Application/app_buzzer.o: D:/GD32_ECAT_Slave/gd32/rtos/app_buzzer.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_ecat.o: D:/GD32_ECAT_Slave/gd32/rtos/app_ecat.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_key.o: D:/GD32_ECAT_Slave/gd32/rtos/app_key.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_main.o: D:/GD32_ECAT_Slave/gd32/rtos/app_main.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_rtos.o: D:/GD32_ECAT_Slave/gd32/rtos/app_rtos.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_rtos_main.o: D:/GD32_ECAT_Slave/gd32/rtos/app_rtos_main.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/app_wdg.o: D:/GD32_ECAT_Slave/gd32/rtos/app_wdg.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/gd32f4xx_it.o: D:/GD32_ECAT_Slave/gd32/rtos/gd32f4xx_it.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/main.o: D:/GD32_ECAT_Slave/gd32/rtos/main.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Application/sys_glue.o: D:/GD32_ECAT_Slave/gd32/rtos/sys_glue.c Application/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Application

clean-Application:

.PHONY: clean-Application

