#include "Enemigo.h"
#include "raylib.h"
#include "box2d.h"

void Enemigo::crear_enemigo(b2World& mundo, b2Vec2 posicion, b2Vec2 tamano, int id,Sound son) {//Crea enemigos con sus propiedades y tipo de cuerpo

	pos = posicion;
	pos_inicial = posicion;
	tam = tamano;

	sonido = son;


	colisionando = false;
	ruido = false;
	tiempo = 0;

	if (id == 0) {
		tipo_cuerpo = DIANA_C;
		color = { 239, 191, 4, 225 };
	}
	else if (id == 1) {
		tipo_cuerpo = DIANA_M;
		color = { 0, 100, 0, 225 };
	}
	else if (id == 2) {
		tipo_cuerpo = DIANA_F;
		color = { 139, 0, 0, 225 };
	}


	b2BodyDef cuerpoDef;
	cuerpoDef.type = b2_dynamicBody;
	cuerpoDef.position.Set(posicion.x / ESCALE, posicion.y / ESCALE);

	cuerpo = mundo.CreateBody(&cuerpoDef);

	b2PolygonShape cuerpoShape;
	cuerpoShape.SetAsBox((tam.x /2.0f) / ESCALE, (tam.y /2.0f) / ESCALE);

	b2FixtureDef cuerpoFix;
	cuerpoFix.shape = &cuerpoShape;
	cuerpoFix.density = 0.2;
	cuerpoFix.friction = 0.5f;
	cuerpoFix.restitution = 0.0f;
	cuerpoFix.isSensor = false;

	cuerpo->CreateFixture(&cuerpoFix);
	cuerpo->SetFixedRotation(true);
	cuerpo->GetUserData().pointer = (uintptr_t)this;
	cuerpo->SetLinearVelocity(b2Vec2(-0.0f, 0.0f));

}

void Enemigo::actualizacion() {//Actualiza la direccion del enemigo si llega a los limites de la pantalla y si el joint es prismatico
	if (joint == nullptr || tipo_joint != 1) { return; }

	float pos_cuerpo = joint->GetJointTranslation();
	float upper = joint->GetUpperLimit();
	float lower = joint->GetLowerLimit();

	if (pos_cuerpo >= upper - 0.1f) {
		joint->SetMotorSpeed(-1.0f);
	}
	if (pos_cuerpo <= lower + 0.1f) {
		joint->SetMotorSpeed(1.0f);
	}
}

void Enemigo::joints(b2World& world, b2Body* cuerpo1, float tipo) {//Crea joints para el enemigo
	
	if (tipo == 1) {//Crea un joint prismatico para el enemigo
		b2PrismaticJointDef prismaticDef;
		prismaticDef.Initialize(cuerpo, cuerpo1, cuerpo->GetWorldCenter(), b2Vec2(0.0f, 1.0f));
		prismaticDef.enableLimit = true;
		prismaticDef.lowerTranslation = -3.50f;
		prismaticDef.upperTranslation = 0.0f; 

		prismaticDef.enableMotor = true;
		prismaticDef.motorSpeed = -1.0f;   
		prismaticDef.maxMotorForce = 1000000.0f; 

		joint = (b2PrismaticJoint*)world.CreateJoint(&prismaticDef);

		tipo_joint = 1;
	}
	else if (tipo == 2) {//Crea un joint weld para el enemigo
		
		b2WeldJointDef weldDef;
		weldDef.Initialize(cuerpo1, cuerpo,cuerpo->GetWorldCenter() );

		world.CreateJoint(&weldDef);
		
		tipo_joint = 2;
	}


}

void Enemigo::dibujar() {//Dibuja el enemigo en pantalla 
	b2Vec2 pos_enemigo = cuerpo->GetPosition();
	float angle = cuerpo->GetAngle();
	float ancho = tam.x;
	float alto = tam.y;
	DrawRectanglePro(Rectangle{ pos_enemigo.x * ESCALE, pos_enemigo.y * ESCALE, ancho, alto }, Vector2{ ancho / 2.0f, alto / 2.0f }, angle * RAD2DEG, color);

}

void Enemigo::colision(Cuerpos* otro) {
	
	if (otro->tipo_cuerpo == JUGADOR) {//Se muestra el puntaje correspondiente a cada tipo de enemigo al colisionar con el jugador
		
		colisionando = true;
		ruido = true;
		
	}
}

void Enemigo::dibujar_puntos(float deltaTime) {//Dibuja el puntaje correspondiente al tipo de enemigo al colisionar con el jugador
	


	if (colisionando) {

		if (ruido) { PlaySound(sonido); ruido = false; }//Suena el sonido

		b2Vec2 pos_enemigo = cuerpo->GetPosition();
		
		tiempo += deltaTime;

		if (tiempo < 10.0f) { // duración del dibujo en pantalla

			const char* texto = "Puntos ";

			if (tipo_cuerpo == DIANA_C) texto = "+100";
			else if (tipo_cuerpo == DIANA_M) texto = "+50";
			else if (tipo_cuerpo == DIANA_F) texto = "+10";

			DrawText(texto,200, 50, 40, color);
		
		}
		else {
			
			tiempo = 0;
			colisionando = false;
			PlaySound(sonido);
		}

		
		
	}


}
