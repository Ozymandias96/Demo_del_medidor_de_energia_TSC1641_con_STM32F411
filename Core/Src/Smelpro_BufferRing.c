/*
 * Smelpro_BufferRing.c
 *
 *  Created on: 17 oct. 2023
 *      Author: BDME
 */

#include "Smelpro_BufferRing.h"


void Smelpro_BufferRing_Init(Smelpro_BufferRing* _handleBuffer, uint16_t _sizeBuffer)
{
	if(_sizeBuffer > MAX_BUFFER_SIZE)
	{
		_sizeBuffer = MAX_BUFFER_SIZE;
	}
	_handleBuffer->first = 0;
	_handleBuffer->next = 0;
	_handleBuffer->sizeBuffer = _sizeBuffer;
	_handleBuffer->dataBuffer = (uint8_t*)malloc(_sizeBuffer);
}
bool Smelpro_BufferRing_IsFull(Smelpro_BufferRing* _handleBuffer)
{
	if (Smelpro_BufferRing_GetNumberOfElements(_handleBuffer) == _handleBuffer->sizeBuffer){
		return true;
	}else{
		return false;
	}
}

bool Smelpro_BufferRing_IsEmpty(Smelpro_BufferRing* _handleBuffer)
{
	if ( _handleBuffer->next == _handleBuffer->first ){
		return true;
	}else{
		return false;
	}
}

uint8_t Smelpro_BufferRing_GetElement(Smelpro_BufferRing* _handleBuffer)
{
	uint8_t theElement = 0;
	if (! Smelpro_BufferRing_IsEmpty(_handleBuffer)){
		theElement =  *(_handleBuffer->dataBuffer + _handleBuffer->first);
		if (_handleBuffer->first != _handleBuffer->sizeBuffer){
			_handleBuffer->first++;
		}else{
			_handleBuffer->first = 0;
		}
	}

	return theElement;// Return 0 always if it is empty, must be checked before
}

uint8_t Smelpro_BufferRing_AddElement(Smelpro_BufferRing* _handleBuffer, uint8_t _data)
{
	if (!Smelpro_BufferRing_IsFull(_handleBuffer)){
		*(_handleBuffer->dataBuffer + _handleBuffer->next) = _data;
		 if (_handleBuffer->next != _handleBuffer->sizeBuffer ){
			 _handleBuffer->next++;
		 }else{
			 _handleBuffer->next = 0;
		 }
		return 1;
	}else{
		return 0;
	}
}

uint8_t Smelpro_BufferRing_GetNumberOfElements(Smelpro_BufferRing* _handleBuffer)
{
	if (_handleBuffer->next >= _handleBuffer->first){
		return (_handleBuffer->next - _handleBuffer->first);
	}else{
		return (_handleBuffer->sizeBuffer - _handleBuffer->next + _handleBuffer->first);
	}
}

void Smelpro_BufferRing_EmptyBuffer(Smelpro_BufferRing* _handleBuffer)
{
	_handleBuffer->next = 0;
	_handleBuffer->first = 0;
}

