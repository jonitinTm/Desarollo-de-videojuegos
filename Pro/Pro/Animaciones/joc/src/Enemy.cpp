#include "Enemy.h"
#include "Engine.h"
#include "Render.h"
#include "Physics.h"
#include "Log.h"
#include <cmath>

Enemy::Enemy() : Entity(EntityType::ENEMY)
{
	name = "enemy";
}
Enemy:: ~Enemy(){}

bool Enemy::Start()
{

//Le asignamos donde queremos que aparezca le apuntamos
	startX = position.getX();


	//Al cuerpo creado le assignamos una colision y gravedad
	pbody = Engine::GetInstance().physics->CreateCircle((int)position.getX(), (int)position.getY(), size / 2, bodyType::DYNAMIC);


	//Si toca algo nos avisa

	pbody->listener = this;
	//Si algo toca a esta etiqueta se sabra que es de enemigo
	pbody->ctype = ColliderType::ENEMY;

	//En el caso de que vuele

	if (flies)
	{
		//No tiene gravedad,se la quitamos, que sino no vuela xd
		b2Body_SetGravityScale(pbody->body, 0.0f);


	}



	return true;
}


bool Enemy::Update(float dt)
{
	//Vamos a hacer que se mueva
	//Le creamos la velocidad y le damos movimiento
	b2Vec2 velocity = Engine::GetInstance().physics->GetLinearVelocity(pbody);


	//Si no vuela
	//startX donde nace
	if (!flies)
	{
		if (position.getX() > startX + patrolDistance) direction = -1;
		if (position.getX() < startX - patrolDistance) direction = 1;
		//speed velocidad con la que se mueve cuanto pixeles abanza
		velocity.x = speed * direction;
	}
	//caso de que vuele
	else
	{
		bool seesPlayer = false;

		if (target != nullptr)//Si no hay nadie en su rango
		{




				//creamos unas variables, que hacen que si esta cerca el jugador se hacerque
				float direx = target->position.getX() - position.getX();
				float direy = target->position.getY() - position.getY();
				//calculamos la diagonal, de como ira
				float distance = sqrtf(direx * direx + direy * direy);





			//Si esta  dentro del rango
			if (distance < sightDistance && distance > 2.0f)
			{
				seesPlayer = true;
				startX = position.getX();//hacemos el ancla
				velocity.x = direx / distance * speed;
				velocity.y = direy / distance * speed;
			}

		}

		if (!seesPlayer)
		{
			if (position.getX() > startX + patrolDistance) direction = -1;
			if (position.getX() < startX - patrolDistance) direction = 1;
			velocity.x = speed * direction;
			velocity.y = 0.0f;

		}
	}






	//la velocidad o frequencia a la que se acctualiza
	Engine::GetInstance().physics->SetLinearVelocity(pbody, velocity);




	//guardamos movimiento
	int x, y;
	pbody->GetPosition(x, y);
	position.setX((float)x);
	position.setY((float)y);


	return true;
}


//Logica para dibujar un rectangulo como enemigo
bool Enemy::Draw()
{
	//coger punto entre medio
	SDL_Rect rect = { (int)position.getX() - size / 2, (int)position.getY() - size / 2,
		size,size };

	if (flies)
		Engine::GetInstance().render->DrawRectangle(rect, 160, 90, 255, 255);

	else
		Engine::GetInstance().render->DrawRectangle(rect, 255, 120, 40, 255);

	return true;
}


bool Enemy::CleanUp()
{
	//Eliminamos el enemigo
	if (pbody != nullptr)
	{

		pbody->listener = nullptr;
		Engine::GetInstance().physics->DeletePhysBody(pbody);
		pbody = nullptr;
	}


	return true;
}


