#pragma once
#include <GLFW/glfw3.h>
#include <iostream>
#include "Punto.h"
#include "imgui.h"
//globales
inline bool primerClick = true;
inline bool figuraLista = false;
inline Punto inicio;
inline Punto fin;
//llamado
inline void mouse_button_callback(
    GLFWwindow* window,
    int button,
    int action,
    int mods)
{
    if (ImGui::GetIO().WantCaptureMouse)
    {
        return;
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT &&
        action == GLFW_PRESS)
    {
        std::cout << "CLICK\n";

        double xpos, ypos;

        glfwGetCursorPos(window, &xpos, &ypos);

        int x = static_cast<int>((xpos - 400) / 10);
        int y = static_cast<int>((300 - ypos) / 10);

        std::cout << x << " , " << y << "\n";

        if (primerClick)
        {
            inicio = { x, y };

            primerClick = false;
        }
        else
        {
            fin = { x, y };

            primerClick = true;

            figuraLista = true;
        }
    }
}