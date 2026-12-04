################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/subdir.mk
-include generate/src/subdir.mk
-include board/subdir.mk
-include RTD/src/subdir.mk
-include Project_Settings/Startup_Code/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_SIZE += \
FRDM_A_S32K312_CAN_Communication.siz \


# All Target
all: FRDM_A_S32K312_CAN_Communication.elf secondary-outputs

# Tool invocations
FRDM_A_S32K312_CAN_Communication.elf: $(OBJS) C:/Users/josem/repos/s32k312mini-eve-applications/S32K312_CAN/an-canfd-to-canfd-secnode-s32k312/Project_Settings/Linker_Files/linker_flash_s32k312.ld $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: Standard S32DS C Linker'
	arm-none-eabi-gcc -o "FRDM_A_S32K312_CAN_Communication.elf" "@FRDM_A_S32K312_CAN_Communication.args"  $(USER_OBJS)
	@echo 'Finished building target: $@'
	@echo ' '

FRDM_A_S32K312_CAN_Communication.siz: FRDM_A_S32K312_CAN_Communication.elf
	@echo 'Invoking: Standard S32DS Print Size'
	arm-none-eabi-size --format=berkeley FRDM_A_S32K312_CAN_Communication.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) ./*
	-@echo ' '

secondary-outputs: $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
