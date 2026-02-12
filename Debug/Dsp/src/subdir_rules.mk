################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Dsp/src/%.obj: ../Dsp/src/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/bin/cl2000" -v28 -ml -mt --float_support=fpu32 --idiv_support=idiv0 --tmu_support=tmu0 --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/LED" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Can/candsp" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/BootLoad" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/flash_API" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/flash_API/Constants" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/lib_include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/lib_include/inc" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/com_include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Can/can" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Public" --include_path="C:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/include" --advice:performance=all --define=_FLASH -g --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="Dsp/src/$(basename $(<F)).d_raw" --obj_directory="Dsp/src" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

Dsp/src/%.obj: ../Dsp/src/%.asm $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: C2000 Compiler'
	"C:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/bin/cl2000" -v28 -ml -mt --float_support=fpu32 --idiv_support=idiv0 --tmu_support=tmu0 --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/LED" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Can/candsp" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/BootLoad" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/flash_API" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/flash_API/Constants" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/lib_include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/lib_include/inc" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/com_include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Can/can" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Dsp/include" --include_path="C:/vertech/FlexChar900/ReleaseCode/Ti280025_flashLoad-Org/Public" --include_path="C:/ti/ccs1210/ccs/tools/compiler/ti-cgt-c2000_22.6.0.LTS/include" --advice:performance=all --define=_FLASH -g --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="Dsp/src/$(basename $(<F)).d_raw" --obj_directory="Dsp/src" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


