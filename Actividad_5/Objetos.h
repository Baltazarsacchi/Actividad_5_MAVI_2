#ifndef OBJETOS_H
#define OBJETOS_H	
#include "box2d.h"
#include "raylib.h"
#include "Cuerpos.h"

class Objetos : public Cuerpos {

private:

	b2Body* cuerpo;
	b2Vec2 posicion;
	b2Vec2 tamano;
	Color color;

public:
	bool estado;

	void crear_objetos(b2World& world, b2Vec2 posicion, b2Vec2 tamano, bool esEstatico, Color col);//Crea los objetos
	b2Body* obtenerCuerpo() { return cuerpo; }//Obtiene el cuerpo del objeto
	void dibujar() override;//Dibuja el objeto en pantalla

	b2Body* Obtener_cuerpo();//Obtiene el cuerpo del objeto


};


#endif 