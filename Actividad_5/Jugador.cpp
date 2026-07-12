#include "Jugador.h"
#include "raylib.h"
#include "box2d.h"


void Jugador::crear_jugador(b2World& world, b2Vec2 pos, b2Vec2 tam) {//Crea el jugador con sus propiedades y tipo de cuerpo
	
	this->world = &world;

	posicion = pos;
	tamano = tam;
	posicion_inicial = pos;

	puntos = 0;
	
	reinicio = false;
	tipo_cuerpo = JUGADOR;
	b2BodyDef cuerpoDef;
	cuerpoDef.type = b2_dynamicBody;
	cuerpoDef.position.Set(posicion.x / ESCALE, posicion.y / ESCALE);
	cuerpo = world.CreateBody(&cuerpoDef);
	b2PolygonShape cuerpoShape;
	cuerpoShape.SetAsBox((tamano.x / 2.0f) / ESCALE, (tamano.y / 2.0f) / ESCALE);
	b2FixtureDef cuerpoFixture;
	cuerpoFixture.shape = &cuerpoShape;
	cuerpoFixture.density = 1.0f;
	cuerpoFixture.friction = 0.5f;
	cuerpoFixture.restitution = 0.0f;
	cuerpo->CreateFixture(&cuerpoFixture);
	cuerpo->GetUserData().pointer = (uintptr_t)this;

	cuerpo->SetFixedRotation(true);

	joint = nullptr;

}

void Jugador::actualizacion() {//Función para actualizar la posición del jugador


	float angulo = cuerpo->GetAngle();

	if(IsKeyDown(KEY_UP) && angulo > -50.0f * DEG2RAD) {
		angulo -= 5.0f * DEG2RAD;
	}
	if (IsKeyDown(KEY_DOWN) && angulo < -5.0f * DEG2RAD) {
		angulo += 5.0f * DEG2RAD;
	}
	if (IsKeyPressed(KEY_SPACE)) {

		roptura();
		
		float angulo = cuerpo->GetAngle();

		float fuerza = 0.5f; 

		b2Vec2 direccion = b2Vec2(cos(angulo), sin(angulo));

		direccion *= fuerza;

		cuerpo->ApplyLinearImpulse(direccion, cuerpo->GetWorldCenter(), true);
	
	}
	
	cuerpo->SetTransform(cuerpo->GetPosition(), angulo);
}

void Jugador::dibujar() {//Función para dibujar el jugador en la pantalla
	b2Vec2 posJugador = cuerpo->GetPosition();
	float angle = cuerpo->GetAngle();
	float ancho = tamano.x;
	float alto = tamano.y;
	DrawRectanglePro(Rectangle{ posJugador.x * ESCALE, posJugador.y * ESCALE, ancho, alto }, Vector2{ ancho / 2.0f, alto / 2.0f }, angle * RAD2DEG, BLUE);
	
	DrawText(TextFormat("Grado : %.0f", ((angle * RAD2DEG)* -1)), 10, 40, 20, DARKGRAY);
	DrawText(TextFormat("Puntos: %d", puntos), 10, 70, 20, DARKGRAY);

	
}

void Jugador::colision(Cuerpos* otro) {

	if (otro->tipo_cuerpo == DIANA_C) {
		puntos += 100;
		reinicio = true;
	}
	if (otro->tipo_cuerpo == DIANA_M) {
		puntos += 50;
		reinicio = true;
	}
	if (otro->tipo_cuerpo == DIANA_F) {
		puntos += 10;
		reinicio = true;
	}
	if(otro->tipo_cuerpo == PARED){

		puntos -= 10;
		reinicio = true;
	}
}

void Jugador::reiniciarPosicion() {//Funcion para reiniciar la posición del jugador a su posición inicial

	if (!cuerpo) return;
	if (reinicio) {
		float angulo = cuerpo->GetAngle();
		cuerpo->SetTransform(b2Vec2(posicion_inicial.x / ESCALE, posicion_inicial.y / ESCALE), angulo);
		cuerpo->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
		cuerpo->SetAngularVelocity(0.0f);
		if (joint == nullptr) {
			conexion(*world, cuerpo_conexion);

		}
		reinicio = false;
	}
	reinicio = false;
}

void Jugador::conexion(b2World& world, b2Body* cuerpo) {//Funcion para conectar el jugador con los objetos
	
	cuerpo_conexion = cuerpo;
	b2RevoluteJointDef jointDef;

	jointDef.bodyA = this->cuerpo;
	jointDef.bodyB = cuerpo;

	joint = (b2RevoluteJoint*)world.CreateJoint(&jointDef);
}

void Jugador::roptura() {//Funcion para romper la conexion del jugador con los objetos
	if (joint) {
		world->DestroyJoint(joint);
		joint = nullptr;
	}
}