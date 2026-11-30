#pragma once

#include "Entity.h"
#include <SDL3/SDL.h>
#include <box2d/box2d.h>

#include <string>
#include <set>


#include "Animation.h"
struct SDL_Texture;

class Player : public Entity
{
public:

	Player();

	virtual ~Player();

	bool Awake();

	bool Start();

	bool Update(float dt);

	bool Draw();

	bool CleanUp();



	//N Basicamente es para detectar si esta colisionando con algo el jugador
	// L08: TODO 6: Define OnCollision function for the player.
	void OnCollision(PhysBody* physA, PhysBody* physB);
	void OnCollisionEnd(PhysBody* physA, PhysBody* physB);
	float jumpSpeed = 6.5f;
	//Spawn
	void SetSpawnPoint(Vector2D p);

public:

	// Declare player parameters
	float speed = 5.0f;
	SDL_Texture* texture;
	//pathfinding, cuando este hecho
	Pathfinding* path;



	int texW, texH;

	//Guardar/Cargar partida
	bool SaveState(const char* path);
	bool LoadState(const char* path);














};