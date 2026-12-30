#pragma once
#include "callbacks.hpp"
#include "ParticleSystem.h"
class CollisionHandler:public physx::PxSimulationEventCallback
{
private:
	ParticleSystem* proj_ps = nullptr;
public:
	CollisionHandler(ParticleSystem* _proj_ps);
	void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override;
	virtual void onAdvance(const physx::PxRigidBody* const* bodyBuffer, const physx::PxTransform* poseBuffer, const physx::PxU32 count) override {}
	virtual void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 nbPairs) override {}
	virtual void onSleep(physx::PxActor** actors, physx::PxU32 count) override {}
	virtual void onWake(physx::PxActor** actors, physx::PxU32 count) override {}
	virtual void onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count) override {}
};

