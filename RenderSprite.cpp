#include "pch.h"
#include "RenderSprite.h"

// ============================================================
//  RenderSprite.cpp
//  Paleta de 22 colores indexados — igual que renderMapCell
//  en Render.cpp pero para sprites de personajes
// ============================================================

void RenderSprite::aplicarColor(int indice) {
    switch (indice) {
        // ── Arqueologa ──
    case  1: cout << "\033[38;2;20;138;120m";  break; // teal oscuro
    case  2: cout << "\033[38;2;20;138;120m";  break; // teal claro
    case  3: cout << "\033[38;2;251;228;213m"; break; // piel salmon
    case  4: cout << "\033[38;2;11;94;82m";    break; // teal muy oscuro

        // ── Huaquero ──
    case  5: cout << "\033[38;2;203;45;45m";   break; // rojo vivo
    case  6: cout << "\033[38;2;139;0;0m";     break; // rojo oscuro
    case  7: cout << "\033[38;2;244;176;131m"; break; // piel roja

        // ── Traficante ──
    case  8: cout << "\033[38;2;123;63;0m";    break; // marron sombrero
    case  9: cout << "\033[38;2;224;128;32m";  break; // naranja vivo
    case 10: cout << "\033[38;2;160;80;16m";   break; // naranja cafe/botas

        // ── Comprador ──
    case 11: cout << "\033[38;2;240;239;239m"; break; // gris claro/cara
    case 12: cout << "\033[38;2;123;45;139m";  break; // morado cuerpo
    case 13: cout << "\033[38;2;74;16;96m";    break; // morado oscuro base
    case 14: cout << "\033[38;2;255;184;0m";   break; // dorado detalle

        // ── Aliado ──
    case 15: cout << "\033[38;2;123;63;0m";    break; // marron sombrero (=8)
    case 16: cout << "\033[38;2;212;169;106m"; break; // arena/dorado cuerpo
    case 17: cout << "\033[38;2;31;111;171m";  break; // azul zapatos

        // ── Reliquia ──
    case 18: cout << "\033[38;2;204;136;0m";   break; // dorado oscuro marco ext
    case 19: cout << "\033[38;2;255;184;0m";   break; // dorado claro marco int
    case 20: cout << "\033[38;2;93;173;226m";  break; // azul claro anillo
    case 21: cout << "\033[38;2;26;111;168m";  break; // azul oscuro centro

        // ── Vacio / negro ──
    case  0:
    default:
        cout << "\033[38;2;13;13;13m";
        break;
    }
}

void RenderSprite::dibujarSprite(int sprite[SP_FILAS][SP_COLS], int x, int y) {
    for (int f = 0; f < SP_FILAS; f++) {
        // Posicionar cursor en la fila correspondiente
        Console::SetCursorPosition(x, y + f);
        for (int c = 0; c < SP_COLS; c++) {
            int indice = sprite[f][c];
            aplicarColor(indice);
            // Caracter bloque solido — mismo que Render.cpp
            if (indice == 0)
                cout << "  ";       // vacio: dos espacios
            else
                cout << (char)219 << (char)219;   // bloque doble para cuadrado
            cout << "\033[0m";
        }
    }
}

void RenderSprite::mostrarTodosSprites() {
    // Nombres de personajes
    const char* nombres[] = {
        "ARQUEOLOGA (@)",
        "HUAQUERO   (X)",
        "TRAFICANTE (T)",
        "COMPRADOR  (C)",
        "ALIADO     (A)",
        "RELIQUIA   ($)"
    };

    int* sprites[] = {
        (int*)SPR_ARQUEOLOGO,
        (int*)SPR_HUAQUERO,
        (int*)SPR_TRAFICANTE,
        (int*)SPR_COMPRADOR,
        (int*)SPR_ALIADO,
        (int*)SPR_RELIQUIA
    };

    // Mostrar en fila horizontal, separados por 2 columnas
    int xBase = 2;
    int yBase = 3;
    int separacion = SP_COLS * 2 + 4;  // ancho sprite + gap

    for (int i = 0; i < 6; i++) {
        int xPos = xBase + i * separacion;

        // Etiqueta arriba
        Console::SetCursorPosition(xPos, yBase - 1);
        cout << "\033[38;2;255;184;0m" << nombres[i] << "\033[0m";

        // Dibujar sprite
        dibujarSprite((int(*)[SP_COLS])sprites[i], xPos, yBase);
    }
}

