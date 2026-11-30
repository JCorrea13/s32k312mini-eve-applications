################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/Libraries/gps/NMEA_types_parser.c \
../src/Libraries/gps/gps_parser.c 

OBJS += \
./src/Libraries/gps/NMEA_types_parser.o \
./src/Libraries/gps/gps_parser.o 

C_DEPS += \
./src/Libraries/gps/NMEA_types_parser.d \
./src/Libraries/gps/gps_parser.d 


# Each subdirectory must supply rules for building sources it contributes
src/Libraries/gps/%.o: ../src/Libraries/gps/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@src/Libraries/gps/NMEA_types_parser.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


