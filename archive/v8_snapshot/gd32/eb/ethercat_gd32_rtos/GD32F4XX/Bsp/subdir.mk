################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_blackbox.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_clock.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_flash.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_gpio.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_oled.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_port.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_uart.c \
D:/GD32_ECAT_Slave/gd32/bsp/bsp_wdg.c \
D:/GD32_ECAT_Slave/gd32/bsp/esc/esc_hw.c 

C_DEPS += \
./Bsp/bsp_blackbox.d \
./Bsp/bsp_clock.d \
./Bsp/bsp_flash.d \
./Bsp/bsp_gpio.d \
./Bsp/bsp_oled.d \
./Bsp/bsp_port.d \
./Bsp/bsp_uart.d \
./Bsp/bsp_wdg.d \
./Bsp/esc_hw.d 

OBJS += \
./Bsp/bsp_blackbox.o \
./Bsp/bsp_clock.o \
./Bsp/bsp_flash.o \
./Bsp/bsp_gpio.o \
./Bsp/bsp_oled.o \
./Bsp/bsp_port.o \
./Bsp/bsp_uart.o \
./Bsp/bsp_wdg.o \
./Bsp/esc_hw.o 


# Each subdirectory must supply rules for building sources it contributes
Bsp/bsp_blackbox.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_blackbox.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_clock.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_clock.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_flash.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_flash.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_gpio.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_gpio.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_oled.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_oled.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_port.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_port.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_uart.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_uart.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/bsp_wdg.o: D:/GD32_ECAT_Slave/gd32/bsp/bsp_wdg.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Bsp/esc_hw.o: D:/GD32_ECAT_Slave/gd32/bsp/esc/esc_hw.c Bsp/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Bsp

clean-Bsp:
	-$(RM) ./Bsp/bsp_blackbox.d ./Bsp/bsp_blackbox.o ./Bsp/bsp_clock.d ./Bsp/bsp_clock.o ./Bsp/bsp_flash.d ./Bsp/bsp_flash.o ./Bsp/bsp_gpio.d ./Bsp/bsp_gpio.o ./Bsp/bsp_oled.d ./Bsp/bsp_oled.o ./Bsp/bsp_port.d ./Bsp/bsp_port.o ./Bsp/bsp_uart.d ./Bsp/bsp_uart.o ./Bsp/bsp_wdg.d ./Bsp/bsp_wdg.o ./Bsp/esc_hw.d ./Bsp/esc_hw.o

.PHONY: clean-Bsp

