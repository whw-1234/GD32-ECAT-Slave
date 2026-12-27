################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/MemMang/heap_4.c \
D:/GD32_ECAT_Slave/gd32/FreeRTOS/list.c \
D:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F/port.c \
D:/GD32_ECAT_Slave/gd32/FreeRTOS/queue.c \
D:/GD32_ECAT_Slave/gd32/FreeRTOS/tasks.c 

C_DEPS += \
./FreeRTOS/heap_4.d \
./FreeRTOS/list.d \
./FreeRTOS/port.d \
./FreeRTOS/queue.d \
./FreeRTOS/tasks.d 

OBJS += \
./FreeRTOS/heap_4.o \
./FreeRTOS/list.o \
./FreeRTOS/port.o \
./FreeRTOS/queue.o \
./FreeRTOS/tasks.o 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/heap_4.o: D:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/MemMang/heap_4.c FreeRTOS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

FreeRTOS/list.o: D:/GD32_ECAT_Slave/gd32/FreeRTOS/list.c FreeRTOS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

FreeRTOS/port.o: D:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F/port.c FreeRTOS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

FreeRTOS/queue.o: D:/GD32_ECAT_Slave/gd32/FreeRTOS/queue.c FreeRTOS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

FreeRTOS/tasks.o: D:/GD32_ECAT_Slave/gd32/FreeRTOS/tasks.c FreeRTOS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-FreeRTOS

clean-FreeRTOS:
	-$(RM) ./FreeRTOS/heap_4.d ./FreeRTOS/heap_4.o ./FreeRTOS/list.d ./FreeRTOS/list.o ./FreeRTOS/port.d ./FreeRTOS/port.o ./FreeRTOS/queue.d ./FreeRTOS/queue.o ./FreeRTOS/tasks.d ./FreeRTOS/tasks.o

.PHONY: clean-FreeRTOS

