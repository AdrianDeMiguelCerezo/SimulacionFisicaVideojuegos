#pragma once
#include "ForceGenerator.h"
#include "RenderUtils.hpp"
class BuoyancyForceGenerator:public ForceGenerator
{
public:
	BuoyancyForceGenerator(float h, float V, float d,float waterHeight);

	void updateForce(Particle* particle,double time) override;

	virtual ~BuoyancyForceGenerator();

protected:
	float _height;
	float _volume;
	float _liquid_density;
	float _gravity = 9.8;

	float waterHeight;
	RenderItem* liquid_plane;

};

