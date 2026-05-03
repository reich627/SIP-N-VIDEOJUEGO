#include "pch.h"
#include "Nivel.h"
#include "string.h"

// ============================================================
//  Nivel (base)
// ============================================================
Nivel::Nivel(int ancho, int alto, const char* nombre)
    : ancho(ancho), alto(alto), nombre(nombre) {
    // Inicializar todo con espacios
    for (int f = 0; f < alto; f++)
        for (int c = 0; c < ancho; c++)
            mapa[f][c] = ' ';
}

void Nivel::copiarMapaGlobal() {
    for (int f = 0; f < MAPA_FILAS; f++)
        for (int c = 0; c < MAPA_COLS; c++)
            mapaActual[f][c] = mapa[f][c];
}

void Nivel::dibujarBordes() {
    for (int c = 0; c < ancho; c++) {
        mapa[0][c] = '#';
        mapa[alto - 1][c] = '#';
    }
    for (int f = 0; f < alto; f++) {
        mapa[f][0] = '#';
        mapa[f][ancho - 1] = '#';
    }
}

// ============================================================
//  NivelHuaca — Templo Mochica 3 pisos
// ============================================================
NivelHuaca::NivelHuaca()
    : Nivel(MAPA_COLS, MAPA_FILAS, "N1 - Huaca Mochica") {
}

void NivelHuaca::inicializar() {
    dibujarBordes();

    // ── Piso 2 (fila 7): pared horizontal con huecos para escalera ──
    for (int c = 1; c < MAPA_COLS - 1; c++)
        if (c != 8 && c != 9)
            mapa[7][c] = '#';

    // ── Piso 3 (fila 14): segunda pared con huecos ──
    for (int c = 1; c < MAPA_COLS - 1; c++)
        if (c != 30 && c != 31)
            mapa[14][c] = '#';

    // ── Escaleras (H) ──
    mapa[7][8] = 'H';
    mapa[7][9] = 'H';
    mapa[14][30] = 'H';
    mapa[14][31] = 'H';

    // ── Estante en piso 1 — zona segura de entrega ──
    for (int c = 3; c <= 6; c++)
        mapa[MAPA_FILAS - 2][c] = '[';

    // ── Aliado fijo cerca del estante ──
    mapa[MAPA_FILAS - 2][MAPA_COLS - 4] = 'A';

    // Sincronizar con el mapa global
    copiarMapaGlobal();
}

