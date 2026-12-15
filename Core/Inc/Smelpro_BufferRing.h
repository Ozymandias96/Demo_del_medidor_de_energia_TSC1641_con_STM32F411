/*
 * Smelpro_BufferRing.h
 *
 *  Created on: 17 oct. 2023
 *      Author: BDME
 */

#ifndef INC_SMELPRO_BUFFERRING_H_
#define INC_SMELPRO_BUFFERRING_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> //Aqui esta para estructuras
#include <string.h>
#include <stdbool.h>

#define MAX_BUFFER_SIZE 255

/**
 * Struct data of ring buffer
 */
typedef struct{
	uint8_t* dataBuffer;
	uint16_t sizeBuffer;
	uint8_t next;
	uint8_t first;
} Smelpro_BufferRing;

/**
 * Function declaration
 */
//Initialize a ring buffer
void Smelpro_BufferRing_Init(Smelpro_BufferRing* _handleBuffer, uint16_t _sizeBuffer);
// Check if the buffer it is full
bool Smelpro_BufferRing_IsFull(Smelpro_BufferRing* _handleBuffer);
// Check if the buffer it is empty
bool Smelpro_BufferRing_Empty(Smelpro_BufferRing* _handleBuffer);
// Get the first element from the FIFO queue
uint8_t Smelpro_BufferRing_GetElement(Smelpro_BufferRing* _handleBuffer);
// Add an element to the FIFO queue
uint8_t Smelpro_BufferRing_AddElement(Smelpro_BufferRing* _handleBuffer, uint8_t _data);
// Return the number of Elements that are in the FIFO queue
uint8_t Smelpro_BufferRing_GetNumberOfElements(Smelpro_BufferRing* _handleBuffer);
// Empty ring buffer
void Smelpro_BufferRing_EmptyBuffer(Smelpro_BufferRing* _handleBuffer);


#endif /* INC_SMELPRO_BUFFERRING_H_ */
