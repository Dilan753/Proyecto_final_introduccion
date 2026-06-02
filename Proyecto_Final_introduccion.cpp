#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>
#include "bresenham.h"
#include "circulo.h"
#include "shaders.h"
#include "entradas.h"
#include "estados.h"
#include "colores.h"
#include "tamano.h"
#include "figura.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

int main()
{
    // =========================
    // Inicializar GLFW
    // =========================

    if (!glfwInit())
    {
        std::cout << "Error iniciando GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(
        800,
        600,
        "Ventana proyecto",
        NULL,
        NULL

    );

    if (!window)
    {
        std::cout << "Error creando ventana\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    
    glfwSetMouseButtonCallback(
        window,
        mouse_button_callback
    );
    // =========================
    // Inicializar GLAD
    // =========================

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Error inicializando GLAD\n";
        return -1;
    }

    glEnable(GL_PROGRAM_POINT_SIZE);

    // =========================
// Inicializar ImGui
// =========================

    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);

    ImGui_ImplOpenGL3_Init("#version 330");

    // =========================
    // Crear shaders
    // =========================

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // =========================
    // Generar puntos
    // =========================

    std::vector<Figura> figuras;

    bool zPresionada = false;

    // =========================
    // Crear VAO y VBO
    // =========================

    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER,0,nullptr,GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2 * sizeof(float),(void*)0);

    glEnableVertexAttribArray(0);

    // =========================
    // Loop principal
    // =========================

    while (!glfwWindowShouldClose(window))
    {
        // =========================
        // Nuevo frame ImGui
        // =========================

        ImGui_ImplOpenGL3_NewFrame();

        ImGui_ImplGlfw_NewFrame();

        ImGui::NewFrame();
        ImGui::Begin("Herramientas");

        ImGui::Text("dibujo");

        // =========================
        // Herramientas
        // =========================

        if (ImGui::Button("Linea"))
        {
            herramientaActual = LINEA;
        }

        if (ImGui::Button("Circulo"))
        {
            herramientaActual = CIRCULO;
        }

        if (ImGui::Button("Circulo relleno"))
        {
            herramientaActual = CIRCULO_RELLENO;
        }

        ImGui::ColorEdit3(
            "Color",
            colorActual
        );
        
        ImGui::SliderFloat(
            "Tamano punto",
            &tamanoPunto,
            5.0f,
            30.0f
        );

        ImGui::End();
        if (figuraLista)
        {
            figuraLista = false;

            Figura nuevaFigura;

            nuevaFigura.color[0] = colorActual[0];
            nuevaFigura.color[1] = colorActual[1];
            nuevaFigura.color[2] = colorActual[2];

            nuevaFigura.tamano = tamanoPunto;

            // =========================
            // LINEA
            // =========================

            if (herramientaActual == LINEA)
            {
                auto linea = Bresenham(
                    inicio.x,
                    inicio.y,
                    fin.x,
                    fin.y
                );

                for (auto& p : linea)
                {
                    float x = p.x / 50.0f;
                    float y = p.y / 50.0f;

                    nuevaFigura.vertices.push_back(x);
                    nuevaFigura.vertices.push_back(y);
                }
            }

            // =========================
           // CIRCULO
           // =========================

            if (herramientaActual == CIRCULO)
            {
                int dx = fin.x - inicio.x;
                int dy = fin.y - inicio.y;

                int radio = static_cast<int>(
                    sqrt(dx * dx + dy * dy)
                    );

                auto circulo = BresenhamCirculo(
                    inicio.x,
                    inicio.y,
                    radio
                );

                for (auto& p : circulo)
                {
                    float x = p.x / 50.0f;
                    float y = p.y / 50.0f;

                    nuevaFigura.vertices.push_back(x);
                    nuevaFigura.vertices.push_back(y);
                }
            }

            // =========================
            // CIRCULO_RELLENO
            // =========================

            if (herramientaActual == CIRCULO_RELLENO)
            {
                int dx = fin.x - inicio.x;
                int dy = fin.y - inicio.y;

                int radio = static_cast<int>(
                    sqrt(dx * dx + dy * dy)
                    );

                auto circulo = BresenhamCirculoRelleno(
                    inicio.x,
                    inicio.y,
                    radio
                );

                for (auto& p : circulo)
                {
                    float x = p.x / 50.0f;
                    float y = p.y / 50.0f;

                    nuevaFigura.vertices.push_back(x);
                    nuevaFigura.vertices.push_back(y);
                }
            }

            figuras.push_back(nuevaFigura);
        }


        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        {
            if (!zPresionada)
            {
                if (!figuras.empty())
                {
                    figuras.pop_back();
                }

                zPresionada = true;
            }
        }
        else
        {
            zPresionada = false;
        }

        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        {
            figuras.clear();
        }

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glBindVertexArray(VAO);

        int vertexColorLocation =
            glGetUniformLocation(shaderProgram, "ourColor");

        int pointSizeLocation =
            glGetUniformLocation(shaderProgram, "pointSize");

        for (auto& figura : figuras)
        {
            glUniform3f(
                vertexColorLocation,
                
                figura.color[0],
                figura.color[1],
                figura.color[2]
            );

            glUniform1f(
                pointSizeLocation,
                figura.tamano
            );

            glBindBuffer(GL_ARRAY_BUFFER, VBO);

            glBufferData(GL_ARRAY_BUFFER,figura.vertices.size() * sizeof(float),figura.vertices.data(),GL_DYNAMIC_DRAW);

            glDrawArrays(GL_POINTS,0,(GLsizei)(figura.vertices.size() / 2));
        }
        ImGui::Render();

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // =========================
    // Cleanup
    // =========================

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    ImGui_ImplOpenGL3_Shutdown();

    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();
    glfwTerminate();

    return 0;
}