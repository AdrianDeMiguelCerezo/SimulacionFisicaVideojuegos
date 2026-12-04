#pragma once
#include "ForceGenerator.h"
class SpringForceGenerator:public ForceGenerator
{
public:
	SpringForceGenerator(double k, double resting_length, double b, Particle* other);

	void updateForce(Particle* particle,double time) override;

	void setK(double k) { _k = k; }

	virtual ~SpringForceGenerator(){}
protected:
	double _k;
	double _resting_length;
	double _b;
	Particle* other;
};

