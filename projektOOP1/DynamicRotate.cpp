/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "DynamicRotate.h"
void DynamicRotate::update(float time)
{
	angle = time * speed;
}