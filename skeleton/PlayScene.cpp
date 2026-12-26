#include "PlayScene.h"

PlayScene::PlayScene(std::string name) :Scene(std::move(name))
{
	_physics = nullptr;
	_scene = nullptr;
	_sistema = nullptr;
	_suelo = nullptr;
}

void PlayScene::init()
{
	projectiles = new ParticleSystem();
	part_syst_1 = new ParticleSystem();

	Camera* mCam = GetCamera();
	mCam->setTransform(physx::PxVec3(0, 0, 0), physx::PxVec3(10, 0, 0));

	wind_force = new WindForceGenerator(Vector3D(500.0f,50.0f,-60.0f), Vector3D(-10.0f,-50.0f,0.0f), Vector3D(0.0f,0.0f,50.0f), Vector3D(0.0f, 0.0f, 50.0f), 0.8, 0.01);
	part_syst_1->addForceGenerator(wind_force);

	mist = new ParticleGenerator(part_syst_1, Vector3D(-10.0f, -20.0f, -50.0f), Vector3D(500.0f, 20.0f, -50.0f), 
		5,2, 0.6, 2, 2, ParticleGenerator::MIST_WHITE);
	part_syst_1->addParticleGenerator(mist);
}

void PlayScene::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	if (projectiles)delete projectiles;
	if (part_syst_1)delete part_syst_1;
}

void PlayScene::update(double dt)
{
	if (projectiles)projectiles->integrateSystem(dt);
	if (part_syst_1)part_syst_1->integrateSystem(dt);
	if(_sistema)_sistema->update(dt);
}

void PlayScene::shootProjectile(float x, float y)
{
	x *= distFromCam;
	y *= distFromCam;
	projectiles->addProjectile(new Particle(projectiles, Vector3D(distFromCam, y,x), Vector3D(500, 500, 500) * GetCamera()->getDir(), 10, 1, true));
}

void PlayScene::passPhysics(PxPhysics* _phys, PxScene* _sc)
{
	if (!phys_passed) {
		_physics = _phys;
		_scene = _sc;
		_sistema = new SistemaSolidoRigido(_physics, _scene);
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, -30.0f, 0.0f)), Vector3(500.0f, 0.5f, 50.0f), Vector4(0.2f, 0.8f, 0.2f, 1.0f));
		phys_passed = true;
	}
}
	
