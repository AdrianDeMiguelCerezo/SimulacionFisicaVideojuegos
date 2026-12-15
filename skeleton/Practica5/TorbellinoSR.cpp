#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float coef_R, float coef_R2)
{
	_centro = centro;
	_intensidad = intensidad;
	_coef_R = coef_R;
	_coef_R2 = coef_R2;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	_vel= Vector3(-(d->getGlobalPose().p.z - _centro.z), 50 - (d->getGlobalPose().p.y - _centro.y), d->getGlobalPose().p.x - _centro.x) * _intensidad;
	d->addForce(_vel * _coef_R + _vel * _coef_R2 * _vel.magnitude());
}
