/**
  ******************************************************************************
  * file           : main.c
  * brief          : Main program body
  *                  Calls target system initialization then loop in main.
  ******************************************************************************
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "mx_tim2.h"
#include "mx_tim15.h"
#include "mx_i2c1.h"
#include "mx_gpio_default.h"

/*SOLENOIDS*/

static void start_solenoid_A(void)
	  { /*CLOSING SOLENOID B FIRST*/
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_B_PIN, HAL_GPIO_PIN_RESET);
	    /*THEN OPEN SOLENOID A*/
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_A_PIN, HAL_GPIO_PIN_SET);
	  }


	  static void start_solenoid_B(void)
	  { /*CLOSING SOLENOID A FIRST*/
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_A_PIN, HAL_GPIO_PIN_RESET);
	    /*THEN OPEN SOLENOID B*/
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_B_PIN, HAL_GPIO_PIN_SET);
	  }


	  static void stop_solenoids_AB(void)
	  {/*CLOSING SOLENOID A */
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_A_PIN, HAL_GPIO_PIN_RESET);
	    /*CLOSING SOLENOID B*/
	    HAL_GPIO_WritePin(HAL_GPIOB, SOL_B_PIN, HAL_GPIO_PIN_RESET);
	  }

/*RED + YELLOW PANIC LEDS*/
/*WE CAN ACCESS THEM LIKE
	   * yellow_LED(1) --> on
	   * yellow_LED(0)---> off*
	   * red_LED(1) --> on
	   * red_LED(0)---> off*/


	  /*TURN ON/OFF YELLOW LED*/
	  static void yellow_LED(int on)
	  {
	    HAL_GPIO_WritePin(HAL_GPIOB, LED_YELLOW_PIN,
	                      on ? HAL_GPIO_PIN_SET : HAL_GPIO_PIN_RESET);
	  }

	  /*TURN ON/OFF RED LED*/
	  static void red_LED(int on)
	  {
	    HAL_GPIO_WritePin(HAL_GPIOB, LED_RED_PIN,
	                      on ? HAL_GPIO_PIN_SET : HAL_GPIO_PIN_RESET);
	  }

	  /*MAKE YELLOW LED BLINK*/

	  static void yellow_blink(int on){
		  if (on==1){
		  HAL_GPIO_WritePin(HAL_GPIOB, LED_YELLOW_PIN, HAL_GPIO_PIN_SET);
		  HAL_Delay(1000);
		  HAL_GPIO_WritePin(HAL_GPIOB, LED_YELLOW_PIN, HAL_GPIO_PIN_RESET);
		  HAL_Delay(1000);
	  }
	  }

	  /*MAKE RED LED BLINK*/
	  static void red_blink(int on){
	  		  while (on==1){
	  		  HAL_GPIO_WritePin(HAL_GPIOB, LED_RED_PIN, HAL_GPIO_PIN_SET);
	  		  HAL_Delay(1000);
	  		  HAL_GPIO_WritePin(HAL_GPIOB, LED_RED_PIN, HAL_GPIO_PIN_RESET);
	  		  HAL_Delay(1000);
	  	  }


 /*405 + 445 nm LEDS*/
	  static void LED_405nm(int on, int brightness){
		  /* TIMER -> RETREIVE HANDLE */
		  hal_tim_handle_t *led405 = mx_tim2_gethandle();
		  HAL_TIM_OC_StartChannel(led405, HAL_TIM_CHANNEL_1);
		  HAL_TIM_Start(led405);
		  HAL_TIM_OC_SetCompareUnitPulse(led405, HAL_TIM_OC_COMPARE_UNIT_1, brightness);

	  }
	  static void LED_445nm(int on, int brightness){
		  /* TIMER -> RETREIVE HANDLE */
		  hal_tim_handle_t *led445 = mx_tim15_gethandle();
		  HAL_TIM_OC_StartChannel(led445, HAL_TIM_CHANNEL_1);
		  HAL_TIM_Start(led445);
		  HAL_TIM_OC_SetCompareUnitPulse(led445, HAL_TIM_OC_COMPARE_UNIT_1, brightness);

	  }

/*VIBRATOR*/

#define VIBRATOR_DRIVER_ADDRESS  (0x5A << 1)


	  static hal_status_t vibrator_write_register(uint8_t register_number, uint8_t value)
{
	/* Configuration steps /
	 * * 1. GET I2C OBJECT*/
  hal_i2c_handle_t *i2c = mx_i2c1_i2c_gethandle();

  /* 2. Define number of bytes needed*/
  /*We need an array of 2 bytes so we can use vibrator_write_register(x,y)
   */
  uint8_t bytes_to_send[2] = {register_number, value};

  /* 3. Send data*/
  return HAL_I2C_MASTER_Transmit(i2c, VIBRATOR_DRIVER_ADDRESS,
                                 bytes_to_send, 2, 100);
}

	/*START VIBRATOR*/
	static void start_vibrator(void)
{
		hal_status_t status;
  HAL_GPIO_WritePin(HAL_GPIOB, DRV_EN_PIN, HAL_GPIO_PIN_SET);

  /*DATASHEET WANTS US TO WAIT 250 uS*/
  HAL_Delay(1);
/*LEAVE STANDBY*/
  /*We need to write mode register [0X01 to 0X00] TO REMOVE DEVICE FROM STANBY*/
  vibrator_write_register(0x01, 0x00);

  /*We need [0x01A, 0x00] to select feedback register. It controls LRA, ERM]
   * 0x00 selects ERM
   *0x80 selects LRA*/
  vibrator_write_register(0x1A, 0x00);
  vibrator_write_register(0x1D, 0x28);

  /*SELECT REAL TIME PLAYBACK ---> CONTROLS STRENGTH OF VIBRATION*/
  /*0X01 = MODE REGISTER*
   * 0X05= RTP
   */
  status = vibrator_write_register(0x01, 0x05); //performs vibrator_write_register(0x01, 0x05) AND assigns to status
  if (status!= HAL_OK){
	  red_LED(1);
  } else { red_LED(0);}
}


	/*SET VIBRATION STRENGTH*/
	/*strength ranges from 0 = stopped to 255=max*/
	static void set_vibration_strength(uint8_t strength)
{
  vibrator_write_register(0x02, strength);
}

  static void stop_vibrator(void){
/*ORDER SWAPPED --> We start with standby off then disable pin,
	* because once pin is disabled we can't send commands anymore*/

	  hal_status_t status;

	  /*Put device back into standby*/
	  	  status = vibrator_write_register(0x01, 0x40);
	  	status = vibrator_write_register(0x01,0x40);
	  		  if (status !=HAL_OK){
	  			  yellow_LED(1);}

	  		/*Wait*/
	  			  HAL_Delay(250);

		  /*Disable GPIO*/
		HAL_GPIO_WritePin(HAL_GPIOB, DRV_EN, HAL_GPIO_PIN_RESET);


	  }

/*PHOTODIODE*/
#define PHOTODIODE_ADC_ADDRESS  (0x48 << 1)


static hal_status_t read_photodiode_mv(double *measured_voltage)
{
	/* Configuration steps /
	/* GET I2C OBJECT*/
  hal_i2c_handle_t *i2c = mx_i2c1_i2c_gethandle();
  hal_status_t status;


  /* 2. Define number of bytes needed*/
  /*0x01 = configuration bit*/
  /*0x83 = first byte = 8 bits */
  /*0x83 = second byte (total 16 bits)*/
  uint8_t bytes_to_send[3] = {0x01, 0x83, 0x83};

  /* 3. Send command to ADC*/
  /*Measure the voltage difference between AIN0 and AIN1 and take one measurement.*/
  /*we send 3 bits to ADC
   * 100 = 128 samples per second
   */

  status = HAL_I2C_MASTER_Transmit(i2c, PHOTODIODE_ADC_ADDRESS, bytes_to_send, 3, 100);


  if (status != HAL_OK)
  {
	  yellow_LED(1);
	  return status; /*program will stop here if error*/
  }

  /* ADC takes 128 measurements per second so 1/128=8ms
   * so we wait 10 ms  */
  HAL_Delay(10);

  /* Look to 0x00. That's where the measurement is
   * ie the voltage difference between Ain0-Ain1 */
  uint8_t voltage_measurement = 0x00;

  /*Send command to ADC*/
  status = HAL_I2C_MASTER_Transmit(i2c, PHOTODIODE_ADC_ADDRESS, &voltage_measurement, 1, 100);
  if (status != HAL_OK)
  {
	  red_blink(1);
	  return status; /*program will stop here if error*/
  }

  /* READING DATA
   * Reading 2 bytes (16 bits) from register 0x00 */

  uint8_t reading_8bit[2]; /*defines 2 bytes*/
  status = HAL_I2C_MASTER_Receive(i2c, PHOTODIODE_ADC_ADDRESS, reading_8bit, 2, 100);
  if (status != HAL_OK)
  {
	  yellow_blink(1);
	  return status; /*program will stop here if error*/
  }

  /* CONVERT BITS TO VOLTAGE
   * signed 16 bits = 2^16= -32768 to 32767
   * so step size will be voltage measurement range/bit range
   * step size = 4.096/32768=0.000125 or 0.125 mV
   */

  int16_t reading_16bit;

  /*combining two 8 bits. Shift first bit 8x to the left to make room on the right for bit 2*/
  /*(int16_t) is a type cast*/
  reading_16bit = (int16_t)((reading_8bit[0] << 8) | reading_8bit[1]);


  *measured_voltage = reading_16bit * 0.125; /*converts to double*/

  bool life_on_planet = false;
  if (*measured_voltage > 125){ /*1st measurement brightness over time
  /* voltage over time change over time denotes biological activity. ring buffer
   * placeholder values
   *
   * Send out chunked data to marwan over UART to CAN does averaging, 50 hz chunked down
   */
	   life_on_planet=true;
  } else  {life_on_planet = false; }

  (void)life_on_planet;


  return HAL_OK;
}

int main(void)
{

  if (mx_system_init() != SYSTEM_OK)
  {
    return (-1);
  }
  else
  {
	 /*TEST LEDS*/
	 red_LED(1);
	 HAL_Delay(1000);
	 red_LED(0);
	 yellow_LED(1);
	 HAL_Delay(1000);
	 yellow_LED(0);

	 /*TEST 405-445nm LEDS*/
	 /*Brightness ranges from 0-1000, 1000=100%*/
	 LED_405(1, 500); /*50% brightness */
	 LED_445(1,250); /*25% brightness */

	  /*TEST SOLENOIDS*/
	  start_solenoid_A();
	  HAL_Delay(2000);
	  start_solenoid_B();
	  HAL_Delay(2000);
	  stop_solenoids_AB();
	  HAL_Delay(2000);

	 /*TEST DRIVER */
	  /*Red blink means
	   * Yellow blink means
	   */
	  start_vibrator();
	  set_vibration_strength(150);
	  HAL_Delay(2000);
	   stop_vibrator();

	  /*TEST PHOTODIODE */
	   /*Red blink means
	    * Yellow blink means
	    */
	  double photodiode_current = 0.0;

	  while(1){
	  hal_status_t status = read_photodiode_mv(&photodiode_current);
	  if(status == HAL_OK){
		  yellow_LED(0);}
	  }
	  HAL_Delay(1000);
	          }

	   /*TEST COMMUNICATION TO MAIN BOARD*/

  Chlorophyle 670 740 nm expected
  PNM 520nm to 600nm expected
  3rd mystery test HPTS 510nm

  1st test. take led and shine it and see how much led light leaks through past cut out lens.
  in reality, we expect 10x finer in brightness change.  USE LENS

  Brightness tests max and min light





	           }
	         }
	       /* end main */

