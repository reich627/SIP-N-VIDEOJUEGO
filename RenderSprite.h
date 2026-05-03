#pragma once
#include "iostream"
#include "windows.h"
#include "Sprites.h"

using namespace std;
using namespace System;

// ============================================================
//  RenderSprite.h
//  Renderiza matrices de sprites en consola con colores ANSI
//  Misma arquitectura que Render.h
// ============================================================
class RenderSprite {
public:
    // Traduce indice de color → escape ANSI RGB
    static void aplicarColor(int indice);

    // Dibuja un sprite 8x8 en posicion (x, y) de consola
    static void dibujarSprite(int sprite[SP_FILAS][SP_COLS], int x, int y);

    // Dibuja todos los sprites juntos (pantalla de preview)
    static void mostrarTodosSprites();
};


