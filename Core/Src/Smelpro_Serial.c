/*
 * Smelpro_Serial.c
 *
 *  Created on: 17 oct. 2023
 *      Author: BDME
 */
#include "Smelpro_Serial.h"


Smelpro_Serial *handleUARTList[MAX_PORT_UART];
static uint8_t contHandle = 0;
bool flagRecIntEnd;
uint8_t charRec;
char *dataRec;
uint16_t lengDataRec, amountRec;

/**
 * Function to send byte for serial port
 * @param _portUART Serial port to send
 * @param _dato     Byte to send
 */
void Smelpro_Serial_WriteByte(Smelpro_Serial* _handleUART, uint8_t _dato)
{
	HAL_UART_Transmit(_handleUART->portUART, (const uint8_t*)&_dato, 1, 0xFFFF);
}

/**
 * Function to send text through the serial port
 * @param _portUART Serial port to send
 * @param _text     Text to send
 */
void Smelpro_Serial_TransmitText(Smelpro_Serial* _handleUART, char* _text)
{
	Smelpro_Serial_TransmitTextTimeout(_handleUART, _text, 0xFFFF);
}

/**
 * Function to send text through the serial port with \r\n
 * @param _portUART Serial port to send
 * @param _text     Text to send
 */
void Smelpro_Serial_TransmitTextLn(Smelpro_Serial* _handleUART, char* _text)
{
	Smelpro_Serial_TransmitTextTimeout(_handleUART, _text, 0xFFFF);
	Smelpro_Serial_TransmitTextTimeout(_handleUART, "\r\n", 100);
}

/**
 * Function to send text through the serial port with timeout
 * @param _portUART Serial port to send
 * @param _text     Text to send
 * @param _timeout  Timeout to send
 */
void Smelpro_Serial_TransmitTextTimeout(Smelpro_Serial* _handleUART, char* _text, uint16_t _timeout)
{
	HAL_UART_Transmit(_handleUART->portUART, (const uint8_t*)_text, strlen(_text), _timeout);
}

/**
 * Function to send text with new line and carriage return through the serial port with timeout
 * @param _portUART Serial port to send
 * @param _text    	Text to send
 * @param _timeout 	Timeout to send
 */
void Smelpro_Serial_TransmitTextLnTimeout(Smelpro_Serial* _handleUART, char* _text, uint32_t _timeout)
{
	Smelpro_Serial_TransmitTextTimeout(_handleUART, _text, _timeout);
	Smelpro_Serial_TransmitTextTimeout(_handleUART, "\r\n", _timeout);
}

/**
 * Function to receive data through the serial port
 * @param  _portUART Serial port to receive
 * @param  _data     Pointer of data received
 * @param  _timeout  Timeout of data received
 * @return           Size of data received
 */
int16_t Smelpro_Serial_ReceiveText(Smelpro_Serial* _handleUART, char* _data, uint32_t _timeout)
{
//	portUARTcurrent = _portUART;
	dataRec = _data;
	lengDataRec = 0;
	flagRecIntEnd = false;
//	HAL_UART_Receive_IT(portUARTcurrent, &charRec, 1);
	uint32_t initMillis = HAL_GetTick();
	while((HAL_GetTick() - initMillis) < _timeout)
	{
		if(flagRecIntEnd) break;
	}
//	HAL_UART_AbortReceive_IT(portUARTcurrent);
	dataRec[lengDataRec] = '\0'; //Puntero nulo al final
	return lengDataRec;
}

/**
 * Function to initialize receive buffer
 * @param _handleUART Pointer of handle Smelpro serial
 * @param _portUART   Pointer of handle of serial port
 * @param _sizeBuffer Size of receive buffer
 */
void Smelpro_Serial_InitReceiveBuffer(Smelpro_Serial* _handleUART, UART_HandleTypeDef *_portUART, uint16_t _sizeBuffer)
{
	handleUARTList[contHandle] = _handleUART;
	handleUARTList[contHandle]->portUART = _portUART;
	handleUARTList[contHandle]->bufferRingStruct = (Smelpro_BufferRing*)malloc(sizeof(Smelpro_BufferRing));
	Smelpro_BufferRing_Init(handleUARTList[contHandle]->bufferRingStruct,  _sizeBuffer);
	HAL_UART_Receive_IT(handleUARTList[contHandle]->portUART, &charRec, 1);
	contHandle++;
	if(contHandle > MAX_PORT_UART)
	{
		contHandle = MAX_PORT_UART;
	}
}

/**
 * Function to abort receive buffer
 * @param _handleUART Pointer of handle Smelpro serial
 */
void Smelpro_Serial_AbortReceiveBuffer(Smelpro_Serial* _handleUART)
{
	HAL_UART_AbortReceive_IT(_handleUART->portUART);
}

/**
 * Function to available data of buffer
 * @param  _handleUART Pointer of handle Smelpro serial
 * @return             Number of data in receive buffer
 */
int16_t Smelpro_Serial_AvailableBuffer(Smelpro_Serial* _handleUART)
{
	return (int16_t)Smelpro_BufferRing_GetNumberOfElements(_handleUART->bufferRingStruct);
}

/**
 * Function to read a byte of receive buffer
 * @param  _handleUART Pointer of handle Smelpro serial
 * @return             Byte in receive buffer
 */
uint8_t Smelpro_Serial_ReadBuffer(Smelpro_Serial* _handleUART)
{
	return Smelpro_BufferRing_GetElement(_handleUART->bufferRingStruct);
}

/**
 * Function to empty receive buffer
 * @param _handleUART Pointer of handle Smelpro serial
 */
void Smelpro_Serial_EmptyBuffer(Smelpro_Serial* _handleUART)
{
	Smelpro_BufferRing_EmptyBuffer(_handleUART->bufferRingStruct);
}

/**
 * Function callback for serial receive
 * @param huart Pointer of serial port
 */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	for(uint16_t i = 0; i<contHandle; i++)
	{
		if(handleUARTList[i]->portUART == huart)
		{
//			UART_Write_byte(handleUARTList[i]->portUART, charRec);
			Smelpro_BufferRing_AddElement(handleUARTList[i]->bufferRingStruct, charRec);
			HAL_UART_Receive_IT(handleUARTList[i]->portUART, &charRec, 1);
		}
	}
}

