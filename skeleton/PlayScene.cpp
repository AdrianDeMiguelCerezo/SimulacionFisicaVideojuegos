#include "PlayScene.h"

void PlayScene::init()
{
	projectiles = new ParticleSystem();

	Camera* mCam = GetCamera();
	mCam->setTransform(physx::PxVec3(0, 0, 0), physx::PxVec3(10, 0, 0));
}

void PlayScene::cleanup()
{
}

void PlayScene::update(double dt)
{
	if (projectiles)projectiles->integrateSystem(dt);
}

void PlayScene::shootProjectile(float x, float y)
{
	x *= distFromCam;
	y *= distFromCam;
	projectiles->addProjectile(new Particle(projectiles, Vector3D(distFromCam, y,x), Vector3D(500, 500, 500) * GetCamera()->getDir(), 10, 1, true));
}
