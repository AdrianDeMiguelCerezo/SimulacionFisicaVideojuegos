#include "SistemaSolidoRigido.h"

SistemaSolidoRigido::SistemaSolidoRigido(PxPhysics* physics, PxScene* scene) : _u(-25.0f, 25.0f)
{
	_physics = physics;
	_scene = scene;

	_generando = true;
	_frecuencia = 3.0f;
	_tiempoDesdeUltimo = 0.0f;
	_densidad = 1.0f;

	_frecuencia_small = 7.0f;
	_tiempoDesdeUltimo_small = 0.0f;
	_densidad_small = 0.5f;

	_frecuencia_big = 11.0f;
	_tiempoDesdeUltimo_big = 0.0f;
	_densidad_big = 1.2f;

	_gravedadActiva = true;
	_vientoActivo = true;
	_torbellinoActivo = false;

	_origen = Vector3(400.0f, 0.0f, 0.0f);
	_velocidadMedia = Vector3(0.0f, 0.0f, 0.0f);

}

SistemaSolidoRigido::~SistemaSolidoRigido()
{
	for (auto s : _solidos) delete s;
	_solidos.clear();
}

void SistemaSolidoRigido::update(float t)
{
	_tiempoDesdeUltimo += t;
	if (_generando && _tiempoDesdeUltimo > _frecuencia) {
		generadorSR();
		_tiempoDesdeUltimo = 0.0f;
	}

	_tiempoDesdeUltimo_small += t;
	if (_generando && _tiempoDesdeUltimo_small > _frecuencia_small) {
		generadorSmall();
		_tiempoDesdeUltimo_small = 0.0f;
	}

	_tiempoDesdeUltimo_big += t;
	if (_generando && _tiempoDesdeUltimo_big > _frecuencia_big) {
		generadorBig();
		_tiempoDesdeUltimo_big = 0.0f;
	}

	// Aplica todas las fuerzas registradas (gravedad, viento, torbellino) ANTES de que main.cpp
	// llame a gScene->simulate(), para que PhysX las tenga en cuenta en este paso.
	_registro.updateForces();

	for (auto it = _solidos.begin(); it != _solidos.end();) {
		(*it)->actualizarVida(t);
		if ((*it)->debeMorir()) {
			_registro.deleteSolidoRegistry(*it);
			delete *it;
			it = _solidos.erase(it);
		} else {
			++it;
		}
	}
}

void SistemaSolidoRigido::agregar(SolidoRigido* solido)
{
	_solidos.push_back(solido);
	if (_gravedadActiva) _registro.addRegistry(&_gravedad, solido);
	if (_vientoActivo) _registro.addRegistry(&_viento, solido);
	if (_torbellinoActivo)_registro.addRegistry(&_torbellino, solido);
}

void SistemaSolidoRigido::activarGeneracion(bool activa)
{
	_generando = activa;
}

void SistemaSolidoRigido::setDensidad(float densidad)
{
	_densidad = densidad > 0.05f ? densidad : 0.05f;
}

void SistemaSolidoRigido::activarGravedad(bool activa)
{
	_gravedadActiva = activa;
}

void SistemaSolidoRigido::activarTorbellino(bool activa, Vector3 centro, float intensidad, float coef_R, float coef_R2)
{
	_torbellinoActivo = activa;
	_torbellino.setCentro(centro);
	_torbellino.setIntensidad(intensidad);
}

void SistemaSolidoRigido::activarViento(bool activa, Vector3 vel, float coef_R, float coef_R2)
{
	_vientoActivo = activa;
	_viento.setVelocidad(vel);
}

void SistemaSolidoRigido::generadorSR()
{
	// Probad a cambiar estas dos constantes para ver como afecta.
	const float media = 0.0f;
	const float desviacion = 10.0f;
	std::normal_distribution<float> gauss(media, desviacion);

	Vector3 pos = _origen + Vector3(_u(_rng), 0.0f, _u(_rng));
	Vector3 vel = _velocidadMedia + Vector3(gauss(_rng), gauss(_rng), gauss(_rng));
	Vector4 color(0.8f, 0.0f, 0.0f, 1.0f);

	SolidoRigido* nuevo = crearCajaDinamica(_physics, _scene, PxTransform(pos), Vector3(10.0f, 10.0f, 10.0f), _densidad, color, 15.0f);
	nuevo->comprobarDinamico()->setLinearVelocity(Vector3(0,0,0));
	nuevo->bloquearTraslacionParaJuego();

	agregar(nuevo);
}

void SistemaSolidoRigido::generadorSmall()
{

	Vector3 pos = _origen + Vector3(_u(_rng), 0.0f, _u(_rng));
	Vector4 color(0.5f, 0.0f, 1.0f, 1.0f);

	SolidoRigido* nuevo = crearEsferaDinamica(_physics, _scene, PxTransform(pos), 10.0f, _densidad_small, color);
	nuevo->comprobarDinamico()->setLinearVelocity(Vector3(0, 0, 0));
	nuevo->bloquearTraslacionParaJuego();

	agregar(nuevo);
}

void SistemaSolidoRigido::generadorBig()
{
	Vector3 pos = _origen + Vector3(_u(_rng), 0.0f, _u(_rng));
	Vector4 color(1.0f, 1.0f, 0.0f, 1.0f);

	SolidoRigido* nuevo = crearCapsulaDinamica(_physics, _scene, PxTransform(pos), 10.0f,20.0f, _densidad_big, color);
	nuevo->comprobarDinamico()->setLinearVelocity(Vector3(0, 0, 0));
	nuevo->bloquearTraslacionParaJuego();

	agregar(nuevo);
}

SolidoRigido* SistemaSolidoRigido::crearCajaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float densidad, Vector4 color, float vidaMax)
{
	// Creamos el solido rigido (SR) de Physx segun lo visto en la teoria.
	PxRigidDynamic* actor = physics->createRigidDynamic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	forma->release();
	PxShape* formaCol = CreateShape(PxBoxGeometry(mitades));

	formaCol->setFlag(
		physx::PxShapeFlag::eSIMULATION_SHAPE,
		false
	);
	formaCol->setFlag(
		physx::PxShapeFlag::eTRIGGER_SHAPE,
		true
	);
	actor->attachShape(*formaCol);
	formaCol->release();
	PxRigidBodyExt::updateMassAndInertia(*actor, densidad);
	actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true); // Si queremos usar la nuestra desactivar
	actor->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);
	scene->addActor(*actor);

	

	

	// Generamos un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);

	SolidoRigido* sr = new SolidoRigido(actor, ri, "caja", vidaMax,6);
	actor->userData = sr;
	return sr;
}

SolidoRigido* SistemaSolidoRigido::crearCajaEstatica(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color)
{
	// Genero un solido rigido estatico (SR) de Physx segun lo visto en la teoria.
	PxRigidStatic* actor = physics->createRigidStatic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	scene->addActor(*actor);

	// Genero un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	return new SolidoRigido(actor, ri, "suelo", -1.0f,6);
}

SolidoRigido* SistemaSolidoRigido::crearCajaDinamicaInerciaManual(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, float masa, Vector3 inercia, Vector4 color, float vidaMax)
{
	PxRigidDynamic* actor = physics->createRigidDynamic(pose);
	PxShape* forma = CreateShape(PxBoxGeometry(mitades));
	actor->attachShape(*forma);
	actor->setMass(masa);
	actor->setMassSpaceInertiaTensor(inercia);
	actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
	scene->addActor(*actor);

	RenderItem* ri = new RenderItem(forma, actor, color);
	return new SolidoRigido(actor, ri, "caja_inercia", vidaMax);
}

SolidoRigido* SistemaSolidoRigido::crearEsferaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, float radius, float densidad, Vector4 color)
{
	PxRigidDynamic* actor = physics->createRigidDynamic(pose);
	PxShape* forma = CreateShape(PxSphereGeometry(radius));
	actor->attachShape(*forma);
	forma->release();
	PxShape* formaCol = CreateShape(PxSphereGeometry(radius));

	formaCol->setFlag(
		physx::PxShapeFlag::eSIMULATION_SHAPE,
		false
	);
	formaCol->setFlag(
		physx::PxShapeFlag::eTRIGGER_SHAPE,
		true
	);
	actor->attachShape(*formaCol);
	formaCol->release();

	PxRigidBodyExt::updateMassAndInertia(*actor, densidad);
	actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true); // Si queremos usar la nuestra desactivar
	actor->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);
	scene->addActor(*actor);

	


	// Generamos un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	SolidoRigido* sr= new SolidoRigido(actor, ri, "esfera", -1, 3, SolidoRigido::SIZE::SMALL);
	actor->userData = sr;
	return sr;
}

SolidoRigido* SistemaSolidoRigido::crearCapsulaDinamica(PxPhysics* physics, PxScene* scene, PxTransform pose, float radius,float half_height, float densidad, Vector4 color)
{
	//90 grados eje Y, 45 grados eje Z
	//Pares->(0,1,0,90),(0,0,1,45)
	//Cuaterniones->(0.707,0,0.707,0),(0.9239,0,0,0.3827)-->(cos(45),0,sin(45),0),(cos(22.5),0,0,sin(22.5))
	//Rotacion intrinseca asi que q=q1*q2

	PxQuat q1 = PxQuat(cos(45), 0, sin(45), 0);
	PxQuat q2 = PxQuat(cos(22.5), 0, 0, sin(22.5));
	PxQuat q = q1*q2;

	PxTransform trans(pose.p, q.getNormalized());

	PxRigidDynamic* actor = physics->createRigidDynamic(trans);
	PxShape* forma = CreateShape(PxCapsuleGeometry(radius,half_height));
	actor->attachShape(*forma);
	forma->release();

	PxShape* formaCol= CreateShape(PxCapsuleGeometry(radius, half_height));

	formaCol->setFlag(
		physx::PxShapeFlag::eSIMULATION_SHAPE,
		false
	);
	formaCol->setFlag(
		physx::PxShapeFlag::eTRIGGER_SHAPE,
		true
	);
	actor->attachShape(*formaCol);
	formaCol->release();

	PxRigidBodyExt::updateMassAndInertia(*actor, densidad);
	actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true); // Si queremos usar la nuestra desactivar
	actor->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);
	scene->addActor(*actor);

	


	// Generamos un renderizado visual del SR dentro de nuestro espacio de renderizado.
	RenderItem* ri = new RenderItem(forma, actor, color);
	SolidoRigido* sr= new SolidoRigido(actor, ri, "capsula", -1, 10, SolidoRigido::SIZE::BIG);
	actor->userData = sr;
	return sr;
}
