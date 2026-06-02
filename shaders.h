#pragma once // permite que solo se emple una vez y no se duplique
const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec2 aPos;

uniform float pointSize;

void main()
{
    gl_PointSize = pointSize;

    gl_Position = vec4(aPos, 0.0, 1.0);
}
)";
const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

uniform vec3 ourColor;

void main()
{
    FragColor = vec4(ourColor, 1.0);
}
)";