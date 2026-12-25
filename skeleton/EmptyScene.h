#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include "Particle.h"
#include <vector>

class EmptyScene : public Scene {
public:
    explicit EmptyScene(std::string name) : Scene(std::move(name)) {}

    void init() override {
        // Ejemplo: Creación de una esfera usando las utilidades de render existentes
        //physx::PxShape* shape = CreateShape(physx::PxSphereGeometry(2.0f));
        //m_transform = physx::PxTransform(physx::PxVec3(0.0f, 10.0f, 0.0f));

        // Se registra el RenderItem exactamente como en la plantilla original
        //m_renderItem = new RenderItem(shape, &m_transform, Vector4(1.0f, 0.0f, 0.0f, 1.0f));

        //particle = new Particle(Vector3(0, 0, 0), Vector3(10, 0, 0),Vector3(2,0,0),0.8);
        //p_gen_uniform = new ParticleGenerator(Vector3D(0, 0, 0),Vector3D(0,0,0), Vector3D(-100.0f, -100.0f, -100.0f), Vector3D(100.0f, 100.0f, 100.0f), Vector3D(0.0f, 0.0f, 0.0f), 0.8f);
        //p_gen_normal = new ParticleGenerator(Vector3D(100, 0, 0),Vector3D(100,0,0), 100.0, 50.0, Vector3D(0, 0, 0), 0.8f);
        //p_gen_mist = new ParticleGenerator(Vector3D(-100, -100, -100), Vector3D(-100, 100, 100), 500.0f, 300.0f, Vector3D(0.0f, 0.0f, 0.0f), 0.8f,10, ParticleGenerator::MIST_WHITE);
        //p_gen_waterfall = new ParticleGenerator(Vector3D(200, 100, 0), Vector3D(200, 100, 100), 150.0f, 50.0f, Vector3D(0, 0, 0), 0.7f,15, ParticleGenerator::WATER_BLUE);

        //p_gen_grav = new ParticleGenerator(Vector3D(0, 0, 0), Vector3D(0, 0, 0), 100.0, 50.0, Vector3D(0, 0, 0), 0.8, 1,false);
        //p_gen_grav_force = new ParticleGenerator(Vector3D(0, 0, 0), Vector3D(0, 0, 0), 100.0, 50.0, Vector3D(0, 0, 0), 0.8, 10);

       // projectiles = new ParticleSystem();
       // part_syst_1 = new ParticleSystem();
       // part_syst_2 = new ParticleSystem();

       // Particle* ball = new Particle(part_syst_1, Vector3D(-10, 10, 0), Vector3D(0, 0, 0), 60, 0.8);
       // Particle* cube = new Particle(part_syst_1, Vector3D(10, 10, 0), Vector3D(0, 0, 0), 60, 0.8, false, physx::PxBoxGeometry(2.0f, 2.0f, 2.0f), Vector4(1.0f, 0.0f, 0.0f, 1.0f));

       // 
       // spring = new SpringForceGenerator(1, 10,1.5, cube);
       // spring2 = new SpringForceGenerator(1, 10,1.5, ball);
       // ball->addForceGenerator(spring);
       // cube->addForceGenerator(spring2);
       // 

       // part_syst_1->addParticle(ball);
       // part_syst_1->addParticle(cube);

       // Particle* ball_anch = new Particle(part_syst_2, Vector3D(10, 0, 0), Vector3D(0, 0, 0), 60, 0.8);
       // anch_spring = new AnchoredSpringFG(1, 10,1.5, Vector3D(10, 20, 0));
       // grav_force = new GravityForceGenerator(Vector3(0, -10, 0));
       // wind_force = new WindForceGenerator(Vector3D(20, 100, -20), Vector3D(-20, -100, 0), Vector3D(0, 0, 100), Vector3D(400, 0, 0), 0.8,0.01);
       // wind_force->setActive(false);
       // 
       // ball_anch->addForceGenerator(anch_spring);
       // ball_anch->addForceGenerator(grav_force);
       // ball_anch->addForceGenerator(wind_force);
       // 

       // part_syst_2->addParticle(ball_anch);

       ///* Particle* box_buo = new Particle(part_syst_2, Vector3D(0, -10, 0), Vector3D(0, 0, 0), 1200.0f, 0.8, false, physx::PxBoxGeometry(2.0f, 2.0f, 2.0f),Vector4(0.0f,1.0f,0.0f,1.0f));

       // buo = new BuoyancyForceGenerator(2.0f, 2.0f, 1000.0f, 0.0f);
       // 
       // 
       // box_buo->addForceGenerator(buo);
       // box_buo->addForceGenerator(grav_force);
       // 

       // part_syst_2->addParticle(box_buo);*/

       // 
       // //part_syst_1->addForceGenerator(grav_force);

       // 
       // //Para el proyecto intermedio
       // twister = new TwisterGenerator(Vector3D(0, 0, 0), 10,0.5,0.01);
       // explosion = new ExplosionGenerator(100.0f, Vector3D(0, 0, 0), 20000.0f, 0.2);

       // projectiles->addForceGenerator(grav_force);
       // part_syst_1->addForceGenerator(grav_force);
       // part_syst_1->addForceGenerator(twister);
       // part_syst_2->addForceGenerator(wind_force);
       // part_syst_2->addForceGenerator(explosion);

       // ParticleGenerator* part_gen_1 = new ParticleGenerator(part_syst_1, Vector3D(0, 0, 0), Vector3D(0, 0, 0), Vector3D(-10, -10, -10), 
       //     Vector3D(10, 10, 10), 0.8, 10, 5,ParticleGenerator::MIST_WHITE);
       // part_syst_1->addParticleGenerator(part_gen_1);

       // ParticleGenerator* part_gen_2 = new ParticleGenerator(part_syst_2, Vector3D(-10, -10, -10), Vector3D(10, 10, -10),
       //     5, 2, 0.8, 2, 3, ParticleGenerator::WATER_BLUE);
       // part_syst_2->addParticleGenerator(part_gen_2);
    }

    void update(double dt) override {
        // Lógica/Integración del alumno (por ejemplo, movimiento simple)
        //m_transform.p.y -= static_cast<float>(9.8 * dt);
        //if (p_gen_uniform)p_gen_uniform->integrate_gen(dt);
        //if (p_gen_normal)p_gen_normal->integrate_gen(dt);
        //if (p_gen_mist) p_gen_mist->integrate_gen(dt);
        //if (p_gen_waterfall) p_gen_waterfall->integrate_gen(dt);
        //if (p_gen_grav)p_gen_grav->integrate_gen(dt);
        //if (p_gen_grav_force)p_gen_grav_force->integrate_gen(dt);

        if(projectiles)projectiles->integrateSystem(dt);
        if(part_syst_1)part_syst_1->integrateSystem(dt);
        if(part_syst_2)part_syst_2->integrateSystem(dt);

        if (explosion) {
            explosion->addTime(dt);
        }
        
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        //if (key == 'r' || key == 'R') {
        //    m_transform.p = physx::PxVec3(0.0f, 10.0f, 0.0f); // Reset
        //}

        ////Disparar proyectil
        //if (key == 'p') {
        //    Camera* cam = GetCamera();
        //    projectiles->addProjectile(new Particle(projectiles, cam->getTransform().p, Vector3D(500, 500, 500) * Vector3D(cam->getDir()), 1, 0.6, true));
        //}

        ////Disparar proyectil cubico que vaya mas lento
        //if (key == 'P') {
        //    Camera* cam = GetCamera();
        //    projectiles->addProjectile(new Particle(projectiles, cam->getTransform().p, Vector3D(250, 250, 250) * Vector3D(cam->getDir()), 10, 0.6, true,
        //        physx::PxBoxGeometry(2.0f,2.0f,2.0f), Vector4(1, 1, 1, 1)));
        //}

        //if (key == 'b') {
        //    spring->setK(100);
        //    spring2->setK(100);
        //    anch_spring->setK(300);
        //}
        //if (key == 'B') {
        //    spring->setK(1);
        //    spring2->setK(1);
        //    anch_spring->setK(1);
        //}

        ////Cambiar estado de activo de la gravedad
        //if (key == 'g' || key == 'G') {
        //    grav_force->setActive(!grav_force->getActive());
        //}

        ////Cambiar el estado de activo del viento
        //if (key == 'h' || key == 'H') {
        //    wind_force->setActive(!wind_force->getActive());
        //}

        ////Cambiar el estado de activo del torbellino
        //if (key == 'j' || key == 'J') {
        //    twister->setActive(!twister->getActive());
        //}

        ////Cambiar el estado de activo de la explosion
        //if (key == 'E') {
        //    explosion->setActive(!explosion->getActive());
        //}


        ////Explotar
        //if (key == 'e') {
        //    explosion->explode();
        //}

        ////Activar/desactivar generadores de particulas
        //if (key == 'l') {
        //    part_syst_1->setGenActive(!part_syst_1->getGenActive());
        //}
        //if (key == 'L') {
        //    part_syst_2->setGenActive(!part_syst_2->getGenActive());
        //}

    }

    void cleanup() override {
        if (m_renderItem) {
            m_renderItem->release(); // Deregistra y destruye el item
            m_renderItem = nullptr;
        }
        if (projectiles) {
            delete projectiles;
        }
        if (part_syst_1) {
            delete part_syst_1;
        }
        if (part_syst_2) {
            delete part_syst_2;
        }
        if (grav_force) {
            delete grav_force;
        }
        if (wind_force) {
            delete wind_force;
        }
        if (twister) {
            delete twister;
        }
        if (explosion) {
            delete explosion;
        }
    }

private:
    physx::PxTransform m_transform;
    RenderItem* m_renderItem{ nullptr };
};