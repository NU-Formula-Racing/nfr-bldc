// NFR27 inverter. Starts as a copy of hw_nfr_26_front_inverter; update for NFR27 hardware.
#ifndef HW_NFR27_INVERTER_H_
#define HW_NFR27_INVERTER_H_

#define HW_NAME					"NFR27_INVERTER"


// This doesn't seem to be referenced anywhere so probably not needed
#define HW_MAJOR				1
#define HW_MINOR				0


// HW PROPERTIES
// #define HW_HAS_DRV8301 // Not sure about this - might be good for fault stuff but don't want SPI?
#define HW_HAS_3_SHUNTS
#define HW_HAS_PHASE_SHUNTS
// got rid of property "permanent NRF"
// No HW_HAS_PHASE_FILTERS: VOLT_FILT (PC13) switches the filter caps on ALL five
// voltage-amp channels (U, V, W, DC bus, FET temp), not only the phases. Turning it on
// at PWM start makes the bus/temp readings jump while the caps settle (false OV/UV/temp
// faults), so the filter is kept off permanently.

// 18V_TS (gate drive) is boosted from 5V_TS (U3, UCC33420). Charging all three empty
// bootstrap caps in the first PWM cycle overloads U3 and 5V_TS collapses (AMC1311s and
// the DRV fault line drop out). Precharge them gently first, see mcpwm_foc.c.
#define HW_BOOTSTRAP_PRECHARGE

// Macros
#define ENABLE_GATE()			palSetPad(GPIOB, 5)
#define DISABLE_GATE()			palClearPad(GPIOB, 5)
#define DCCAL_ON()    // Literally no clue what this means ------------------------------------------------------------------------
#define DCCAL_OFF()
#define IS_DRV_FAULT()			(!palReadPad(GPIOB, 7))

#define PHASE_FILTER_GPIO		GPIOC
#define PHASE_FILTER_PIN		13
#define PHASE_FILTER_ON()		palClearPad(PHASE_FILTER_GPIO, PHASE_FILTER_PIN) // kept off, see above
#define PHASE_FILTER_OFF()		palClearPad(PHASE_FILTER_GPIO, PHASE_FILTER_PIN)

#define CURRENT_FILTER_GPIO		GPIOD
#define CURRENT_FILTER_PIN		2
#define CURRENT_FILTER_ON()		palSetPad(CURRENT_FILTER_GPIO, CURRENT_FILTER_PIN)
#define CURRENT_FILTER_OFF()	palClearPad(CURRENT_FILTER_GPIO, CURRENT_FILTER_PIN)

#define LED_GREEN_GPIO			GPIOC
#define LED_GREEN_PIN			6
#define LED_RED_GPIO			GPIOC
#define LED_RED_PIN				7
#define LED_GREEN_ON()			palSetPad(LED_GREEN_GPIO, LED_GREEN_PIN)
#define LED_GREEN_OFF()			palClearPad(LED_GREEN_GPIO, LED_GREEN_PIN)
#define LED_RED_ON()			palSetPad(LED_RED_GPIO, LED_RED_PIN)
#define LED_RED_OFF()			palClearPad(LED_RED_GPIO, LED_RED_PIN)

// Ignoring sensor port voltage control

// // Not sure if shutdown pin is needed because it's left floating on hardware ---------------------------------------------------------
// // Shutdown pin
// #define HW_SHUTDOWN_GPIO		GPIOC
// #define HW_SHUTDOWN_PIN			5
// #define HW_SHUTDOWN_HOLD_ON()	palSetPad(HW_SHUTDOWN_GPIO, HW_SHUTDOWN_PIN)
// #define HW_SHUTDOWN_HOLD_OFF()	palClearPad(HW_SHUTDOWN_GPIO, HW_SHUTDOWN_PIN)
// #define HW_SAMPLE_SHUTDOWN()	hw_sample_shutdown_button()

/* // Hold shutdown pin early to wake up on short pulses
#define HW_EARLY_INIT()			palSetPadMode(HW_SHUTDOWN_GPIO, HW_SHUTDOWN_PIN, PAL_MODE_OUTPUT_PUSHPULL); \
								HW_SHUTDOWN_HOLD_ON(); \
								palSetPadMode(GPIOD, 2, \
								PAL_MODE_OUTPUT_PUSHPULL | \
								PAL_STM32_OSPEED_HIGHEST); \
								CURRENT_FILTER_ON()
*/




// Using ADC from hw_60_core.h, not from example
/*
 * ADC Vector
 *
 * 0:	IN0		SENS1
 * 1:	IN1		SENS2
 * 2:	IN2		SENS3
 * 3:	IN10	CURR1
 * 4:	IN11	CURR2
 * 5:	IN12	CURR3
 * 6:	IN5		ADC_EXT1
 * 7:	IN6		ADC_EXT2
 * 8:	IN3		TEMP_PCB
 * 9:	IN14	TEMP_MOTOR
 * 10:	IN15	ADC_EXT3, Shutdown on MK3
 * 11:	IN13	AN_IN
 * 12:	Vrefint
 * 13:	IN0		SENS1
 * 14:	IN1		SENS2
 */

#define HW_ADC_INJ_CHANNELS		3
#define HW_ADC_NBR_CONV			5
#define HW_ADC_CHANNELS			(HW_ADC_NBR_CONV * 3)

// ADC Indexes
#define ADC_IND_SENS1			3
#define ADC_IND_SENS2			4
#define ADC_IND_SENS3			5
#define ADC_IND_CURR1			0
#define ADC_IND_CURR2			1
#define ADC_IND_CURR3			2
#define ADC_IND_VIN_SENS		11
#define ADC_IND_EXT				6
#define ADC_IND_EXT2			7
#define ADC_IND_TEMP_MOS		8
#define ADC_IND_TEMP_MOTOR		9
#define ADC_IND_VREFINT			12
#define ADC_IND_SHUTDOWN		10

// Component parameters
#ifndef V_REG
#define V_REG					3.3
#endif
// NFR27 voltage chain (DC bus and each phase):
//   power board divider 3 x 1M + 10k  -> 10k/3.01M = 1/301
//   AMC1311B (isolation board), gain 1, linear to 2.0 V input  -> ~602 V full scale
//   control board diff amp U12: 16k/10k = 1.6 (referenced to GND)
//   V_adc = V_bus * 1.6 / 301  ->  (VIN_R1 + VIN_R2) / VIN_R2 = 301 / 1.6 = 188.125
#ifndef VIN_R1
#define VIN_R1					187.125
#endif
#ifndef VIN_R2
#define VIN_R2					1
#endif
// Defined in V/V
// #ifndef VOLT_AMP_GAIN
// #define VOLT_AMP_GAIN           0.00509014
// #endif
// // Gain for voltage across shunt
// Overall phase-current gain in V/A (CURRENT_SHUNT_RES = 1): 0.3 mOhm shunt -> AMC3302 -> diff amp.
// Bench-measured 2026-11-19: 20.4-20.7 ADC counts/A on all three phases (= 0.0164-0.0167 V/A).
// NFR27 phase current chain:
//   R14 phase shunt 0.3 mOhm (BVN-Z-R0003) -> AMC3302 gain 41 -> control board U10 16k/12k = 1.333, centered on 1.65 V
//   0.0003 * 41 * 1.3333 = 0.0164 V/A  ->  ADC range +/-1.65 V = +/-100 A (see HW_LIM_CURRENT below)
#ifndef CURRENT_AMP_GAIN
#define CURRENT_AMP_GAIN		0.0164
#endif
// Current flowing into the phase terminal (motor -> inverter) raises the ADC reading,
// but VESC defines positive phase current as inverter -> motor, so flip the sign.
#define INVERTED_SHUNT_POLARITY
#ifndef CURRENT_SHUNT_RES
#define CURRENT_SHUNT_RES		1
#endif

// Input voltage 
#define GET_INPUT_VOLTAGE()		((V_REG / 4095.0) * (float)ADC_Value[ADC_IND_VIN_SENS] * ((VIN_R1 + VIN_R2) / VIN_R2))

// NTC Thermistors
#define v_adc(adc_val)			(3.3 * adc_val / 4095.0)
// #define NTC_RES(adc_val)		((4095.0 * 10000.0) / adc_val - 10000.0)
// #define NTC_RES(adc_val)		(-33000.0 * (3.3 * adc_val / 4095.0)) / ((3.3 * adc_val / 4095.0) - 5)
// NFR27 power-stage NTC: R2 on power board, NCU15XH103 (10k @ 25C, B = 3380), to VSS
//   pull-up R9 = 15k to 5V_TS (isolation board) -> AMC1311B (gain 1) -> U12 gain 1.6
//   V_adc = 1.6 * 5.0 * R / (R + 15k)  ->  R = 15k * x / (1 - x), x = V_adc / 8
//   Note: AMC1311 input tops out at ~2.0 V, so readings saturate at ~24 C and below (fine for overtemp).
#define NTC_PULLUP_RES			15000.0
#define NTC_SENSE_SCALE			8.0
#define NTC_RES(adc_val)		(NTC_PULLUP_RES * (v_adc(adc_val) / NTC_SENSE_SCALE) / (1.0 - (v_adc(adc_val) / NTC_SENSE_SCALE)))
#define NTC_TEMP(adc_ind)		(1.0 / ((logf(NTC_RES(ADC_Value[adc_ind]) / 10000.0) / 3380.0) + (1.0 / 298.15)) - 273.15)

// CHANGE THIS ONCE THERMISTOR, ETC IS DECIDED ON -----------------------------------------------------------------------------------------
#define NTC_RES_MOTOR(adc_val)	(10000.0 / ((4095.0 / (float)adc_val) - 1.0)) // Motor temp sensor on low side
#define NTC_TEMP_MOTOR(beta)	(1.0 / ((logf(NTC_RES_MOTOR(ADC_Value[ADC_IND_TEMP_MOTOR]) / 10000.0) / beta) + (1.0 / 298.15)) - 273.15)

// Voltage on ADC channel
#define ADC_VOLTS(ch)			((float)ADC_Value[ch] / 4096.0 * V_REG)

// Double samples in beginning and end for positive current measurement.
// Useful when the shunt sense traces have noise that causes offset.
#ifndef CURR1_DOUBLE_SAMPLE
#define CURR1_DOUBLE_SAMPLE		0
#endif
#ifndef CURR2_DOUBLE_SAMPLE
#define CURR2_DOUBLE_SAMPLE		0
#endif
#ifndef CURR3_DOUBLE_SAMPLE
#define CURR3_DOUBLE_SAMPLE		0
#endif

// COMM-port ADC GPIOs
#define HW_ADC_EXT_GPIO			GPIOA
#define HW_ADC_EXT_PIN			5
#define HW_ADC_EXT2_GPIO		GPIOA
#define HW_ADC_EXT2_PIN			6


// UART Peripheral
#define HW_UART_DEV				SD3
#define HW_UART_GPIO_AF			GPIO_AF_USART3
#define HW_UART_TX_PORT			GPIOB
#define HW_UART_TX_PIN			10
#define HW_UART_RX_PORT			GPIOB
#define HW_UART_RX_PIN			11


// Permanent UART Peripheral (for NRF51)
#define HW_UART_P_BAUD			115200
#define HW_UART_P_DEV			SD4
#define HW_UART_P_DEV_TX		SD5 // UART for TX, due to mistake below
#define HW_UART_P_GPIO_AF		GPIO_AF_UART4
#define HW_UART_P_TX_PORT		GPIOC
#define HW_UART_P_TX_PIN		12 // This is a mistake in the HW. We have to use a hack to use UART5.
#define HW_UART_P_RX_PORT		GPIOC
#define HW_UART_P_RX_PIN		11

// ICU Peripheral for servo decoding - Can probably get rid of this
#define HW_USE_SERVO_TIM4
#define HW_ICU_TIMER			TIM4
#define HW_ICU_TIM_CLK_EN()		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE)
#define HW_ICU_DEV				ICUD4
#define HW_ICU_CHANNEL			ICU_CHANNEL_1
#define HW_ICU_GPIO_AF			GPIO_AF_TIM4
#define HW_ICU_GPIO				GPIOB
#define HW_ICU_PIN				6

// I2C Peripheral
#define HW_I2C_DEV				I2CD2
#define HW_I2C_GPIO_AF			GPIO_AF_I2C2
#define HW_I2C_SCL_PORT			GPIOB
#define HW_I2C_SCL_PIN			10
#define HW_I2C_SDA_PORT			GPIOB
#define HW_I2C_SDA_PIN			11

// Hall/encoder pins
#define HW_HALL_ENC_GPIO1		GPIOC
#define HW_HALL_ENC_PIN1		6
#define HW_HALL_ENC_GPIO2		GPIOC
#define HW_HALL_ENC_PIN2		7
#define HW_HALL_ENC_GPIO3		GPIOC
#define HW_HALL_ENC_PIN3		8
#define HW_ENC_TIM				TIM3
#define HW_ENC_TIM_AF			GPIO_AF_TIM3
#define HW_ENC_TIM_CLK_EN()		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE)
#define HW_ENC_EXTI_PORTSRC		EXTI_PortSourceGPIOC
#define HW_ENC_EXTI_PINSRC		EXTI_PinSource8
#define HW_ENC_EXTI_CH			EXTI9_5_IRQn
#define HW_ENC_EXTI_LINE		EXTI_Line8
#define HW_ENC_EXTI_ISR_VEC		EXTI9_5_IRQHandler
#define HW_ENC_TIM_ISR_CH		TIM3_IRQn
#define HW_ENC_TIM_ISR_VEC		TIM3_IRQHandler

// // SPI pins
// #define HW_SPI_DEV				SPID1
// #define HW_SPI_GPIO_AF			GPIO_AF_SPI1
// #define HW_SPI_PORT_NSS			GPIOB
// #define HW_SPI_PIN_NSS			11
// #define HW_SPI_PORT_SCK			GPIOA
// #define HW_SPI_PIN_SCK			5
// #define HW_SPI_PORT_MOSI		GPIOA
// #define HW_SPI_PIN_MOSI			7
// #define HW_SPI_PORT_MISO		GPIOA
// #define HW_SPI_PIN_MISO			6
// SPI pins
#define HW_SPI_DEV				SPID1
#define HW_SPI_GPIO_AF			GPIO_AF_SPI1
#define HW_SPI_PORT_NSS			GPIOA
#define HW_SPI_PIN_NSS			15
#define HW_SPI_PORT_SCK			GPIOC
#define HW_SPI_PIN_SCK			10
#define HW_SPI_PORT_MOSI		GPIOC
#define HW_SPI_PIN_MOSI			12
#define HW_SPI_PORT_MISO		GPIOC
#define HW_SPI_PIN_MISO			11

// // SPI for DRV8301 - probably get rid of this????
// #define DRV8301_MOSI_GPIO		GPIOB
// #define DRV8301_MOSI_PIN		4
// #define DRV8301_MISO_GPIO		GPIOB
// #define DRV8301_MISO_PIN		3
// #define DRV8301_SCK_GPIO		GPIOC
// #define DRV8301_SCK_PIN			10
// #define DRV8301_CS_GPIO			GPIOC
// #define DRV8301_CS_PIN			9

// Resolver interface pins
#define AD2S1205_SAMPLE_GPIO	GPIOB
#define AD2S1205_SAMPLE_PIN		6
#define AD2S1205_RDVEL_GPIO     GPIOC
#define AD2S1205_RDVEL_PIN      14

// Ignoring MPU950
	
// Ignoring NRF SWD

// Measurement macros - double check what these do ----------------------------------------------------------------------------------------------------------------------
#define ADC_V_L1				ADC_Value[ADC_IND_SENS1]
#define ADC_V_L2				ADC_Value[ADC_IND_SENS2]
#define ADC_V_L3				ADC_Value[ADC_IND_SENS3]
#define ADC_V_ZERO				(ADC_Value[ADC_IND_VIN_SENS] / 2)

// Macros
#define READ_HALL1()			palReadPad(HW_HALL_ENC_GPIO1, HW_HALL_ENC_PIN1)
#define READ_HALL2()			palReadPad(HW_HALL_ENC_GPIO2, HW_HALL_ENC_PIN2)
#define READ_HALL3()			palReadPad(HW_HALL_ENC_GPIO3, HW_HALL_ENC_PIN3)

// Override dead time. See the stm32f4 reference manual for calculating this value.
#define HW_DEAD_TIME_NSEC					1000.0

// Default setting overrides
#ifndef MCCONF_DEFAULT_MOTOR_TYPE
#define MCCONF_DEFAULT_MOTOR_TYPE		MOTOR_TYPE_FOC
#endif
#ifndef MCCONF_FOC_F_ZV
#define MCCONF_FOC_F_ZV					40000.0	// 20 kHz switching; smoother at high ERPM than 20000 (bench 2026-11-30)
#endif
#ifndef MCCONF_FOC_DT_US
#define MCCONF_FOC_DT_US				0.3		// 0.55 over-corrects at high bus voltage, 0.15 fails to start (bench 2026-11-30)
#endif
#ifndef MCCONF_L_MAX_ABS_CURRENT
#define MCCONF_L_MAX_ABS_CURRENT		90.0	// The maximum absolute current above which a fault is generated (must stay below the ~100 A ADC range)
#endif
#ifndef MCCONF_FOC_SAMPLE_V0_V7
#define MCCONF_FOC_SAMPLE_V0_V7			true	// Run control loop in both v0 and v7 (requires phase shunts) - check if this should actually be true
#endif

// Setting limits
// Phase current can only be measured up to ~+/-100 A (see CURRENT_AMP_GAIN). Raising these needs a lower
// control-board amp gain (R36/R40) first, otherwise the overcurrent fault cannot trip.
#define HW_LIM_CURRENT			-90.0, 90.0
#define HW_LIM_CURRENT_IN		-90.0, 90.0
#define HW_LIM_CURRENT_ABS		0.0, 95.0
// default lim_vin is 6, 57
#define HW_LIM_VIN				6.0, 600.0	// AMC1311 linear range ends at ~602 V
#define HW_LIM_ERPM				-200e3, 200e3
#define HW_LIM_DUTY_MIN			0.0, 0.1
#define HW_LIM_DUTY_MAX			0.0, 0.99
#define HW_LIM_TEMP_FET			-40.0, 140.0


#endif /*HW_NFR27_INVERTER_H_*/