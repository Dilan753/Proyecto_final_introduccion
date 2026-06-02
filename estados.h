#pragma once

// =========================
// Herramientas disponibles
// =========================

enum Herramienta
{
    LINEA,
    CIRCULO,
    CIRCULO_RELLENO
};

// =========================
// Estado global actual
// =========================

inline Herramienta herramientaActual = LINEA;