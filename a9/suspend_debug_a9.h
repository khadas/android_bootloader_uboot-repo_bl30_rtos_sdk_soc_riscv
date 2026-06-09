/*
 * Copyright (c) 2021-2023 Amlogic, Inc. All rights reserved.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef __SUSPEND_DEBUG_A9_H__
#define __SUSPEND_DEBUG_A9_H__

#if BL30_SUSPEND_DEBUG_EN
extern struct xPwmMesonVoltage vddcpu_a78_table[];
extern struct xPwmMesonVoltage vddcpu_a78sram_table[];
extern struct xPwmMesonVoltage vddcpu_a55sram_table[];
extern struct xPwmMesonVoltage vddcpu_a55_table[];
extern struct xPwmMesonVoltage vddee_ddr_gpu_table[];
extern struct xPwmMesonVoltage vddnpu_table[];

static inline void show_pwm_regs(void)
{
	uint32_t duty_reg, vol = 0, table_size;

	if (IS_EN(BL30_SHOW_PWM_VOLT)) {
		printf("PIN_MUX_REGD0 0x%x\n", REG32(PADCTRL_PIN_MUX_REGAO_0));
		printf("PIN_MUX_REGD1 0x%x\n", REG32(PADCTRL_PIN_MUX_REGAO_1));
		printf("GPIOAO_DS 0x%x\n", REG32(PADCTRL_GPIOAO_DS));
		printf("PWM_CLK_A 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_A_CTRL));
		printf("PWM_CLK_B 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_B_CTRL));
		printf("PWM_CLK_C 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_C_CTRL));
		printf("PWM_CLK_D 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_D_CTRL));
		printf("PWM_CLK_E 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_E_CTRL));
		printf("PWM_CLK_F 0x%x\n", REG32(AO_CLKCTRL_PWM_CLK_F_CTRL));
		printf("PWM_REG_A 0x%x\n", REG32(AO_PWM_MISC_REG_A));//A78
		printf("PWM_REG_B 0x%x\n", REG32(AO_PWM_MISC_REG_B));//A78_SRAM
		printf("PWM_REG_C 0x%x\n", REG32(AO_PWM_MISC_REG_C));//A55_SRAM
		printf("PWM_REG_D 0x%x\n", REG32(AO_PWM_MISC_REG_D));//A55
		printf("PWM_REG_E 0x%x\n", REG32(AO_PWM_MISC_REG_E));//EE_DDR_GPU
		printf("PWM_REG_F 0x%x\n", REG32(AO_PWM_MISC_REG_F));//NPU

		if (xGpioGetValue(GPIO_TEST_N) != GPIO_LEVEL_LOW) {
			duty_reg = REG32(AO_PWM_PWM_E);
			table_size = vPwmMesonGetVoltTableSize(VDDEE_DDR_GPU_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddee_ddr_gpu_table[i].Duty_reg) {
					vol = vddee_ddr_gpu_table[i].Voltage_mv;
					break;
				}
			printf("PWM_E 0x%x, ee ddr gpu %d mV\n", duty_reg, vol);
		} else {
			printf("ee ddr gpu sram is poweroff\n");
		}

		if (xGpioGetValue(GPIOD_2) != GPIO_LEVEL_LOW) {
			duty_reg = REG32(AO_PWM_PWM_A);
			table_size = vPwmMesonGetVoltTableSize(VDDCPU_A78_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddcpu_a78_table[i].Duty_reg) {
					vol = vddcpu_a78_table[i].Voltage_mv;
					break;
				}
			printf("PWM_A 0x%x, a78 %d mV\n", duty_reg, vol);

			duty_reg = REG32(AO_PWM_PWM_B);
			table_size = vPwmMesonGetVoltTableSize(VDDCPU_A78_SRAM_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddcpu_a78sram_table[i].Duty_reg) {
					vol = vddcpu_a78sram_table[i].Voltage_mv;
					break;
				}
			printf("PWM_B 0x%x, a78sram %d mV\n", duty_reg, vol);

			duty_reg = REG32(AO_PWM_PWM_C);
			table_size = vPwmMesonGetVoltTableSize(VDDCPU_A55_SRAM_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddcpu_a55sram_table[i].Duty_reg) {
					vol = vddcpu_a55sram_table[i].Voltage_mv;
					break;
				}
			printf("PWM_C 0x%x, a55sram %d mV\n", duty_reg, vol);

			duty_reg = REG32(AO_PWM_PWM_D);
			table_size = vPwmMesonGetVoltTableSize(VDDCPU_A55_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddcpu_a55_table[i].Duty_reg) {
					vol = vddcpu_a55_table[i].Voltage_mv;
					break;
				}
			printf("PWM_D 0x%x, a55 %d mV\n", duty_reg, vol);

			duty_reg = REG32(AO_PWM_PWM_F);
			table_size = vPwmMesonGetVoltTableSize(VDD_NPU_VOLT);
			for (uint32_t i = 0; i < table_size; i++)
				if (duty_reg == vddnpu_table[i].Duty_reg) {
					vol = vddnpu_table[i].Voltage_mv;
					break;
				}
			printf("PWM_F 0x%x, npu %d mV\n", duty_reg, vol);

		} else {
			printf("a78 a55 npu gpu ddr cpusram is poweroff\n");
		}
	} //BL30_SHOW_PWM_VOLT
}
static const char * const cpu_str[] = {
	[0] = "CPU_TOP",
	[1] = "DSPA",
};

static inline void dump_cpuN_fsm_regs(uint32_t i)
{
	printf("%s_FSM\n", cpu_str[i]);
	for (int j = 0; j < 0x30; j++)
		printf("0x%x\n ", REG32(0x30*i + PWRCTRL_CPUTOP_AUTO_OFF_CTRL0 + 4 * j));
}

static inline void dump_cpu_fsm_regs(void)
{
	/* for s6, have cpu_top and DSPA*/
	if (IS_EN(BL30_DUMP_CPU_FSM)) {
		for (int id = 0; id < 2; id++)
			dump_cpuN_fsm_regs(id);
	}
}
#endif

#endif /* __SUSPEND_DEBUG_A9_H__ */
