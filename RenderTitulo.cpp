#include "pch.h"
#include "RenderTitulo.h"

void RenderTitulo::aplicarColorTitulo(int indice) {
    switch (indice) {
    case 1: cout << "\033[38;2;255;184;0m";   break; // dorado  — SIPAN
    case 2: cout << "\033[38;2;26;138;120m";  break; // teal    — subtitulo
    case 3: cout << "\033[38;2;203;45;45m";   break; // rojo    — YOU WIN/LOST
    case 4: cout << "\033[38;2;240;240;240m"; break; // blanco
    case 0:
    default: cout << "\033[38;2;13;13;13m";   break; // negro
    }
}

// ── SIPAN: bloque DOBLE (letras grandes) ─────────────────────
void RenderTitulo::dibujarLetra(int letra[TIT_FILAS][TIT_COLS], int x, int y) {
    for (int f = 0; f < TIT_FILAS; f++) {
        Console::SetCursorPosition(x, y + f);
        for (int c = 0; c < TIT_COLS; c++) {
            int px = letra[f][c];
            aplicarColorTitulo(px);
            // Bloque doble = letras grandes y cuadradas
            cout << (px ? (char)219 : ' ') << (px ? (char)219 : ' ');
            cout << "\033[0m";
        }
    }
}

void RenderTitulo::dibujarTituloSIPAN(int x, int y) {
    int* letras[] = {
        (int*)LETRA_S,(int*)LETRA_I,(int*)LETRA_P,
        (int*)LETRA_A,(int*)LETRA_N
    };
    // 5 cols * 2 chars = 10 + 2 gap = 12 por letra → 5*12 = 60 total
    int charW = TIT_COLS * 2 + 2;
    for (int i = 0; i < 5; i++)
        dibujarLetra((int(*)[TIT_COLS])letras[i], x + i * charW, y);
}

// ── Subtitulo: bloque SIMPLE (letras pequeñas, caben en 90 cols) ─
// "EL TESORO ROBADO" con 1 char/pixel = 81 chars desde col 2 → col 83 ✓
void RenderTitulo::dibujarSubtitulo(int x, int y) {
    struct LetraSub { int* data; int cols; };
    LetraSub letras[] = {
        {(int*)SUB_E,4},{(int*)SUB_L,4},{(int*)SUB_SP,3},
        {(int*)SUB_T,5},{(int*)SUB_E,4},{(int*)SUB_S,4},
        {(int*)SUB_O,4},{(int*)SUB_R,5},{(int*)SUB_O,4},
        {(int*)SUB_SP,3},
        {(int*)SUB_R,5},{(int*)SUB_O,4},{(int*)SUB_B,4},
        {(int*)SUB_A,4},{(int*)SUB_D,4},{(int*)SUB_O,4},
    };
    int curX = x;
    for (auto& ls : letras) {
        for (int f = 0; f < SUB_FILAS; f++) {
            Console::SetCursorPosition(curX, y + f);
            for (int c = 0; c < ls.cols; c++) {
                int px = ls.data[f * ls.cols + c];
                aplicarColorTitulo(px);
                // Bloque SIMPLE = 1 solo char por pixel
                cout << (px ? (char)219 : ' ');
                cout << "\033[0m";
            }
        }
        curX += ls.cols + 1; // ancho + 1 gap
    }
}

void RenderTitulo::pantallaTitulo() {
    Console::Clear();

    // Marco DOS — 90 cols buffer, marco de col 0 a 89
    Console::SetCursorPosition(0, 0);
    cout << "\033[38;2;255;184;0m" << (char)201;
    for (int i = 0; i < 88; i++) cout << (char)205;
    cout << (char)187 << "\033[0m\n";

    for (int f = 1; f <= 36; f++) {
        Console::SetCursorPosition(0, f); cout << "\033[38;2;255;184;0m" << (char)186 << "\033[0m";
        Console::SetCursorPosition(89, f); cout << "\033[38;2;255;184;0m" << (char)186 << "\033[0m";
    }

    Console::SetCursorPosition(0, 37);
    cout << "\033[38;2;255;184;0m" << (char)200;
    for (int i = 0; i < 88; i++) cout << (char)205;
    cout << (char)188 << "\033[0m\n";

    // SIPAN centrado: 60 chars, inicio col 15 → llega a col 75 ✓
    dibujarTituloSIPAN(15, 3);

    // Subtitulo: inicio col 2 → llega hasta col 83 ✓
    dibujarSubtitulo(2, 15);

    // Textos
    Console::SetCursorPosition(10, 22);
    cout << "\033[38;2;200;200;200mRecupera las reliquias Mochica antes de que salgan del pais.\033[0m";

    Console::SetCursorPosition(36, 24);
    cout << "\033[38;2;150;150;150mPeru, 1987\033[0m";

    Console::SetCursorPosition(5, 26);
    cout << "\033[38;2;255;184;0m";
    for (int i = 0; i < 80; i++) cout << (char)196;
    cout << "\033[0m";

    Console::SetCursorPosition(15, 28);
    cout << "\033[38;2;255;184;0mControles: \033[38;2;255;255;255mW A S D\033[38;2;255;184;0m mover   \033[38;2;255;255;255mQ\033[38;2;255;184;0m salir\033[0m";

    Console::SetCursorPosition(30, 34);
    cout << "\033[38;2;0;255;150m[ ENTER ] para comenzar\033[0m";
}

// ── YOU WIN ──────────────────────────────────────────────────
void RenderTitulo::pantallaVictoria(int reputacion) {
    Console::Clear();

    // Matrices YOU WIN — 6 letras * 12 chars = 72, inicio col 8 → col 80 ✓
    int YY[7][5] = { {1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
    int OO[7][5] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    int UU[7][5] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    int WW[7][7] = { {1,0,0,0,0,0,1},{1,0,0,0,0,0,1},{1,0,0,1,0,0,1},{1,0,1,0,1,0,1},{1,0,1,0,1,0,1},{1,1,0,0,0,1,1},{1,0,0,0,0,0,1} };
    int II[7][5] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{1,1,1,1,1} };
    int NN[7][5] = { {1,0,0,0,1},{1,1,0,0,1},{1,0,1,0,1},{1,0,0,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };

    // Marco verde
    Console::SetCursorPosition(2, 2);
    cout << "\033[38;2;0;255;150m" << (char)201;
    for (int i = 0; i < 85; i++) cout << (char)205;
    cout << (char)187 << "\033[0m\n";
    for (int f = 3; f <= 28; f++) {
        Console::SetCursorPosition(2, f);  cout << "\033[38;2;0;255;150m" << (char)186 << "\033[0m";
        Console::SetCursorPosition(87, f); cout << "\033[38;2;0;255;150m" << (char)186 << "\033[0m";
    }
    Console::SetCursorPosition(2, 29);
    cout << "\033[38;2;0;255;150m" << (char)200;
    for (int i = 0; i < 85; i++) cout << (char)205;
    cout << (char)188 << "\033[0m\n";

    auto draw = [&](int* m, int rows, int cols, int x, int y, int r, int g, int b) {
        for (int f = 0; f < rows; f++) {
            Console::SetCursorPosition(x, y + f);
            for (int c = 0; c < cols; c++) {
                if (m[f * cols + c])
                    printf("\033[38;2;%d;%d;%dm%c%c\033[0m", r, g, b, (char)219, (char)219);
                else printf("  ");
            }
        }
        };

    draw((int*)YY, 7, 5, 8, 5, 0, 255, 150);
    draw((int*)OO, 7, 5, 22, 5, 0, 255, 150);
    draw((int*)UU, 7, 5, 36, 5, 0, 255, 150);
    draw((int*)WW, 7, 7, 50, 5, 0, 255, 150);
    draw((int*)II, 7, 5, 66, 5, 0, 255, 150);
    draw((int*)NN, 7, 5, 78, 5, 0, 255, 150);

    Console::SetCursorPosition(15, 16);
    cout << "\033[38;2;0;255;150mLas 3 reliquias estan a salvo!\033[0m";
    Console::SetCursorPosition(15, 18);
    cout << "\033[38;2;200;200;200mEl patrimonio Mochica fue protegido.\033[0m";
    Console::SetCursorPosition(15, 21);
    cout << "\033[38;2;255;184;0mReputacion final: " << reputacion << "\033[0m";
    Console::SetCursorPosition(25, 26);
    cout << "\033[38;2;150;150;150mPresiona cualquier tecla...\033[0m";
}

// ── YOU LOST ─────────────────────────────────────────────────
void RenderTitulo::pantallaDerrota(const char* razon) {
    Console::Clear();

    // YOU LOST — 7 letras * 12 = 84, inicio col 2 → col 86 ✓
    int YY[7][5] = { {1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
    int OO[7][5] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    int UU[7][5] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    int LL[7][4] = { {1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,1,1,1} };
    int SS[7][5] = { {0,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,0,0},{0,0,0,1,0},{0,0,0,1,0},{0,1,1,0,0} };
    int TT[7][5] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };

    // Marco rojo
    Console::SetCursorPosition(2, 2);
    cout << "\033[38;2;203;45;45m" << (char)201;
    for (int i = 0; i < 85; i++) cout << (char)205;
    cout << (char)187 << "\033[0m\n";
    for (int f = 3; f <= 28; f++) {
        Console::SetCursorPosition(2, f);  cout << "\033[38;2;203;45;45m" << (char)186 << "\033[0m";
        Console::SetCursorPosition(87, f); cout << "\033[38;2;203;45;45m" << (char)186 << "\033[0m";
    }
    Console::SetCursorPosition(2, 29);
    cout << "\033[38;2;203;45;45m" << (char)200;
    for (int i = 0; i < 85; i++) cout << (char)205;
    cout << (char)188 << "\033[0m\n";

    auto draw = [&](int* m, int rows, int cols, int x, int y) {
        for (int f = 0; f < rows; f++) {
            Console::SetCursorPosition(x, y + f);
            for (int c = 0; c < cols; c++) {
                if (m[f * cols + c])
                    printf("\033[38;2;203;45;45m%c%c\033[0m", (char)219, (char)219);
                else printf("  ");
            }
        }
        };

    // YOU: col 4, LOST: col 40
    draw((int*)YY, 7, 5, 4, 5);
    draw((int*)OO, 7, 5, 16, 5);
    draw((int*)UU, 7, 5, 28, 5);
    draw((int*)LL, 7, 4, 40, 5);
    draw((int*)OO, 7, 5, 50, 5);
    draw((int*)SS, 7, 5, 62, 5);
    draw((int*)TT, 7, 5, 74, 5);  // 74+10=84 ✓

    Console::SetCursorPosition(10, 16);
    cout << "\033[38;2;255;80;80m" << razon << "\033[0m";
    Console::SetCursorPosition(10, 18);
    cout << "\033[38;2;200;200;200mLas reliquias cayeron en manos del trafico ilicito...\033[0m";
    Console::SetCursorPosition(25, 26);
    cout << "\033[38;2;150;150;150mPresiona cualquier tecla...\033[0m";
}