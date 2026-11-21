/**
  ******************************************************************************
  * file           : main.h
  * brief          : Header for main.c file.
  *                  This file contains the common defines of the application.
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAIN_H
#define MAIN_H

/* Includes ------------------------------------------------------------------*/
#include "mx_hal_def.h"
#include "mx_system.h"

/*SOLENOIDS*/
/*Use PWM to change direction of fluid*/
static void start_solenoid_A(void); /*dont touch solenoid B if A*/
static void start_solenoid_B(void);
static void stop_solenoids_AB(void);

/*405 + 445 nm LEDS*/
static void LED_405(int on, int brightness);
static void LED_445(int on, int brightness);

/* Red+Yellow Panic LEDs*/
static void red_LED(int on);
static void yellow_LED(int on);
static void red_blink(int on);
static void yellow_blink(int on);

/*Vibrator*/
static hal_status_t vibrator_write_register(uint8_t register_number, uint8_t value);
static void start_vibrator(void);
static void stop_vibrator(void);

/*Photodiode*/
static hal_status_t read_photodiode_mv(double *measured_voltage);

/*UART Communication to main board*/



#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MAIN_H */
