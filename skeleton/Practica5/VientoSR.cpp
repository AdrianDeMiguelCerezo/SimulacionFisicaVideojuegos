#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel, float coef_R, float coef_R2)
{
	_vel = vel;
	_coef_R = coef_R;
	_coef_R2 = coef_R2;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	d->addForce(_vel * _coef_R + _vel * _coef_R2 * _vel.magnitude());
}
