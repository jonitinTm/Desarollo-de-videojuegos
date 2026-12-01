#pragma once


#include "Entity.h"
#include <memory>

class PhysBody;

class Enemy : public Entity
{
public:
	Enemy();
	virtual ~Enemy();

	bool Start();
	bool Update(float dt);
	bool Draw();
	bool CleanUp();

	bool flies = false;			  // si no camina false si vuela true
	std::shared_ptr<Entity> target;  // a quién persigue el volador o el que camina (player)

private:
	PhysBody* pbody = nullptr;	   // el cuerpo en Box2D del enemigo

	float speed = 2.0f;			  //velocidad
	int size = 32;				   // lado del cuadrado, en píxeles
	int direction = 1;			   // hacia donde mira
	float startX = 0.0f;			 // dónde nació
	float patrolDistance = 100.0f;   // hazta donde llega el pathfinding
	float patrolDistanceFlight = 80.0f;
	float sightDistance = 300.0f;	// radio de detección
};