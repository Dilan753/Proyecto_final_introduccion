#pragma once

#include <vector>
#include "Punto.h"

// =====================================
// CIRCULO NORMAL
// =====================================

inline std::vector<Punto> BresenhamCirculo(
    int xc,
    int yc,
    int r)
{
    std::vector<Punto> puntos;

    int x = 0;
    int y = r;

    int d = 3 - 2 * r;

    while (y >= x)
    {
        puntos.push_back({ xc + x, yc + y });
        puntos.push_back({ xc - x, yc + y });

        puntos.push_back({ xc + x, yc - y });
        puntos.push_back({ xc - x, yc - y });

        puntos.push_back({ xc + y, yc + x });
        puntos.push_back({ xc - y, yc + x });

        puntos.push_back({ xc + y, yc - x });
        puntos.push_back({ xc - y, yc - x });

        x++;

        if (d > 0)
        {
            y--;

            d = d + 4 * (x - y) + 10;
        }
        else
        {
            d = d + 4 * x + 6;
        }
    }

    return puntos;
}

// =====================================
// LINEA HORIZONTAL
// =====================================

inline void dibujarLineaHorizontal(
    std::vector<Punto>& puntos,
    int x1,
    int x2,
    int y)
{
    for (int x = x1; x <= x2; x++)
    {
        puntos.push_back({ x, y });
    }
}

// =====================================
// CIRCULO RELLENO
// =====================================

inline std::vector<Punto> BresenhamCirculoRelleno(
    int xc,
    int yc,
    int r)
{
    std::vector<Punto> puntos;

    int x = 0;
    int y = r;

    int d = 3 - 2 * r;

    while (y >= x)
    {
        // Parte superior e inferior
        dibujarLineaHorizontal(
            puntos,
            xc - x,
            xc + x,
            yc + y
        );

        dibujarLineaHorizontal(
            puntos,
            xc - x,
            xc + x,
            yc - y
        );

        // Laterales
        dibujarLineaHorizontal(
            puntos,
            xc - y,
            xc + y,
            yc + x
        );

        dibujarLineaHorizontal(
            puntos,
            xc - y,
            xc + y,
            yc - x
        );

        x++;

        if (d > 0)
        {
            y--;

            d = d + 4 * (x - y) + 10;
        }
        else
        {
            d = d + 4 * x + 6;
        }
    }

    return puntos;
}