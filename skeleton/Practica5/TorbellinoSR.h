#pragma once
#include "GeneradorFuerzaSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public GeneradorFuerzaSR {
public:
	TorbellinoSR(Vector3 centro = Vector3(0.0f, 0.0f, 0.0f), float intensidad = 50.0f, float coef_R = 1.0f, float coef_R2 = 0.0f);

	void updateForce(SolidoRigido* solido) override;

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }

	inline void setCoefs(float c_R, float c_R2) { _coef_R = c_R;_coef_R2 = c_R2; }

protected:
	Vector3 _vel;
	Vector3 _centro;
	float _intensidad;
	float _coef_R;
	float _coef_R2;
};
