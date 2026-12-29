#include "CollisionHandler.h"
#include "Particle.h"
#include "Practica5/SolidoRigido.h"

void CollisionHandler::onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count)
{
    for (physx::PxU32 i = 0; i < count; ++i)
    {
        const auto& pair = pairs[i];

        if (!(pair.status & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND))
            continue;

        auto* proj = static_cast<Particle*>(pair.triggerActor->userData);

        auto* enemy = static_cast<SolidoRigido*>(pair.otherActor->userData);

        proj->markDead();
        enemy->hit();
    }
        
}
