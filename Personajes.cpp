#include "pch.h"
#include "Personajes.h"

// Mapa global (definido en Mapas.cpp o main)
char mapaActual[MAPA_FILAS][MAPA_COLS];

// ============================================================
//  Personaje (base)
// ============================================================
Personaje::Personaje(int x, int y, char sim, int spr[SP_FILAS][SP_COLS])
    : x(x), y(y), simbolo(sim), activo(true), sprite(spr) {
}

void Personaje::renderSprite(int px, int py) const {
    if (sprite)
        RenderSprite::dibujarSprite(sprite, px, py);
}

void Personaje::mover(int dx, int dy) {
    int nx = x + dx;
    int ny = y + dy;
    // Colision: solo avanza si la celda destino no es pared
    if (ny >= 0 && ny < MAPA_FILAS &&
        nx >= 0 && nx < MAPA_COLS &&
        mapaActual[ny][nx] != '#') {
        x = nx;
        y = ny;
    }
}

// ============================================================
//  Arqueologo
// ============================================================
Arqueologo::Arqueologo(int x, int y)
    : Personaje(x, y, '@', SPR_ARQUEOLOGO),
    vidas(VIDAS_MAX),
    tieneReliquia(false),
    reliquiasEntregadas(0),
    spawnX(x), spawnY(y),
    boost(false) {
}

void Arqueologo::perderVida() {
    if (vidas > 0) vidas--;
}

void Arqueologo::recogerReliquia() {
    tieneReliquia = true;
}

void Arqueologo::entregarReliquia() {
    if (tieneReliquia) {
        tieneReliquia = false;
        reliquiasEntregadas++;
    }
}

void Arqueologo::respawn() {
    x = spawnX;
    y = spawnY;
    tieneReliquia = false;
}

bool Arqueologo::gano() const {
    return reliquiasEntregadas >= NUM_RELIQUIAS;
}

void Arqueologo::procesarTecla(char tecla) {
    int dx = 0, dy = 0;
    if (tecla == 'w' || tecla == 'W') dy = -1;
    else if (tecla == 's' || tecla == 'S') dy = 1;
    else if (tecla == 'a' || tecla == 'A') dx = -1;
    else if (tecla == 'd' || tecla == 'D') dx = 1;
    if (dx != 0 || dy != 0)
        mover(dx, dy);
}

// ============================================================
//  Enemigo (base)
// ============================================================
Enemigo::Enemigo(int x, int y, char sim, int spr[SP_FILAS][SP_COLS],
    int dx, int dy, int vel)
    : Personaje(x, y, sim, spr),
    dx(dx), dy(dy), velocidad(vel), frame(0) {
}

bool Enemigo::colisionaCon(const Arqueologo& a) const {
    return activo && a.isActivo() &&
        x == a.getX() && y == a.getY();
}

// ============================================================
//  Huaquero — movimiento horizontal
// ============================================================
Huaquero::Huaquero(int x, int y)
    : Enemigo(x, y, 'X', SPR_HUAQUERO, 1, 0, 4) {
}

void Huaquero::actualizar() {
    if (++frame < velocidad) return;
    frame = 0;
    int nx = x + dx;
    // Rebota en paredes o bordes
    if (nx <= 0 || nx >= MAPA_COLS - 1 || mapaActual[y][nx] == '#')
        dx = -dx;
    else
        x = nx;
}

// ============================================================
//  Traficante — movimiento vertical
// ============================================================
Traficante::Traficante(int x, int y)
    : Enemigo(x, y, 'T', SPR_TRAFICANTE, 0, 1, 5) {
}

void Traficante::actualizar() {
    if (++frame < velocidad) return;
    frame = 0;
    int ny = y + dy;
    if (ny <= 0 || ny >= MAPA_FILAS - 1 || mapaActual[ny][x] == '#')
        dy = -dy;
    else
        y = ny;
}

// ============================================================
//  Comprador — movimiento mixto
// ============================================================
Comprador::Comprador(int x, int y)
    : Enemigo(x, y, 'C', SPR_COMPRADOR, 1, 0, 3),
    contadorY(0) {
}

void Comprador::actualizar() {
    if (++frame < velocidad) return;
    frame = 0;

    // Cada 8 ticks cambia direccion vertical (impredecible)
    if (++contadorY % 8 == 0) dy = -dy;

    int nx = x + dx;
    int ny = y + dy;

    if (nx <= 0 || nx >= MAPA_COLS - 1 || mapaActual[y][nx] == '#')
        dx = -dx;
    else
        x = nx;

    if (ny > 0 && ny < MAPA_FILAS - 1 && mapaActual[ny][x] != '#')
        y = ny;
}

// ============================================================
//  Aliado — estatico, detecta proximidad
// ============================================================
Aliado::Aliado(int x, int y)
    : Personaje(x, y, 'A', SPR_ALIADO), radio(3) {
}

bool Aliado::cercaDe(const Arqueologo& a) const {
    int distX = abs(x - a.getX());
    int distY = abs(y - a.getY());
    return (distX <= radio && distY <= radio);
}

// ============================================================
//  Recurso — reliquia fija
// ============================================================
Recurso::Recurso(int x, int y)
    : Personaje(x, y, '$', SPR_RELIQUIA), recogido(false) {
}

void Recurso::recoger() {
    recogido = true;
    activo = false;
}

