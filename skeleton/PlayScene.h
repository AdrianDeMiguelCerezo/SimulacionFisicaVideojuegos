#pragma once
#include "Scene.h"
#include "CollisionHandler.h"

class PlayScene:public Scene
{
public:
	PlayScene(std::string name);
	virtual ~PlayScene() {};

	void init() override;
	void cleanup() override;

	void update(double dt) override;

	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
	}

	void shootProjectile(float x, float y) override;

	void passPhysics(PxPhysics* _phys, PxScene* _sc) override;

	void checkCollisions();
private:
	const float distFromCam = 50.0f;
	bool phys_passed = false;
	PxPhysics* _physics;
	PxScene* _scene;

	SistemaSolidoRigido* _sistema;
	SolidoRigido* _suelo;
	SolidoRigido* _techo;

	ParticleGenerator* mist = nullptr;
	ParticleGenerator* waterfall = nullptr;

	ParticleSystem* ocean = nullptr;

	CollisionHandler* col_handler = nullptr;
};

