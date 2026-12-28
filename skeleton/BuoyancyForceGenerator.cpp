#include "BuoyancyForceGenerator.h"
#include "Particle.h"

BuoyancyForceGenerator::BuoyancyForceGenerator(float h, float V, float d,float waterHeight):_height(h),_volume(V),_liquid_density(d),waterHeight(waterHeight)
{
	liquid_plane = new Particle(nullptr, Vector3D(0, -50.0f, 0), Vector3D(0, 0, 0), 1.0f, 0, false, physx::PxBoxGeometry(1000.0f, 1.0f, 1000.0f), Vector4(0.0f, 0.0f, 1.0f, 1.0f));
}

void BuoyancyForceGenerator::updateForce(Particle* particle, double time)
{
	float h = particle->getPos().y;

	Vector3D f = Vector3D(0, 0, 0);
	float inmersed = 0.0f;
	if (h - waterHeight > _height * 0.5) {
		inmersed = 0.0;
	}
	else if (waterHeight - h > _height * 0.5) {
		inmersed = 1.0;
	}
	else {
		inmersed = (waterHeight - h) / _height + 0.5;
	}
	f.y = _liquid_density * _volume * inmersed * _gravity;

	particle->addForce(f);
}

BuoyancyForceGenerator::~BuoyancyForceGenerator()
{
	delete liquid_plane;
}
