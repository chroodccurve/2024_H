################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
User/OLED/%.o: ../User/OLED/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ti/ccs2050/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Encoder" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/sys" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Sensor" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/WIT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Control" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Debug" -I"D:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"D:/ti/mspm0_sdk_2_10_00_04/source" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/BT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/OLED" -DMOTION_DRIVER_TARGET_MSPM0 -D__MSPM0G3507__ -gdwarf-3 -Wall -MMD -MP -MF"User/OLED/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


