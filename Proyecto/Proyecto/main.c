/*
 * =====================================================
 *                PROYECTO CARRITO
 *                  SOLO MODO MANUAL
 * =====================================================
 */

#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "ADC_lib.h"
#include "PWM_lib.h"
#include "TIMER_lib.h"

//======================================================
//                  GPIO INIT
//======================================================

void GPIO_Init(void)
{
    // ==========================================
    // DIRECCIÓN MOTORES
    // D4 -> IN1
    // D7 -> IN2
    // ==========================================

    DDRD |= (1 << DDD4);
    DDRD |= (1 << DDD7);

    // ==========================================
    // FAROS
    // D11
    // ==========================================

    DDRB |= (1 << DDB3);

    // ==========================================
    // LED VERDE MODO MANUAL
    // D12
    // ==========================================

    DDRB |= (1 << DDB4);

    // Encender LED verde
    PORTB |= (1 << PORTB4);
}

//======================================================
//                      MAIN
//======================================================

int main(void)
{
    GPIO_Init();

    ADC_Init();

    PWM_Init();

    Timer_Tempo_Init();

    sei();

    // ==========================================
    // POSICIONES INICIALES
    // ==========================================

    Set_Servo_Direccion(3250);

    Set_Servo_Puerta(1500);

    while (1)
    {
        // ======================================
        // VARIABLES ADC
        // ======================================

        uint8_t joy_direccion;
        uint8_t joy_movimiento;
        uint8_t joy_puerta;
        uint8_t pot_velocidad;

        joy_direccion  = ADC_Read(0); // A0
        joy_movimiento = ADC_Read(1); // A1
        joy_puerta     = ADC_Read(2); // A2
        pot_velocidad  = ADC_Read(3); // A3

        // ======================================
        // SERVO DIRECCIÓN
        // ======================================

        uint16_t pulso_direccion;

        pulso_direccion =
        2000 + ((uint32_t)joy_direccion * 2500UL / 255UL);

        Set_Servo_Direccion(pulso_direccion);

        // ======================================
        // MOVIMIENTO
        // ======================================

        // ADELANTE
        if (joy_movimiento > 140)
        {
            PORTD |=  (1 << PORTD7);
            PORTD &= ~(1 << PORTD4);

            Set_Motor_Velocidad(
                pot_velocidad,
                pot_velocidad
            );
        }

        // REVERSA
        else if (joy_movimiento < 110)
        {
            PORTD &= ~(1 << PORTD7);
            PORTD |=  (1 << PORTD4);

            Set_Motor_Velocidad(
                pot_velocidad,
                pot_velocidad
            );
        }

        // STOP
        else
        {
            Set_Motor_Velocidad(0,0);
        }

        // ======================================
        // PUERTA + FAROS
        // ======================================

        // ABRIR
        if (joy_puerta > 140)
        {
            Set_Servo_Puerta(3000);

            // Encender faros
            PORTB |= (1 << PORTB3);
        }

        // CERRAR
        else if (joy_puerta < 110)
        {
            Set_Servo_Puerta(1500);

            // Apagar faros
            PORTB &= ~(1 << PORTB3);
        }

        _delay_ms(10);
    }

    return 0;
}