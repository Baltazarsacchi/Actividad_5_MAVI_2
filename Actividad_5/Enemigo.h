#ifndef ENEMIGO_H
#define ENEMIGO_H
#include "box2d.h"
#include "raylib.h"
#include "Cuerpos.h"



class Enemigo : public Cuerpos {//Clase enemigo

private:
	
	b2Body* cuerpo;
	
	b2Vec2 pos,pos_inicial;
	b2Vec2 tam;
	
	b2PrismaticJoint* joint;
	
	Color color;
	Sound sonido;
	
	bool colisionando,ruido;
	
	float tiempo;
	int tipo_joint;

public:

	void crear_enemigo(b2World& world, b2Vec2 posicion, b2Vec2 tamano,int id, Sound son);//Crea enemigos
	void actualizacion() override;//Actualiza la direccion del enemigo
	void dibujar() override;//Dibuja el enemigo en pantalla
	void dibujar_puntos(float deltaTime);//Dibuja los puntos del enemigo en pantalla
	
	void colision(Cuerpos* otro) override;//Detecta colisiones con el jugador
	
	void joints(b2World& world, b2Body* cuerpo1, float longitud);//Crea joints para el enemigo

	void sonidos();//Reproduce el sonido del enemigo

	b2Body* obtenerCuerpo() { return cuerpo; }//Obtiene el cuerpo del enemigo

};


#endif // ENEMIGO_H