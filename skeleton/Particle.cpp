#include "Particle.h"
#include "ForceGenerator.h"
#include "ParticleSystem.h"

Particle::Particle(ParticleSystem* ps,Vector3D pos, Vector3D vel_r,float mass,float damping,bool is_proj,const physx::PxGeometry& geo,Vector4 mat,
	physx::PxPhysics* physics, physx::PxScene* scene) :
	ps(ps),start_pos(pos),pose(pos), vel_r(vel_r), mass_r(mass), damping(damping),is_projectile(is_proj) {
	
	renderItem = new RenderItem(CreateShape(geo), &pose, mat);
	if (is_projectile) {
		
		vel = Vector3D(vel_r.x / vel_s, vel_r.y / vel_s, vel_r.z / vel_s);
		changeMass(0);

		actor = physics->createRigidDynamic(pose);
		physx::PxShape* forma = CreateShape(physx::PxSphereGeometry(2.0f));

		forma->setFlag(
			physx::PxShapeFlag::eSIMULATION_SHAPE,
			false
		);
		forma->setFlag(
			physx::PxShapeFlag::eTRIGGER_SHAPE,
			true
		);
		actor->attachShape(*forma);
		actor->setActorFlag(physx::PxActorFlag::eDISABLE_GRAVITY, true); // Si queremos usar la nuestra desactivar
		scene->addActor(*actor);

		actor->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);

		actor->userData = this;

		
	}
	else {
		mass_s = mass_r;
		vel = vel_r;
	}
}

Particle::~Particle() {
	if (renderItem) {
		renderItem->release();
		renderItem = nullptr;
	}
	if (actor) {
		actor->getScene()->removeActor(*actor);
		actor->release();
		actor = nullptr;
	}
}

void Particle::euler_semi(double t) {
	previous_pose.p = pose.p;
	vel = vel + (acel * t);
	pose.p = pose.p + (vel * t);
}

void Particle::integrate(double t) {
	vel = vel * pow(damping, t);

	acel.y = gravity_s;

	//Euler explicito
	//pose.p = pose.p + (t * vel);
	//vel = vel + (t * acel);
	
	if (!init) {
		//Euler Semi-implicito
		euler_semi(t);
		init = true;
	}
	else {
		//Verlet
		physx::PxTransform prev = previous_pose;
		previous_pose = pose;
		pose.p = 2 * pose.p - prev.p + (acel * t * t);
	}
	
	time += t;
	
}

void Particle::integrate_semi(double t) {
	acel.y = gravity_s;
	vel = vel * pow(damping, t);
	euler_semi(t);
	time += t;
}

void Particle::integrate_force(double t)
{
	for (ForceGenerator* fg : forceGenerators) {
		if (fg->getActive()) {
			fg->updateForce(this, t);
		}
	}

	//if (is_projectile) {
	//	_force = getSimForce();
	//	std::cout << _force.x << " " << _force.y << " " << _force.z << std::endl;
	//}
	vel = vel * pow(damping, t);

	if (mass_s <= 0) {
		acel = Vector3D(0, 0, 0);
	}
	else {
		acel = _force / Vector3D(mass_s, mass_s, mass_s);
	}
	

	euler_semi(t);
	time += t;

	_force = Vector3(0, 0, 0);
	if(actor)actor->setGlobalPose(pose);
}

void Particle::changeMass(float value) {
	mass_r += value;
	float vel_value = vel.dot(vel);
	float vel_value_real = vel_r.dot(vel_r);
	mass_s = mass_r * pow(vel_value_real / vel_value, 2);
	if (mass_s < 0.1)mass_s = 0.1;
	//std::cout << mass_s << std::endl;
}

void Particle::changeGravity(float value) {
	gravity_r += value;
	float vel_value = vel.dot(vel);
	float vel_value_real = vel_r.dot(vel_r);
	gravity_s = pow((vel_value / vel_value_real),2) * gravity_r;
}


bool Particle::isDead() {
	if (dead)return true;

	Vector3D pos = Vector3D(pose.p);
	if (time >= time_limit || (getDistanceBetween(pos) >= max_distance)) {
		return true;
	}
	else {
		return false;
	}
}

float Particle::getDistanceBetween(Vector3D curr_pos)
{
	Vector3D distance = curr_pos - start_pos;

	return distance.magnitude();
}

void Particle::addForceGenerator(ForceGenerator* fg) {
	forceGenerators.push_back(fg);
}

void Particle::addForce(Vector3D force)
{
	_force += force;
}

Vector3D Particle::getSimForce()
{
	Vector3D modVel = (vel / vel_r);

	return Vector3D(modVel.x * _force.x, modVel.y * _force.y, modVel.z * _force.z);
}

Vector3D Particle::getPos()
{
	return Vector3D(pose.p);
}

Vector3D Particle::getVel()
{
	return vel;
}
