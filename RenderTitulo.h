#pragma once
#include "iostream"
#include "windows.h"
#include "Titulo.h"

using namespace std;
using namespace System;

// ============================================================
//  RenderTitulo.h
//  Dibuja las matrices del titulo en consola con colores ANSI
//  Misma arquitectura que RenderSprite.h
// ============================================================
class RenderTitulo {
public:
    // Traduce indice → color ANSI (paleta del titulo)
    static void aplicarColorTitulo(int indice);

    // Dibuja una letra 9x5 del titulo en posicion (x, y)
    static void dibujarLetra(int letra[TIT_FILAS][TIT_COLS], int x, int y);

    // Dibuja el titulo completo "SIPAN" centrado en y
    static void dibujarTituloSIPAN(int x, int y);

    // Dibuja el subtitulo "EL TESORO ROBADO"
    static void dibujarSubtitulo(int x, int y);

    // Dibuja la pantalla de titulo completa
    static void pantallaTitulo();

    // Pantalla de victoria
    static void pantallaVictoria(int reputacion);

    // Pantalla de derrota
    static void pantallaDerrota(const char* razon);
};


