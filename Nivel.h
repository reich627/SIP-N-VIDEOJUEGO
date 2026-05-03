#pragma once
#include "iostream"
#include "vector"
#include "windows.h"
#include "Personajes.h"

using namespace std;
using namespace System;

// ============================================================
//  Nivel.h
//  Clase base Nivel + NivelHuaca (Templo Mochica 3 pisos)
// ============================================================

// ============================================================
//  CLASE BASE: Nivel
//  Gestiona el mapa ASCII y su inicializacion
// ============================================================
class Nivel {
protected:
    char  mapa[MAPA_FILAS][MAPA_COLS];
    int   ancho, alto;
    const char* nombre;

public:
    Nivel(int ancho, int alto, const char* nombre);
    virtual ~Nivel() {}

    void copiarMapaGlobal();       // sincroniza con mapaActual[][]
    const char* getNombre() const { return nombre; }
    char getCelda(int f, int c) { return mapa[f][c]; }

    void dibujarBordes();
    virtual void inicializar() = 0;  // abstracto
};

// ============================================================
//  CLASE: NivelHuaca (hereda Nivel)
//  Templo Mochica: 3 pisos verticales con escaleras y estantes
// ============================================================
class NivelHuaca : public Nivel {
public:
    NivelHuaca();
    void inicializar() override;
};

