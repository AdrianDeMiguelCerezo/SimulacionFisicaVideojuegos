#pragma once
#include "GeneradorFuerzaSR.h"

// Fuerza proporcional a la velocidad del solido relativa al aire (a mayor diferencia de velocidad, mas empuje).
class VientoSR : public GeneradorFuerzaSR {
public:
	VientoSR(Vector3 vel = Vector3(20.0f, 0.0f, 0.0f), float coef_R = 1.0f, float coef_R2 = 0.0f);

	void updateForce(SolidoRigido* solido) override;

	inline void setVelocidad(Vector3 v) { _vel = v; }
	inline Vector3 getVelocidad() const { return _vel; }

	inline void setCoefs(float c_R, float c_R2) { _coef_R = c_R;_coef_R2 = c_R2; }

protected:
	Vector3 _vel;
	float _coef_R;
	float _coef_R2;
};
