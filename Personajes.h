#pragma once
#include "iostream"
#include "cmath"
#include "windows.h"
#include "Sprites.h"
#include "RenderSprite.h"

#define MAPA_COLS  42
#define MAPA_FILAS 22
#define VIDAS_MAX  3
#define NUM_RELIQUIAS 3

using namespace std;
using namespace System;

// ============================================================
//  Personajes.h
//  Jerarquia completa de clases con POO:
//    Personaje (base)
//    ├── Arqueologo
//    ├── Enemigo (base)
//    │   ├── Huaquero
//    │   ├── Traficante
//    │   └── Comprador
//    ├── Aliado
//    └── Recurso
// ============================================================

// ── Mapa de tiles (referencia) ───────────────────────────────
// '#' = pared, 'H' = escalera, '[' = estante, ' ' = libre
extern char mapaActual[MAPA_FILAS][MAPA_COLS];

// ============================================================
//  CLASE BASE: Personaje
//  Encapsula posicion, simbolo, sprite y estado activo.
//  mover() y actualizar() son virtuales → polimorfismo
// ============================================================
class Personaje {
protected:
    int x, y;               // posicion en el mapa
    char simbolo;           // caracter ASCII para render en mapa
    bool activo;
    int (*sprite)[SP_COLS]; // puntero a matriz de sprite 8x8

public:
    Personaje(int x, int y, char sim, int spr[SP_FILAS][SP_COLS]);
    virtual ~Personaje() {}

    // Getters — encapsulamiento
    int  getX()      const { return x; }
    int  getY()      const { return y; }
    char getSim()    const { return simbolo; }
    bool isActivo()  const { return activo; }
    void desactivar() { activo = false; }

    // Dibuja el sprite en posicion de consola (px, py)
    void renderSprite(int px, int py) const;

    // Movimiento con colision contra el mapa
    virtual void mover(int dx, int dy);

    // Comportamiento propio de cada subclase — polimorfismo
    virtual void actualizar() {}
};

// ============================================================
//  CLASE: Arqueologo (hereda Personaje)
//  WASD, vidas, recoger/entregar reliquias, respawn, boost
// ============================================================
class Arqueologo : public Personaje {
private:
    int  vidas;
    bool tieneReliquia;
    int  reliquiasEntregadas;
    int  spawnX, spawnY;
    bool boost;             // efecto activo del aliado

public:
    Arqueologo(int x, int y);

    // Getters
    int  getVidas()               const { return vidas; }
    bool getTieneReliquia()       const { return tieneReliquia; }
    int  getReliquiasEntregadas() const { return reliquiasEntregadas; }
    bool getBoost()               const { return boost; }

    // Setters
    void setBoost(bool b) { boost = b; }

    // Acciones
    void perderVida();
    void recogerReliquia();
    void entregarReliquia();
    void respawn();                    // vuelve al spawn y suelta reliquia
    bool gano() const;

    // Procesa tecla WASD
    void procesarTecla(char tecla);

    // actualizar() heredado — no hace nada extra para el jugador
    void actualizar() override {}
};

// ============================================================
//  CLASE BASE: Enemigo (hereda Personaje)
//  Agrega velocidad y deteccion de colision con el arqueologo
// ============================================================
class Enemigo : public Personaje {
protected:
    int dx, dy;        // direccion de movimiento
    int velocidad;     // ticks entre movimientos
    int frame;         // contador de ticks

public:
    Enemigo(int x, int y, char sim, int spr[SP_FILAS][SP_COLS],
        int dx, int dy, int vel);

    // Colision con el arqueologo
    bool colisionaCon(const Arqueologo& a) const;

    // actualizar() es virtual puro aqui — cada enemigo lo redefine
    void actualizar() override = 0;
};

// ============================================================
//  CLASE: Huaquero (hereda Enemigo)
//  Se mueve HORIZONTAL, rebota en paredes
// ============================================================
class Huaquero : public Enemigo {
public:
    Huaquero(int x, int y);
    void actualizar() override;
};

// ============================================================
//  CLASE: Traficante (hereda Enemigo)
//  Se mueve VERTICAL, rebota arriba/abajo
// ============================================================
class Traficante : public Enemigo {
public:
    Traficante(int x, int y);
    void actualizar() override;
};

// ============================================================
//  CLASE: Comprador (hereda Enemigo)
//  Movimiento MIXTO horizontal + saltos verticales periodicos
// ============================================================
class Comprador : public Enemigo {
private:
    int contadorY;
public:
    Comprador(int x, int y);
    void actualizar() override;
};

// ============================================================
//  CLASE: Aliado (hereda Personaje)
//  Estatico. Detecta proximidad y activa boost en el arqueologo
// ============================================================
class Aliado : public Personaje {
private:
    int radio;   // radio de efecto en celdas
public:
    Aliado(int x, int y);
    bool cercaDe(const Arqueologo& a) const;
    void actualizar() override {}  // no se mueve
};

// ============================================================
//  CLASE: Recurso — Reliquia (hereda Personaje)
//  Fija en el mapa. El arqueologo la recoge al tocarla.
// ============================================================
class Recurso : public Personaje {
private:
    bool recogido;
public:
    Recurso(int x, int y);
    bool isRecogido() const { return recogido; }
    void recoger();
    void actualizar() override {}  // no se mueve
};


