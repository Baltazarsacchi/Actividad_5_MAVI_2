#include "raylib.h"
#include "box2d.h"
#include "Contacto.h"
#include "Objetos.h"
#include "Enemigo.h"
#include "Jugador.h"
#include <vector>

using namespace std;

enum Estado {//Estados del juego
	Espera,
	Colision,
	EnMovimiento

};


int main() {


	int ancho = 800;
	int alto = 600;
	int cantidad_enemigos = 3;
	int tiempo_colision = 0;

	//Inicializacion de la ventana y sonido
	InitWindow(ancho, alto, "Actividad 5");
	InitAudioDevice();

	//Creamos los sonido y cargamos
	vector<Sound> sonidos;

	sonidos.push_back(LoadSound("sonido/centro.mp3"));
	sonidos.push_back(LoadSound("sonido/medio.mp3"));
	sonidos.push_back(LoadSound("sonido/extremo.mp3"));

	//Defino el mundo y contacto
	b2World world(b2Vec2(0.0f, 9.8f));

	Contacto contacto;
	world.SetContactListener(&contacto);

	//Defino y creo los objetos del mundo, enemigos, jugador y un controlador
	Cuerpos control;
	Objetos objeto1, objeto2, base_1,base_2;
	vector<Enemigo*> enemigos;
	Jugador jugador;

	Estado estado = Espera,estado2 = Espera ;

	objeto1.crear_objetos(world, b2Vec2(400.0f, 550.0f), b2Vec2(800.0f, 25.0f), true, RED);//Piso
	objeto2.crear_objetos(world, b2Vec2(775.0f, 250.0f), b2Vec2(25.0f, 600.0f),true, RED);//Pared
	base_1.crear_objetos(world, b2Vec2(10.0f, 400.0f), b2Vec2(50.0f, 600.0f), false, RED);//Objeto para el dardo no caiga
	base_2.crear_objetos(world, b2Vec2(825.0f, 200.0f), b2Vec2(1.0f, 1.0f), false, RED);//Objeto para hacer la conexion con el prysmatic joint
	
	jugador.crear_jugador(world, b2Vec2(10.0f, 500.0f), b2Vec2(25.0f, 15.0f));

	jugador.conexion(world, base_1.Obtener_cuerpo());

	for (int i = 0; i < cantidad_enemigos; i++) {//Creo los enemigos

		float posX = 725.0f, posY = 10.0f + ((i * 50.0f));
		float tamX = 25.0f, tamY = 50.0f;

		Enemigo* enemigo1=new Enemigo();
		Enemigo* enemigo2=new Enemigo();

		enemigo1->crear_enemigo(world, b2Vec2(posX, posY), b2Vec2(tamX, tamY), i, sonidos[i]);
		enemigos.push_back(enemigo1);
		
		if(i!=0) {
			enemigo2->crear_enemigo(world, b2Vec2(posX, 10.0f- (i * 50.0f)), b2Vec2(tamX, tamY), i, sonidos[i]);
			enemigos.push_back(enemigo2);
		}
	}

	for (int i = 0; i < enemigos.size(); i++) {//Los conectos entre si y con la base_2
		if (i == 0) {
			enemigos[i]->joints(world, base_2.obtenerCuerpo(), 1);
		}
		else {
	
			enemigos[i]->joints(world, enemigos[i - 1]->obtenerCuerpo(), 2);
		}
	}

	Enemigo* enemigoGolpeado = nullptr;//Enemigo que golpea primero

	SetTargetFPS(60);

	while (!WindowShouldClose()) {

		world.Step(1.0f / 60.0f, 6, 2);
		
		if (estado == Espera) {//Permite darle un angulo de direccion hasta que se presiona el espacio
			
			jugador.actualizacion();
			if(IsKeyPressed(KEY_SPACE)) {
				estado = EnMovimiento;
			}
		}
		if (estado == EnMovimiento) {//Cheque si el jugador ya colisiono con algun objeto y reinica su posicion. Permitiendo tambien que cambie el estado2
			
			if (jugador.reinicio) {
          
				estado = Espera;
                estado2 = Colision;
				jugador.reiniciarPosicion();
			}
		
		}
		if (estado2 == Colision) {//Cuando estado2 esta en colision lo que hace es mostrar el puntaje obtenido en patalla y el sonido
			
			tiempo_colision += GetFrameTime();
			if (contacto.enemigoGolpeado != nullptr){

				contacto.enemigoGolpeado->dibujar_puntos(tiempo_colision);
				
			}
			if (tiempo_colision > 5.0f) {//Tiempo limite

				estado2 = Espera;
				tiempo_colision = 0;
				contacto.enemigoGolpeado = nullptr;
			}
			
		}
		for (auto& e : enemigos) {//Muve constantemente al enemigo del centro hacia arriba y abajo
			e->actualizacion();
		}

		BeginDrawing();
		ClearBackground(RAYWHITE);
		
		DrawText("Cambiar el angulo con : Up y Down  ", 10, 10, 20, DARKGRAY);

		//Dibuja objetos,enemigos y jugador.

		objeto1.dibujar();
		objeto2.dibujar();

		jugador.dibujar();
		for (auto& a : enemigos) {
			
			a->dibujar();
		}

		EndDrawing();
	}



	return 0;
}