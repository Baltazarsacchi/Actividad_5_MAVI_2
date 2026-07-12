#ifndef CUERPOS_H
#define CUERPOS_H
#include "box2d.h"


enum Tipos{//Tipos de cuerpos

	JUGADOR,
	DIANA_C,
	DIANA_M,
	DIANA_F,
	PARED,
	PISO

};
const float ESCALE = 100.0f;//Escala de 100 px = 1 Metro

class Cuerpos {//Clase padre de todas las clases

public:

	b2Body* cuerpo;
	Tipos tipo_cuerpo;

	Cuerpos() : cuerpo(nullptr), tipo_cuerpo(JUGADOR) {};
	virtual ~Cuerpos() {};
	virtual void actualizacion() {};
	virtual void dibujar() {};
	virtual void colision(Cuerpos* otro) {}

};

#endif 