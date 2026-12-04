#pragma once
#include "SpringForceGenerator.h"
class Vector3D;
class AnchoredSpringFG:public SpringForceGenerator
{
public:
	AnchoredSpringFG(double k, double resting,double b, const Vector3D& anchor_pos);

	~AnchoredSpringFG();
};

