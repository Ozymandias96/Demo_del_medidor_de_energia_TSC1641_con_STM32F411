/*
 * Smelpro_Serial.h
 *
 *  Created on: 17 oct. 2023
 *      Author: BDME
 */

#ifndef INC_SMELPRO_SERIAL_H_
#define INC_SMELPRO_SERIAL_H_

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "stm32f4xx_hal.h"
#include "Smelpro_BufferRing.h"

#define MAX_PORT_UART 5 //Numero maximo de puertos seriales que se van a usar

/**
 * Struct of handle serial
 */
typedef struct{
	Smelpro_BufferRing *bufferRingStruct;
	UART_HandleTypeDef *portUART;
	uint16_t lenDataUart;
} Smelpro_Serial;

/**
 * Function declaration
 */

void Smelpro_Serial_WriteByte(Smelpro_Serial* _handleUART, uint8_t _dato);
void Smelpro_Serial_TransmitText(Smelpro_Serial* _handleUART, char* _text);
void Smelpro_Serial_TransmitTextLn(Smelpro_Serial* _handleUART, char* _text);
void Smelpro_Serial_TransmitTextTimeout(Smelpro_Serial* _handleUART, char* _text, uint16_t _timeout);
void Smelpro_Serial_TransmitTextLnTimeout(Smelpro_Serial* _handleUART, char* _text, uint32_t _timeout);
int16_t Smelpro_Serial_ReceiveText(Smelpro_Serial* _handleUART, char* _data, uint32_t _timeout); //timeout milisegundos
void Smelpro_Serial_InitReceiveBuffer(Smelpro_Serial* _handleUART, UART_HandleTypeDef *_portUART, uint16_t _sizeBuffer);
void Smelpro_Serial_AbortReceiveBuffer(Smelpro_Serial* _handleUART);
int16_t Smelpro_Serial_AvailableBuffer(Smelpro_Serial* _handleUART);
uint8_t Smelpro_Serial_ReadBuffer(Smelpro_Serial* _handleUART);
void Smelpro_Serial_EmptyBuffer(Smelpro_Serial* _handleUART);

#endif /* INC_SMELPRO_SERIAL_H_ */
