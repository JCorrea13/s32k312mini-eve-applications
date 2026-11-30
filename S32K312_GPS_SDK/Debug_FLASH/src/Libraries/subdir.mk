################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Libraries/buffer.c 

OBJS += \
./src/Libraries/buffer.o 

C_DEPS += \
./src/Libraries/buffer.d 


# Each subdirectory must supply rules for building sources it contributes
src/Libraries/%.o: ../src/Libraries/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/Libraries/buffer.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


