#include "Game.hpp"

#include <Core/Window.hpp>
#include <GLFW/glfw3.h>

namespace Game {
    void Init() {
        Window::Init(800, 600, "Test", true);
    }

    void Update() {
        Window::Update();
        if (Window::GetKeyPressed(GLFW_KEY_ESCAPE)) {
            Window::Close();
        }
    }

    void Render() {
        Window::Swap();
    }

    void Destroy() {
        Window::Destroy();
    }
}
