#pragma once

#include "Entity.h"
#include <SDL3/SDL.h>
#include <box2d/box2d.h>
#include <string>
#include <set>
#include "Animation.h"





//Creamos lo que vamos a usar
struct SDL_Texture;
class Enemy;

//Creamos un enum para diferenciar los tipos de enemigos que tenemos

enum class EnemyKind 
{

GROUND, 
FLYING

};




class Enemy : public Entity
{
public:

	Enemy();

	virtual ~Enemy();
	// Lo que hereda y sobre escribiremos de la clase entity 
	bool Awake();

	bool Start();

	bool Update(float dt);

	bool Draw();

	bool CleanUp();



	//N Basicamente es para detectar si esta colisionando con algo el jugador
	// L08: TODO 6: Define OnCollision function for the player.
	void OnCollision(PhysBody* physA, PhysBody* physB);
	void OnCollisionEnd(PhysBody* physA, PhysBody* physB);


	void Die();
	bool IsDead() const { return dead; }



public:



	//Le decimos de que tipo es 
	EnemyKind Kind = EnemyKind::GROUND;
	//Puntero que usaremos para que detecte el daño
	Player* target = nullptr;

	//Hazta donde detecta
	float patrolRange = 150.0f;





	//Guardar/Cargar partida
	bool SaveState(const char* path);
	bool LoadState(const char* path);




Private:


	//Dependiendo de que tipo sea hace una cosa o otra
	void UpdateGround (float dt);
	void UpdateFlying (float dt);

	void HandlePlayerContact();


Private:
	//creamos la textura
	SDL_Texture* texture = nullptr;

	AnimationSet anims;
	PhysBody* pbody = nullptr;

	int texW = 32, texH = 32;
	int colW = 32, colH = 32;

	//Caracteristicas de los enemigos de movimiento


	float speed = 1.5f;
	int dir = 1;
	int facing = 1;
	bool facesLeft = false;
	float spawnX = 0.0f, spawnY = 0.0f;


	//Deteccion de choque
	float stuckTime = 0.0f;
	float turnCooldown = 0.0f;


	//Buelo del enemigo, en forma de seno
	float flyTime = 0.0f;
	float amplitude = 20.0f;
	float frequency = 2.0f

//Impulso del player tras saltar enemigo y si lo tocamos
	float bounceSpeed = 5.0f;
	bool touchingPlayer = flase;


	bool death = flase;
	float deathTimer = 0.0f;
	float deathDuration = 0.05f;






};