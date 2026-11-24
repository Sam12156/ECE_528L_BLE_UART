/**
 * @file main.c
 *
 * @brief Main source code for the BLE_UART program.
 *
 * This file contains the main entry point for the BLE_UART program,
 * which is used to demonstrate the BLE_UART driver.
 *
 * It interfaces with the Adafruit Bluefruit LE UART Friend Bluetooth Low Energy (BLE) module, which uses the UART communication protocol.
 *  - Product Link: https://www.adafruit.com/product/2479
 *
 * @note For more information regarding the Enhanced Universal Serial Communication Interface (eUSCI),
 * refer to the MSP432Pxx Microcontrollers Technical Reference Manual
 *
 * @author
 *
 */

#include <stdint.h>
#include <math.h>
#include "msp.h"

#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/BLE_UART.h"

// Initialize constant PWM duty cycle values for the motors
#define PWM_NOMINAL 3000

// 30% duty cycle (period constant = 15000)
#define PWM_30_PERCENT 4500

void Process_BLE_UART_Data(char BLE_UART_Buffer[])
{
    if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED GREEN"))
    {
        LED2_Output(RGB_LED_GREEN);
    }

    else if (Check_BLE_UART_Data(BLE_UART_Buffer, "RGB LED OFF"))
    {
        LED2_Output(RGB_LED_OFF);
    }

    else
    {
        printf("BLE UART Command Not Found\n");
    }
}

void Decode_Controller_Packet(char BLE_UART_Buffer[])
{

    if (BLE_UART_Buffer[0] != '!' || BLE_UART_Buffer[1] != 'B')
    {
        return;
    }

    char button = BLE_UART_Buffer[2];
    char state  = BLE_UART_Buffer[3];

    if (state == '0')
    {
        Motor_Stop();
    }
    else if (state == '1')
    {
        switch (button)
        {
            case '5': Motor_Forward(PWM_30_PERCENT, PWM_30_PERCENT);  break;  // Up
            case '6': Motor_Backward(PWM_30_PERCENT, PWM_30_PERCENT); break;  // Down
            case '7': Motor_Left(PWM_30_PERCENT, PWM_30_PERCENT);     break;  // Rotate Left
            case '8': Motor_Right(PWM_30_PERCENT, PWM_30_PERCENT);    break;  // Rotate Right
            default:  break;
        }
    }
}

int main(void)
{
    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize the RGB LED on the MSP432 microcontroller
    LED2_Init();

    // Initialize the EUSCI_A0_UART module
    EUSCI_A0_UART_Init_Printf();

    // Initialize the Adafruit Bluefruit LE UART Friend module
    BLE_UART_Init();

    // Initialize the DC motors
    Motor_Init();

    PMOD_SWT_Init();

    // Initialize a buffer that will be used to receive command string from the BLE module
    char BLE_UART_Buffer[BLE_UART_BUFFER_SIZE] = {0};

    // Enable the interrupts used by the modules
    EnableInterrupts();

    // Provide a short delay after initialization and reset the BLE module
    Clock_Delay1ms(1000);
    BLE_UART_Reset();

    // Send a message to the BLE module to check if the connection is stable
    BLE_UART_OutString("BLE UART Active\r\n");
    Clock_Delay1ms(1000);


    while(1)
    {
//        int string_size = BLE_UART_InString(BLE_UART_Buffer, BLE_UART_BUFFER_SIZE);
//
//        printf("BLE UART Data: ");
//
//        for (int i = 0; i < string_size; i++)
//        {
//            printf("%c", BLE_UART_Buffer[i]);
//        }
//
//        printf("\n");
//
//        Process_BLE_UART_Data(BLE_UART_Buffer);

/////////////////////////////////////////////////////////
//        uint8_t test_bytes[4] = {0xAA, 0x55, 0xFF, 0x00};
//
//        int A = 100;
//        int B = 500;
//
//        while (1)
//        {
//            for (int i = 0; i < A; i++)
//            {
//                BLE_UART_OutChar(test_bytes[0]);
//                Clock_Delay1ms(100);
//            }
//            Clock_Delay1ms(B);
//
//            for (int i = 0; i < A; i++)
//            {
//                BLE_UART_OutChar(test_bytes[1]);
//                Clock_Delay1ms(100);
//            }
//            Clock_Delay1ms(B);
//
//            for (int i = 0; i < A; i++)
//            {
//                BLE_UART_OutChar(test_bytes[2]);
//                Clock_Delay1ms(100);
//            }
//            Clock_Delay1ms(B);
//
//            for (int i = 0; i < A; i++)
//            {
//                BLE_UART_OutChar(test_bytes[3]);
//                Clock_Delay1ms(100);
//            }
//            Clock_Delay1ms(B);
//        }
//////////////////////////////////////////////////////////

//        uint8_t switch_status = Get_PMOD_SWT_Status();
//        Uart_trans_swt(switch_status);
//        Clock_Delay1ms(100);
//////////////////////////////////////////////////////////
//
        BLE_UART_InPacket(BLE_UART_Buffer);
        printf("Button: %c  State: %c\n", BLE_UART_Buffer[2], BLE_UART_Buffer[3]);  // debug
        Decode_Controller_Packet(BLE_UART_Buffer);



    }
}
