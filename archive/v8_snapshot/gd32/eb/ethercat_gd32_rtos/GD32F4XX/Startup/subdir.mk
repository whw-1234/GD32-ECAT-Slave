################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Source/GCC/startup_gd32f407_427.S 

OBJS += \
./Startup/startup_gd32f407_427.o 

S_UPPER_DEPS += \
./Startup/startup_gd32f407_427.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/startup_gd32f407_427.o: D:/GD32_DevTools/03_GD32F4xx_FW_Lib/GD32F4xx_Firmware_Library_V3.3.3/Firmware/CMSIS/GD/GD32F4xx/Source/GCC/startup_gd32f407_427.S Startup/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GD ARM MCU Assembler'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -Wa,-adhlns="$@.lst"   -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_gd32f407_427.d ./Startup/startup_gd32f407_427.o

.PHONY: clean-Startup

