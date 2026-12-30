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
        m_currentScene->passPhysics(physics, scene);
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
    std::cout << "keySCeneMng" << std::endl;
    //if (key == 'V') {
    //    changeScene("EscenaVacia");
    //    return; // Consumimos el evento para que no interfiera con la escena
    //}
    //else if (key == ' ') {
    //    changeScene("EscenaJuego");
    //    return;
    //}

    // Si no es una tecla de navegación global, se la pasamos a la escena activa
    if (m_currentScene != nullptr) {
        m_currentScene->keyPress(key, cameraTransform);
    }
}

void SceneManager::handleMouseCallback(int x, int y)
{
    float width = glutGet(GLUT_WINDOW_WIDTH);
    float height = glutGet(GLUT_WINDOW_HEIGHT);

    Camera* cam = GetCamera();
    
    Vector3D diff = cam->getEye() - cam->getDir();
    float diffMod = diff.magnitude();
    Vector3D w = diff / diffMod;
    
    Vector3D mult= Vector3D(0, 1, 0).cross(w);
    Vector3D u = mult;

    Vector3D v = w * u;

    float alfa = 2 * (x / width) - 1;
    float beta = 1 - 2 * (y / height);

    float aspectRatio = width / height;

    double fovy = M_PI / 3;

    //std::cout << "u: {" << u.x << " " << u.y << " " << u.z << "}" << std::endl;
    //std::cout << "v: {" << v.x << " " << v.y << " " << v.z << "}" << std::endl;
    //std::cout << "w: {" << w.x << " " << w.y << " " << w.z << "}" << std::endl;
    //std::cout << "alfa: " << alfa << std::endl;
    //std::cout << "beta: " << beta << std::endl;

    m_currentScene->shootProjectile(alfa* aspectRatio * tanf(fovy / 2), beta* tanf(fovy / 2));
}
