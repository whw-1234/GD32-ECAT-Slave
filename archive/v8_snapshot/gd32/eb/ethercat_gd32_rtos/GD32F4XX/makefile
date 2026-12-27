################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Startup/subdir.mk
-include Peripherals/subdir.mk
-include FreeRTOS/subdir.mk
-include Common/subdir.mk
-include CMSIS/subdir.mk
-include Bsp/subdir.mk
-include Application/subdir.mk
ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := ethercat_gd32_rtos
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH_HEX += \
ethercat_gd32_rtos.hex \

SECONDARY_FLASH_BIN += \
ethercat_gd32_rtos.bin \

SECONDARY_LIST += \
ethercat_gd32_rtos.lst \

SECONDARY_SIZE += \
ethercat_gd32_rtos.siz \


# All Target
all: main-build

# Main-build Target
main-build: ethercat_gd32_rtos.elf secondary-outputs

# Tool invocations
ethercat_gd32_rtos.elf: $(OBJS) $(USER_OBJS) makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: GD ARM MCU Linker'
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections  -g  -Xlinker --gc-sections -Wl,-Map,"ethercat_gd32_rtos.map" --specs=nano.specs --specs=nosys.specs -o "ethercat_gd32_rtos.elf" @"objects.list" $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

ethercat_gd32_rtos.hex: ethercat_gd32_rtos.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Flash Image(Hex)'
	arm-none-eabi-objcopy -O ihex  "ethercat_gd32_rtos.elf"  "ethercat_gd32_rtos.hex"
	@echo 'Finished building: $@'
	@echo ' '

ethercat_gd32_rtos.bin: ethercat_gd32_rtos.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Flash Image(Bin)'
	arm-none-eabi-objcopy -O binary  "ethercat_gd32_rtos.elf"  "ethercat_gd32_rtos.bin"
	@echo 'Finished building: $@'
	@echo ' '

ethercat_gd32_rtos.lst: ethercat_gd32_rtos.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Listing'
	arm-none-eabi-objdump --source --all-headers --demangle --line-numbers --wide "ethercat_gd32_rtos.elf" > "ethercat_gd32_rtos.lst"
	@echo 'Finished building: $@'
	@echo ' '

ethercat_gd32_rtos.siz: ethercat_gd32_rtos.elf makefile $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: GD ARM MCU Print Size'
	arm-none-eabi-size --format=berkeley "ethercat_gd32_rtos.elf"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) ethercat_gd32_rtos.bin ethercat_gd32_rtos.elf ethercat_gd32_rtos.hex ethercat_gd32_rtos.lst ethercat_gd32_rtos.siz
	-@echo ' '

secondary-outputs: $(SECONDARY_FLASH_HEX) $(SECONDARY_FLASH_BIN) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents main-build

-include ../makefile.targets
