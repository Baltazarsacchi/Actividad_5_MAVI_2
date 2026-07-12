#include "Objetos.h"
#include "raylib.h"
#include "box2d.h"
#include "Cuerpos.h"

void Objetos::crear_objetos(b2World& world, b2Vec2 pos, b2Vec2 tam, bool esPared, Color col) {//Definición de la función para crear objetos en el mundo Box2D

	posicion = pos;
	color = col;
	tamano = tam;

	tipo_cuerpo = esPared ? PARED : PISO;

	b2BodyDef cuerpoDef;
	cuerpoDef.type = b2_staticBody;
	cuerpoDef.position.Set(posicion.x / ESCALE, posicion.y / ESCALE);
	cuerpo = world.CreateBody(&cuerpoDef);

	b2PolygonShape cuerpoShape;
	cuerpoShape.SetAsBox((tamano.x / 2.0f) / ESCALE, (tamano.y / 2.0f) / ESCALE);

	b2FixtureDef cuerpoFixture;
	cuerpoFixture.shape = &cuerpoShape;
	cuerpoFixture.density = 0.8f;
	cuerpoFixture.friction = 0.5f;
	cuerpoFixture.restitution = 0.0f;
	cuerpo->CreateFixture(&cuerpoFixture);
	cuerpo->GetUserData().pointer = (uintptr_t)this;

}

void Objetos::dibujar() {//Función para dibujar los objetos en la pantalla utilizando Raylib

	b2Vec2 posJugador = cuerpo->GetPosition();
	float angle = cuerpo->GetAngle();
	float ancho = tamano.x;
	float alto = tamano.y;

	DrawRectanglePro(Rectangle{ posJugador.x * ESCALE, posJugador.y * ESCALE, ancho, alto }, Vector2{ ancho / 2.0f, alto / 2.0f }, angle * RAD2DEG, color);

}

b2Body* Objetos::Obtener_cuerpo() {

	return cuerpo;
}