#include "SceneManager.h"
#include <iostream>


#define _USE_MATH_DEFINES
#include <math.h>



// Solicita el cambio de escena. Si el nombre no está registrado, se escribe
// un error en stderr y la solicitud se ignora.
void SceneManager::changeScene(const std::string& name) {
    if (m_factories.find(name) == m_factories.end()) {
        std::cerr << "[SceneManager Error] Escena no registrada: " << name << "\n";
        return;
    }
    m_pendingSceneName = name;
    m_hasPendingChange = true;
}

// Realiza la transición a la escena pendiente: limpia la escena actual,
// crea la nueva usando la fábrica y la inicializa.
void SceneManager::applyPendingSceneChange() {
    if (!m_hasPendingChange) return;

    if (m_currentScene) {
        m_currentScene->cleanup();
    }

    m_currentScene = m_factories[m_pendingSceneName]();
    if (m_currentScene) {
        m_currentScene->init();
        std::cout << "[SceneManager] Escena cargada: " << m_pendingSceneName << "\n";
    }

    m_hasPendingChange = false;
    m_pendingSceneName.clear();
}

// Llamada por frame: aplica el cambio pendiente antes de actualizar la escena
// para evitar modificar la escena mientras está siendo usada.
void SceneManager::update(double dt) {
    if (m_hasPendingChange) {
        applyPendingSceneChange();
    }

    if (m_currentScene) {
        m_currentScene->update(dt);
    }
}

// Reenvía eventos de teclado a la escena actual. Mantener este método simple
// permite centralizar atajos globales si se desea en el futuro.
void SceneManager::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
    // Teclas globales de navegación entre prácticas

    //if (key == 'V') {
    //    changeScene("EscenaVacia");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}

    switch (key) {
    case '0':
        //std::cout << "change" << std::endl;
        changeScene("EscenaJuego");
        break;
    }

    // Si no es una tecla de navegación global, se la pasamos a la escena activa
    if (m_currentScene != nullptr) {
        m_currentScene->keyPress(key, cameraTransform);
    }
}

void SceneManager::handleMouseCallback(int x, int y)
{
    float width = glutGet(GLUT_WINDOW_WIDTH);
    float height = glutGet(GLUT_WINDOW_HEIGHT);
    
    Vector3D diff = Vector3D(0, 0, 0) - Vector3D(10, 0, 0);
    float diffMod = diff.magnitude();
    Vector3D w = diff / diffMod;
    
    Vector3D mult = Vector3D(0, 1, 0) * w;
    Vector3D u = mult / mult;

    Vector3D v = w * u;

    float alfa = 2 * ((x + 0.5) / width) - 1;
    float beta = 1 - 2 * ((y + 0.5) / height);

    float aspectRatio = x / y;

    double fovy = M_PI / 3;

    Vector3D direction = u*(alfa * aspectRatio * tan(fovy / 2)) + (v - w)*(beta * tan(fovy / 2));
    direction = direction.normalize();

    m_currentScene->shootProjectile(direction, x, y);
}
