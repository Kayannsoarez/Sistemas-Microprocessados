/**
  * @file   servo.h
  * @brief  Controle de um servo motor por PWM
  */

#ifndef SERVO_H
#define SERVO_H

#include "main.h"

#define SERVO_MAX_ANGLE 180U

HAL_StatusTypeDef Servo_Start(TIM_HandleTypeDef *htim, uint32_t channel);
void Servo_SetAngle(uint32_t angle);

#endif /* SERVO_H */
