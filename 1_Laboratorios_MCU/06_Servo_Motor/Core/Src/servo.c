/**
  * @file   servo.c
  * @brief  Controle de um servo motor por PWM
  */

#include "servo.h"

/* Largura do pulso. O timer conta 1 a cada microssegundo */
#define MIN_PULSE_US 500U    /* 0 grau */
#define MAX_PULSE_US 2400U   /* 180 graus */

static TIM_HandleTypeDef *servo_timer;
static uint32_t servo_channel;

/**
  * @brief  Liga o PWM, com o servo em 0 grau.
  * @param  htim: timer configurado para 50 Hz, contando em microssegundos
  * @param  channel: canal do timer ligado ao servo
  * @retval HAL_OK se o PWM ligou
  */
HAL_StatusTypeDef Servo_Start(TIM_HandleTypeDef *htim, uint32_t channel)
{
  servo_timer = htim;
  servo_channel = channel;
  Servo_SetAngle(0);
  return HAL_TIM_PWM_Start(htim, channel);
}

/**
  * @brief  Leva o servo até um ângulo.
  * @param  angle: ângulo em graus, limitado a 180
  * @retval Nenhum
  */
void Servo_SetAngle(uint32_t angle)
{
  if (angle > SERVO_MAX_ANGLE)
  {
    angle = SERVO_MAX_ANGLE;
  }

  uint32_t pulse = MIN_PULSE_US + angle * (MAX_PULSE_US - MIN_PULSE_US) / SERVO_MAX_ANGLE;
  __HAL_TIM_SET_COMPARE(servo_timer, servo_channel, pulse);
}
