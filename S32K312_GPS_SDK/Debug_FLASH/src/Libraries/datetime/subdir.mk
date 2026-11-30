################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Libraries/datetime/date_parser.c \
../src/Libraries/datetime/time_parser.c 

OBJS += \
./src/Libraries/datetime/date_parser.o \
./src/Libraries/datetime/time_parser.o 

C_DEPS += \
./src/Libraries/datetime/date_parser.d \
./src/Libraries/datetime/time_parser.d 


# Each subdirectory must supply rules for building sources it contributes
src/Libraries/datetime/%.o: ../src/Libraries/datetime/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/Libraries/datetime/date_parser.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


