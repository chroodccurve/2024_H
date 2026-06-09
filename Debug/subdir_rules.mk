################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ti/ccs2050/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Encoder" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/sys" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Sensor" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/WIT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Control" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Debug" -I"D:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"D:/ti/mspm0_sdk_2_10_00_04/source" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/BT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/OLED" -DMOTION_DRIVER_TARGET_MSPM0 -D__MSPM0G3507__ -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-68395667: ../main.syscfg
	@echo 'SysConfig - building file: "$<"'
	"D:/ti/ccs2050/ccs/utils/sysconfig_1.27.0/sysconfig_cli.bat" -s "D:/ti/mspm0_sdk_2_10_00_04/.metadata/product.json" --script "C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/main.syscfg" -o "." --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.cmd: build-68395667 ../main.syscfg
device.opt: build-68395667
device.cmd.genlibs: build-68395667
ti_msp_dl_config.c: build-68395667
ti_msp_dl_config.h: build-68395667
Event.dot: build-68395667

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ti/ccs2050/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Encoder" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/sys" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Sensor" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/WIT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Control" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Debug" -I"D:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"D:/ti/mspm0_sdk_2_10_00_04/source" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/BT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/OLED" -DMOTION_DRIVER_TARGET_MSPM0 -D__MSPM0G3507__ -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g350x_ticlang.o: D:/ti/mspm0_sdk_2_10_00_04/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0g350x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ti/ccs2050/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Encoder" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/sys" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Sensor" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/WIT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Control" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/Debug" -I"D:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"D:/ti/mspm0_sdk_2_10_00_04/source" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/BT" -I"C:/Users/CHEN/workspace_ccstheia/MSPM0G3507_Car/User/OLED" -DMOTION_DRIVER_TARGET_MSPM0 -D__MSPM0G3507__ -gdwarf-3 -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


