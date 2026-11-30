################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Libraries/math/double_parser.c \
../src/Libraries/math/float_parser.c \
../src/Libraries/math/integer_parser.c 

OBJS += \
./src/Libraries/math/double_parser.o \
./src/Libraries/math/float_parser.o \
./src/Libraries/math/integer_parser.o 

C_DEPS += \
./src/Libraries/math/double_parser.d \
./src/Libraries/math/float_parser.d \
./src/Libraries/math/integer_parser.d 


# Each subdirectory must supply rules for building sources it contributes
src/Libraries/math/%.o: ../src/Libraries/math/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/Libraries/math/double_parser.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


