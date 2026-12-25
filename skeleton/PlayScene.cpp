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

void PlayScene::shootProjectile(Vector3D dir, float x, float y)
{
	projectiles->addProjectile(new Particle(projectiles, Vector3D(x,0,y), Vector3D(500, 500, 500) * dir, 1, 0.6, true));
	std::cout << "{" << dir.x << " " << dir.y << " " << dir.z << "} " << x << y << std::endl;
}
