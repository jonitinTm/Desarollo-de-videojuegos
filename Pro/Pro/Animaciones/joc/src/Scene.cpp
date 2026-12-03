#include "Engine.h"
#include "Input.h"
#include "Audio.h"
#include "Render.h"
#include "Scene.h"
#include "Log.h"
#include "EntityManager.h"
#include "Player.h"
#include "Entity.h"
#include "Item.h"
#include "Map.h"
#include "Enemy.h"

//Recordar, que es esto lo que hace que las cosas se dibujen en la pantalla
//Mira..., fatal...

Scene::Scene() : Module()
{
	name = "scene";
}

// Destructor
Scene::~Scene()
{}

// Called before render is available
bool Scene::Awake()
{
	LOG("Loading Scene");
	bool ret = true;

	// L04: TODO 3a: Instantiate the player through the entity manager
	player = std::dynamic_pointer_cast<Player>(Engine::GetInstance().entityManager->CreateEntity(EntityType::PLAYER));

	// L10: TODO 4: Hand the player its <player> config.xml section
	// ..
	player->SetParameters(Engine::GetInstance().entityManager->configParameters.child("player"));

	// L08: TODO 4: Create an item through the entity manager
	std::shared_ptr<Item> item = std::dynamic_pointer_cast<Item>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ITEM));
	item->position = Vector2D(150, 200);





	//   |
	//   |
	//   |
	//   V
	//Creacion del dibujado del enemigo

	std::shared_ptr<Enemy> walker = std::dynamic_pointer_cast<Enemy>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ENEMY));
	walker->position = Vector2D(190.0f, 1625.0f);


	std::shared_ptr<Enemy> bat = std::dynamic_pointer_cast<Enemy>(Engine::GetInstance().entityManager->CreateEntity(EntityType::ENEMY));
	bat->position = Vector2D(190.0f, 1625.0f);
	bat->flies = true;
	bat->target = player;
	return ret;
}

// Called before the first frame
bool Scene::Start()
{
	//Engine::GetInstance().audio->PlayMusic("Assets/Audio/Music/level-iv-339695.wav");

	// L06: TODO 7: Load the map through the map module
	Engine::GetInstance().map->Load("Assets/Maps/", "MapTemplate.tmx");
	
	


	//spawn
	if (Engine::GetInstance().map->HasSpawnPoint())
		player->SetSpawnPoint(Engine::GetInstance().map->GetSpawnPoint());
	return true;
}

// Called each loop iteration
bool Scene::PreUpdate()
{
	return true;
}

// Called each loop iteration
bool Scene::Update(float dt)
{
	// L03: TODO 3: Make the camera movement independent of framerate.
	//   - Declare a camSpeed of 200.0f (pixels per second).
	//   - Multiply camSpeed by dt before adding/subtracting it below.
	//   - camera.x / camera.y are float (SDL_FRect), so just assign the result.
	float camSpeed = 200.0f;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_UP) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y -= camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_DOWN) == KEY_REPEAT)
		Engine::GetInstance().render->camera.y += camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_LEFT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x -= camSpeed * dt;

	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_RIGHT) == KEY_REPEAT)
		Engine::GetInstance().render->camera.x += camSpeed * dt;
	// Mostrar y esconder menu
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_H) == KEY_DOWN)
		showHelp = !showHelp;

	//Guardar/Cargar partida
	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F5) == KEY_DOWN)
	{
		saveMsgOk = player->SaveState(savePath);
		saveMsg = saveMsgOk ? "GAME SAVED (F5)" : "CANNOT SAVE NOW";
		saveMsgTimer = 1.5f;
	}

	if (Engine::GetInstance().input->GetKey(SDL_SCANCODE_F6) == KEY_DOWN)
	{
		saveMsgOk = player->LoadState(savePath);
		saveMsg = saveMsgOk ? "GAME LOADED (F6)" : "NO SAVE FOUND (F5 to save)";
		saveMsgTimer = 1.5f;
	}

	if (saveMsgTimer > 0.0f)
		saveMsgTimer -= dt;


	return true;
}

// Called each loop iteration
bool Scene::PostUpdate()
{

	bool ret = true;
// ---------------------------------> N Dibujamos por pantalla

	// Si estamos en la pantalla de game over

	if (player->gameOver)
	{


		//Para que nos entendamos aqui, lo que se va hacer es una especie de colaix, pegando cosas
		//desde el fondo hacia delante




		//Por asi decirlo, le assignamos a una variable el poder de poder dibujar, sobre ella

		SDL_Renderer* r = Engine::GetInstance().render->renderer;


		//Hacemos la primera capa, le assignamos una capa transparente

		SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

		//Definimos el rectangulo, que se mostrara en la pantalla

		SDL_Rect screen = { 0, 0, 1280, 720 };

		//Ahora cogemos el rectangulo y lo dibujamos
		//180 = opacidad, true relleno, si fuera false, solo se dibujaria el borde. false, para que se quede estatico
		Engine::GetInstance().render->DrawRectangle(screen, 0, 0, 0, 180, true, false);


		//Definimos la escala de como queremos que se vean las cosas
		SDL_SetRenderScale(r, 4.0f, 4.0f);

		//Definimos El color de la letra que usaremos para dibujar
		SDL_SetRenderDrawColor(r, 255, 60, 60, 255);

		//Creamos el texto que queremos que se muestre en pantall
		//Le pasamos una posicion
		SDL_RenderDebugText(r, 124.0f, 70.0f, "GAME OVER");



		//Ahora pasamos a crear el otro texto que se dibuja abajo



		SDL_SetRenderScale(r, 2.0f, 2.0f);
		SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
		SDL_RenderDebugText(r, 240.0f, 200.0f, "Press ENTER to retry");

		//Siempre que acabemos, volver a la escala normal


		SDL_SetRenderScale(r, 1.0f, 1.0f);




	}




	if (showHelp)
	{
		SDL_Renderer* r = Engine::GetInstance().render->renderer;
		SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
		SDL_Rect panel = { 20, 50, 420, 150 };
		Engine::GetInstance().render->DrawRectangle(panel, 0, 0, 0, 180, true, false);
		SDL_SetRenderScale(r, 2.0f, 2.0f);
		SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
		SDL_RenderDebugText(r, 15.0f, 30.0f, "DEBUG KEYS");
		SDL_RenderDebugText(r, 15.0f, 40.0f, "H   Help on/off");
		SDL_RenderDebugText(r, 15.0f, 50.0f, "F9  Show colliders");
		SDL_RenderDebugText(r, 15.0f, 60.0f, "F10 God mode");
		SDL_RenderDebugText(r, 15.0f, 70.0f, "F11 30 fps cap");
		SDL_RenderDebugText(r, 15.0f, 80.0f, "F8  Vsync on/off");
		SDL_RenderDebugText(r, 15.0f, 90.0f, "Shift	Roll");
		SDL_SetRenderScale(r, 1.0f, 1.0f);

		//Guardar/Cargar partida
		SDL_RenderDebugText(r, 15.0f, 90.0f, "Shift	Roll");
		SDL_RenderDebugText(r, 15.0f, 100.0f, "F5  Save game");
		SDL_RenderDebugText(r, 15.0f, 110.0f, "F6  Load game");
	}


	if (player->godMode)
	{
		SDL_Renderer* r = Engine::GetInstance().render->renderer;
		SDL_SetRenderScale(r, 2.0f, 2.0f);
		SDL_SetRenderDrawColor(r, 255, 255, 0, 255);
		SDL_RenderDebugText(r, 5.0f, 5.0f, "GOD MODE (F10)");
		//vuelta escala normal
		SDL_SetRenderScale(r, 1.0f, 1.0f);    
	}

	//Guardar/Cargar partida
	if (saveMsgTimer > 0.0f)
	{
		SDL_Renderer* r = Engine::GetInstance().render->renderer;
		SDL_SetRenderScale(r, 2.0f, 2.0f);
		if (saveMsgOk) SDL_SetRenderDrawColor(r, 80, 255, 80, 255);
		else           SDL_SetRenderDrawColor(r, 255, 80, 80, 255);
		SDL_RenderDebugText(r, 5.0f, 20.0f, saveMsg.c_str());
		SDL_SetRenderScale(r, 1.0f, 1.0f);
	}











	//-----------









	if(Engine::GetInstance().input->GetKey(SDL_SCANCODE_ESCAPE) == KEY_DOWN)
		ret = false;

	return ret;
}















// Called before quitting
bool Scene::CleanUp()
{
	LOG("Freeing scene");

	return true;
}
