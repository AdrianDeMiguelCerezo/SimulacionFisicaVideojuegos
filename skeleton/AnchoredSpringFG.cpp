#include "AnchoredSpringFG.h"
#include "Particle.h"

AnchoredSpringFG::AnchoredSpringFG(double k, double resting,double b, const Vector3D& anchor_pos):SpringForceGenerator(k,resting,b,nullptr)
{
	other = new Particle(nullptr, anchor_pos, Vector3D(0, 0, 0), 1e6, 0, false, physx::PxBoxGeometry(2.0f, 2.0f, 2.0f), Vector4(1.0f, 0.0f, 0.0f, 1.0f));
}

AnchoredSpringFG::~AnchoredSpringFG()
{
	delete other;
}
