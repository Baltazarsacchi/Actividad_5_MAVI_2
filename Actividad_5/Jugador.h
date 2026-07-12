#ifndef JUGADOR_H
#define JUGADOR_H
#include "box2d.h"
#include "Cuerpos.h"


class Jugador : public Cuerpos {


private:
	b2Body* cuerpo;
	b2Body* cuerpo_conexion;
	b2Vec2 posicion, posicion_inicial;
	b2Vec2 tamano;
	int puntos;
	b2World* world;
	b2RevoluteJoint* joint;

public:

	bool reinicio;

	void crear_jugador(b2World& world, b2Vec2 posicion, b2Vec2 tamano);//Crea el jugador
	b2Body* obtenerCuerpo() { return cuerpo; }//Obtiene el cuerpo del jugador
	void actualizacion() override;//Actualiza la direccion del jugador
	void dibujar() override;//Dibuja el jugador en pantalla

	void conexion(b2World& world,b2Body* cuerpo);//Conecta el jugador con los objetos
	void roptura();//Rompimiento de la conexion del jugador con los objetos


	void colision(Cuerpos* otro) override;//Detecta colisiones con los enemigos
	void reiniciarPosicion();//Reinicia la posicion del jugador al inicio del juego
	


};



#endif // JUGADOR_H
