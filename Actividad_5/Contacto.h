#ifndef CONTACTO_H
#define CONTACTO_H
#include "box2d.h"
#include "Enemigo.h"

class Contacto : public b2ContactListener {
public:

    Enemigo* enemigoGolpeado = nullptr;
    void BeginContact(b2Contact* contacto) override;//Deteccion de contactos
};



#endif // !CONTACTO_H