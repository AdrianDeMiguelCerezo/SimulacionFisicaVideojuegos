#include "SpringForceGenerator.h"
#include "Vector3D.h"
#include "Particle.h"

SpringForceGenerator::SpringForceGenerator(double k, double resting_length, double b, Particle* other):
	_k(k),_resting_length(resting_length),other(other),_b(b)
{

}

void SpringForceGenerator::updateForce(Particle* particle, double time)
{
	Vector3D relative_pos_vector = other->getPos() - particle->getPos();
	Vector3D force;

	const float length = relative_pos_vector.magnitude();
	const float delta_x = length - _resting_length;

	//std::cout << length << " " << delta_x << " " << _k << '\n';

	force = relative_pos_vector * delta_x * _k;

	

	particle->addForce(force);

	force = particle->getVel() * -_b;

	particle->addForce(force);

}
