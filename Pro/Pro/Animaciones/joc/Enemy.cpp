#include "Enemy.h"
#include "Player.h"
#include "Engine.h"
#include "Textures.h"
#include "Render.h"
#include "Physics.h"
#include "Map.h"
#include "Log.h"

#include <cmath>
#include <algorithm>
#include <unordered_map>

Enemy::Enemy() : Entity(EntityType::ENEMY)
{
	name = "Enemy";
}

Enemy::~Enemy()
{
}

bool Enemy::Awake()
{
	return true;
}

bool Enemy::CleanUp()
{
	LOG("Cleanup enemy");

	if (pbody != nullptr)
	{
		pbody->listener = nullptr;
		Engine::GetInstance().physics->DeletePhysBody(pbody);
		pbody = nullptr;
	}

	if (texture != nullptr)
	{
		Engine::GetInstance().textures->UnLoad(texture);
		texture = nullptr;
	}

	return true;
}


bool Enemy::Start()
{

	//Le pasamos todos los valores del xtml, config

	const char* path = parameters.child("texture").attribute("path").as_string();
	//variable = (condición) ? valor_si_es_cierto : valor_si_es_falso;
	texture = (path[0] != '\0') ? Engine::GetInstance().textures->Load(path) : nullptr;

	texW = parameters.child("frame").attriibute("width").as_int(32);
	texH = parameters.child("frame").attribute("height").as_int(32);
	facesLeft = parameters.child("frame").attribute("facesLeft").as_bool(false);

	colW = parameters.child("collider").attribute("width").as_int(texW);
	colH = parameters.child("collider").attribute("height").as_int(texH);
	if (colH < colW) colH = colW;

	speed = parameters.child("movement").attribute("speed").as_float(speed);
	bounceSpeed = parameters.child("stomp").attribute("bounce").as_float(bounceSpeed);
	amplitude = parameters.child("fly").attribute("amplitude").as_float(amplitude);
	frequency = parameters.child("fly").attribute("frequency").as_float(frequency);











}