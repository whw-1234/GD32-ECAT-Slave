################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c 

C_DEPS += \
./CMSIS/system_gd32f4xx.d 

OBJS += \
./CMSIS/system_gd32f4xx.o 


# Each subdirectory must supply rules for building sources it contributes
CMSIS/system_gd32f4xx.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c CMSIS/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU C Compiler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -std=gnu11 -DUSE_STDPERIPH_DRIVER -DGD32F407 -ID:/GD32_ECAT_Slave/gd32/rtos -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/include -ID:/GD32_ECAT_Slave/gd32/FreeRTOS/portable/GCC/ARM_CM4F -ID:/GD32_ECAT_Slave/gd32/bsp -ID:/GD32_ECAT_Slave/gd32/bsp/esc -ID:/GD32_ECAT_Slave/gd32/common -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/GD32F4xx_standard_peripheral/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Include -ID:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-CMSIS

clean-CMSIS:
	-$(RM) ./CMSIS/system_gd32f4xx.d ./CMSIS/system_gd32f4xx.o

.PHONY: clean-CMSIS

