#pragma once
#include "Scene.h"
class PlayScene:public Scene
{
public:
	PlayScene(std::string name) :Scene(std::move(name)) {}
	virtual ~PlayScene() {};

	void init() override;
	void cleanup() override;

	void update(double dt) override;

	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
	}

	void shootProjectile(float x, float y) override;
private:
	const float distFromCam = 50.0f;
};

