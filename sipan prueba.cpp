#include "pch.h"
#include "conio.h"
#include "HUD_Mapa.h"
#include "RenderSprite.h"
#include "RenderTitulo.h"

using namespace std;
using namespace System;

int main() {
    // Activar ANSI
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    // Codepage 437 — permite (char)219 bloque, (char)201 marco, (char)3 corazon
    SetConsoleOutputCP(437);
    SetConsoleCP(437);

    // Consola: 90 cols exactas (subtitulo llega hasta col 83, marco hasta 89)
    Console::CursorVisible = false;
    Console::SetBufferSize(90, 50);
    Console::SetWindowSize(90, 50);

    // ── Pantalla de titulo ────────────────────────────────────
    RenderTitulo::pantallaTitulo();

    char c = 0;
    while (c != '\r' && c != '\n' && c != 'q' && c != 'Q')
        c = _getch();
    if (c == 'q' || c == 'Q') return 0;

    // ── Nivel 1: Huaca Mochica ────────────────────────────────
    NivelHuaca* huaca = new NivelHuaca();
    huaca->inicializar();

    // Jugador empieza en piso 1
    Mapa* mapa = new Mapa(huaca, 5, MAPA_FILAS - 2);

    // Reliquias: una por piso
    mapa->agregarReliquia(22, MAPA_FILAS - 2);  // piso 1
    mapa->agregarReliquia(20, 10);              // piso 2
    mapa->agregarReliquia(15, 3);               // piso 3

    // Enemigos
    mapa->agregarEnemigo(new Huaquero(15, MAPA_FILAS - 2));
    mapa->agregarEnemigo(new Huaquero(28, 10));
    mapa->agregarEnemigo(new Traficante(35, 4));
    mapa->agregarEnemigo(new Comprador(32, 10));

    // Aliado estatico
    mapa->setAliado(new Aliado(MAPA_COLS - 3, MAPA_FILAS - 2));

    // ── Bucle principal ───────────────────────────────────────
    int   tiempoRestante = TIEMPO_LIM;
    DWORD inicio = GetTickCount();
    bool  corriendo = true;
    const char* razon = "";

    while (corriendo) {
        char tecla = 0;
        if (_kbhit()) {
            tecla = _getch();
            if (tecla == 'q' || tecla == 'Q') break;
        }

        mapa->actualizar(tecla);

        tiempoRestante = TIEMPO_LIM -
            (int)((GetTickCount() - inicio) / 1000);

        Console::Clear();
        mapa->render(tiempoRestante);

        if (mapa->gano()) {
            Sleep(500);
            RenderTitulo::pantallaVictoria(mapa->getReputacion());
            corriendo = false;
        }
        else if (mapa->perdio()) {
            razon = "Perdiste todas tus vidas.";
            Sleep(500);
            RenderTitulo::pantallaDerrota(razon);
            corriendo = false;
        }
        else if (tiempoRestante <= 0) {
            razon = "Se acabo el tiempo!";
            Sleep(500);
            RenderTitulo::pantallaDerrota(razon);
            corriendo = false;
        }

        Sleep(100);  // ~10 FPS
    }

    Console::SetCursorPosition(0, 42);
    cout << "\n  Presiona cualquier tecla para salir...\n";
    _getch();

    delete mapa;
    delete huaca;
    return 0;
}