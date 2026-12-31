#pragma once

#include <string>
#include "PxPhysicsAPI.h"
#include "ParticleSystem.h"
#include "GravityForceGenerator.h"
#include "WindForceGenerator.h"
#include "TwisterGenerator.h"
#include "ExplosionGenerator.h"
#include "AnchoredSpringFG.h"
#include "BuoyancyForceGenerator.h"
#include "Practica5/SolidoRigido.h"
#include "Practica5/SistemaSolidoRigido.h"

// Clase base para las distintas escenas de la aplicación.
// Provee la interfaz mínima que debe implementar cualquier escena:
// inicialización, limpieza, actualización por frame y manejo de teclado.
class Scene {
public:
    // Construye la escena con un nombre identificador.
    explicit Scene(std::string name) : m_name(std::move(name)) {}
    virtual ~Scene() = default;

    // Inicializa recursos de la escena (físicos, gráficos, datos, ...).
    virtual void init() = 0;

    // Libera los recursos asignados en init().
    virtual void cleanup() = 0;

    // Actualiza la lógica de la escena.
    // dt: tiempo en segundos transcurrido desde la última actualización.
    virtual void update(double dt) = 0;

    // Manejo de pulsación de tecla.
    // Se recibe la tecla pulsada y la transformada de la cámara para
    // permitir respuestas dependientes de la orientación/posición de la cámara.
    // Método opcional que puede ser sobrescrito por escenas que lo necesiten.
    virtual void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {}

    // Devuelve el nombre identificador de la escena.
    [[nodiscard]] const std::string& getName() const { return m_name; }

    virtual void shootProjectile(float x, float y) {};

    virtual void passPhysics(PxPhysics* _phys, PxScene* _sc) {};

    bool getGameOver() { return game_over; }

protected:
    // Nombre de la escena (útil para identificarla en menús o logs).
    std::string m_name;

    ParticleGenerator* p_gen_uniform = nullptr;
    ParticleGenerator* p_gen_normal = nullptr;
    ParticleGenerator* p_gen_mist = nullptr;
    ParticleGenerator* p_gen_waterfall = nullptr;

    //Prac 3
    ParticleGenerator* p_gen_grav = nullptr;
    ParticleGenerator* p_gen_grav_force = nullptr;

    //Sistemas
    ParticleSystem* projectiles = nullptr;
    ParticleSystem* part_syst_1 = nullptr;
    ParticleSystem* part_syst_2 = nullptr;

    //Generadores de fuerzas
    GravityForceGenerator* grav_force = nullptr;
    WindForceGenerator* wind_force = nullptr;
    TwisterGenerator* twister = nullptr;
    ExplosionGenerator* explosion = nullptr;
    SpringForceGenerator* spring = nullptr;
    SpringForceGenerator* spring2 = nullptr;
    AnchoredSpringFG* anch_spring = nullptr;
    BuoyancyForceGenerator* buo = nullptr;

    bool game_over = false;

};