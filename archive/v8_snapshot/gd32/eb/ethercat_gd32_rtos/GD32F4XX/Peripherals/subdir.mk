################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_exti.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_fmc.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_fwdgt.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_gpio.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_i2c.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_misc.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_rcu.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_spi.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_syscfg.c \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_usart.c 

C_DEPS += \
./Peripherals/gd32f4xx_exti.d \
./Peripherals/gd32f4xx_fmc.d \
./Peripherals/gd32f4xx_fwdgt.d \
./Peripherals/gd32f4xx_gpio.d \
./Peripherals/gd32f4xx_i2c.d \
./Peripherals/gd32f4xx_misc.d \
./Peripherals/gd32f4xx_rcu.d \
./Peripherals/gd32f4xx_spi.d \
./Peripherals/gd32f4xx_syscfg.d \
./Peripherals/gd32f4xx_usart.d 

OBJS += \
./Peripherals/gd32f4xx_exti.o \
./Peripherals/gd32f4xx_fmc.o \
./Peripherals/gd32f4xx_fwdgt.o \
./Peripherals/gd32f4xx_gpio.o \
./Peripherals/gd32f4xx_i2c.o \
./Peripherals/gd32f4xx_misc.o \
./Peripherals/gd32f4xx_rcu.o \
./Peripherals/gd32f4xx_spi.o \
./Peripherals/gd32f4xx_syscfg.o \
./Peripherals/gd32f4xx_usart.o 


# Each subdirectory must supply rules for building sources it contributes
Peripherals/gd32f4xx_exti.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_exti.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_fmc.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_fmc.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_fwdgt.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_fwdgt.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_gpio.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_gpio.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_i2c.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_i2c.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_misc.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_misc.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_rcu.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_rcu.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_spi.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_spi.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_syscfg.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_syscfg.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

Peripherals/gd32f4xx_usart.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Source/gd32f4xx_usart.c Peripherals/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Peripherals

clean-Peripherals:
	-$(RM) ./Peripherals/gd32f4xx_exti.d ./Peripherals/gd32f4xx_exti.o ./Peripherals/gd32f4xx_fmc.d ./Peripherals/gd32f4xx_fmc.o ./Peripherals/gd32f4xx_fwdgt.d ./Peripherals/gd32f4xx_fwdgt.o ./Peripherals/gd32f4xx_gpio.d ./Peripherals/gd32f4xx_gpio.o ./Peripherals/gd32f4xx_i2c.d ./Peripherals/gd32f4xx_i2c.o ./Peripherals/gd32f4xx_misc.d ./Peripherals/gd32f4xx_misc.o ./Peripherals/gd32f4xx_rcu.d ./Peripherals/gd32f4xx_rcu.o ./Peripherals/gd32f4xx_spi.d ./Peripherals/gd32f4xx_spi.o ./Peripherals/gd32f4xx_syscfg.d ./Peripherals/gd32f4xx_syscfg.o ./Peripherals/gd32f4xx_usart.d ./Peripherals/gd32f4xx_usart.o

.PHONY: clean-Peripherals

