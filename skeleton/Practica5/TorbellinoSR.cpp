#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	_vel= Vector3(-(d->getGlobalPose().p.z - _centro.z), 50 - (d->getGlobalPose().p.y - _centro.y), d->getGlobalPose().p.x - _centro.x);
	d->addForce(_vel * _intensidad);
}
