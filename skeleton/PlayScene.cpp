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
	part_syst_2 = new ParticleSystem();
	ocean = new ParticleSystem();

	_scene->setSimulationEventCallback(nullptr);
	col_handler = new CollisionHandler(projectiles);
	_scene->setSimulationEventCallback(col_handler);
	

	Camera* mCam = GetCamera();
	mCam->setTransform(physx::PxVec3(0, 0, 0), physx::PxVec3(10, 0, 0));

	wind_force = new WindForceGenerator(Vector3D(500.0f,50.0f,-60.0f), Vector3D(-10.0f,-50.0f,0.0f), Vector3D(0.0f,0.0f,50.0f), Vector3D(0.0f, 0.0f, 50.0f), 0.8, 0.01);
	part_syst_1->addForceGenerator(wind_force);

	mist = new ParticleGenerator(part_syst_1, Vector3D(-10.0f, -20.0f, -50.0f), Vector3D(500.0f, 20.0f, -50.0f), 
		5,2, 0.6, 2, 2, ParticleGenerator::MIST_WHITE);
	part_syst_1->addParticleGenerator(mist);

	grav_force = new GravityForceGenerator(Vector3D(0.0f, -9.8f, 0.0f));
	part_syst_2->addForceGenerator(grav_force);

	waterfall = new ParticleGenerator(part_syst_2, Vector3D(500.0f, 50.0f, -50.0f), Vector3D(500.0f, 50.0f, 50.0f),
		Vector3D(-40.0f, 0.0f, 0.0f), Vector3D(-20.0f, 0.0f, 0.0f), 0.8, 10, 8, ParticleGenerator::WATER_BLUE);
	part_syst_2->addParticleGenerator(waterfall);

	buo = new BuoyancyForceGenerator(-48.0f, 2.0f, 1000.0f, -50.0f);
	ocean->addForceGenerator(buo);
	ocean->addForceGenerator(grav_force);

	Particle* floating_block = new Particle(ocean, Vector3D(400.0f, -80.0f, 100.0f), Vector3D(0, 0, 0), 20, 0.8, false, physx::PxBoxGeometry(30.0f, 30.0f, 30.0f), Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	ocean->addParticle(floating_block);
	ocean->addForcesToParticle(floating_block);
	
}

void PlayScene::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	delete _techo;_techo = nullptr;
	delete _pared;_pared = nullptr;
	if (projectiles)delete projectiles;
	if (part_syst_1)delete part_syst_1;
	if (part_syst_2)delete part_syst_2;
	if (ocean)delete ocean;
}

void PlayScene::update(double dt)
{

	if (projectiles)projectiles->integrateSystem(dt);
	if (part_syst_1)part_syst_1->integrateSystem(dt);	
	if (part_syst_2)part_syst_2->integrateSystem(dt);
	if (ocean)ocean->integrateSystem(dt);
	if (_sistema)_sistema->update(dt);

	for (SolidoRigido* sr : _sistema->getSolidos()) {

		if (sr->getPosicion().x < -30.0f) {
			std::cout << sr->getPosicion().x << " " << sr->getPosicion().y << " " << sr->getPosicion().z << std::endl;
			game_over = true;
			break;
		}
	}
}

void PlayScene::shootProjectile(float x, float y)
{
	x *= distFromCam;
	y *= distFromCam;
	projectiles->addProjectile(new Particle(projectiles, Vector3D(distFromCam, y,x), Vector3D(500, 500, 500) * GetCamera()->getDir(), 10, 1, true,physx::PxSphereGeometry(2.0f),
		Vector4(0,0,0,1),_physics,_scene));
}

void PlayScene::passPhysics(PxPhysics* _phys, PxScene* _sc)
{
	if (!phys_passed) {
		_physics = _phys;
		_scene = _sc;
		_sistema = new SistemaSolidoRigido(_physics, _scene);
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, -30.0f, 0.0f)), Vector3(500.0f, 0.5f, 50.0f), Vector4(0.2f, 0.8f, 0.2f, 1.0f));
		_techo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, 30.0f, 0.0f)), Vector3(500.0f, 0.5f, 50.0f), Vector4(0.2f, 0.8f, 0.2f, 1.0f));
		_pared = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(500.0f, 30.0f, 0.0f)), Vector3(10.0f, 100.0f, 50.0f), Vector4(0.2f, 0.8f, 0.2f, 1.0f));
		phys_passed = true;
	}
}
	
