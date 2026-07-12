#include "Contacto.h"
#include "box2d.h"
#include "Cuerpos.h"
#include "Enemigo.h"
#include <iostream>

void Contacto::BeginContact(b2Contact* contacto) {//Deteccion de contactos

	Cuerpos* a = (Cuerpos*)contacto->GetFixtureA()->GetBody()->GetUserData().pointer;
	Cuerpos* b = (Cuerpos*)contacto->GetFixtureB()->GetBody()->GetUserData().pointer;

	if (!a || !b) { return; }

	Cuerpos* cuerpo_1 = reinterpret_cast<Cuerpos*>(a);
	Cuerpos* cuerpo_2 = reinterpret_cast<Cuerpos*>(b);

	if (!cuerpo_1 || !cuerpo_2) return;

	cuerpo_1->colision(cuerpo_2);
	cuerpo_2->colision(cuerpo_1);


	if (a->tipo_cuerpo == JUGADOR){//Detecta y guarda la informacion del primer Enemigo que golpea
		enemigoGolpeado = dynamic_cast<Enemigo*>(b);
	}

	else if (b->tipo_cuerpo == JUGADOR){
		enemigoGolpeado = dynamic_cast<Enemigo*>(a);
	}
}