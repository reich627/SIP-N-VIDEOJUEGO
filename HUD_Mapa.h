#pragma once
#include "iostream"
#include "vector"
#include "windows.h"
#include "Personajes.h"
#include "Nivel.h"

using namespace std;
using namespace System;

#define TIEMPO_LIM 60

// ============================================================
//  HUD.h
//  Muestra vidas (corazones), tiempo, reliquias y reputacion
// ============================================================
class HUD {
public:
    static void mostrar(const Arqueologo& arq, int tiempo,
        int reputacion, const char* nivel);
};

// ============================================================
//  Mapa.h
//  Controlador principal del bucle de juego:
//  - Gestiona jugador, enemigos, reliquias y aliado
//  - Detecta colisiones y condiciones de fin
//  - Renderiza el estado completo en consola
// ============================================================
class Mapa {
private:
    Nivel* nivel;
    Arqueologo           jugador;
    vector<Enemigo*>     enemigos;
    vector<Recurso>      reliquias;
    Aliado* aliado;
    int                  reputacion;

public:
    Mapa(Nivel* niv, int px, int py);
    ~Mapa();

    void agregarEnemigo(Enemigo* e);
    void agregarReliquia(int x, int y);
    void setAliado(Aliado* a);

    int  getReputacion() const { return reputacion; }

    // Procesa un tick: tecla del jugador + logica de juego
    void actualizar(char tecla);

    // Renderiza mapa + entidades + HUD
    void render(int tiempoRestante) const;

    // Condiciones de fin
    bool gano()   const;
    bool perdio() const;
};

