#pragma once
#include "windows.h"
#include "iostream"
using namespace std;
using namespace System;

// ============================================================
//  SIPAN: El Tesoro Robado
//  Sprites.h — Paleta de colores y matrices 8x8 de personajes
//  Mismo sistema de indices que Render/Mapas
// ============================================================

// Dimensiones de cada sprite
#define SP_FILAS   8
#define SP_COLS    8

// ── Paleta de colores (misma logica que renderMapCell) ───────
// Indice → color ANSI RGB
// 0  = negro / vacio
// 1  = teal oscuro     (148,138,120) arqueologa cuerpo
// 2  = teal claro      (20, 138,120) arqueologa ropa
// 3  = piel salmon     (251,228,213) cara/manos
// 4  = teal muy oscuro (11, 94, 82)  arqueologa pies
// 5  = rojo vivo       (203, 45, 45) huaquero cuerpo
// 6  = rojo oscuro     (139,  0,  0) huaquero detalles
// 7  = piel roja       (244,176,131) huaquero cara
// 8  = naranja oscuro  (123, 63,  0) traficante sombrero
// 9  = naranja vivo    (224,128, 32) traficante cuerpo
// 10 = naranja cafe    (160, 80, 16) traficante pies
// 11 = gris claro      (240,239,239) comprador cara
// 12 = morado          (123, 45,139) comprador cuerpo
// 13 = morado oscuro   ( 74, 16, 96) comprador base
// 14 = dorado          (255,184,  0) comprador detalle
// 15 = marron sombrero (123, 63,  0) aliado (mismo que 8)
// 16 = arena/dorado    (212,169,106) aliado cuerpo
// 17 = azul zapatos    ( 31,111,171) aliado pies
// 18 = dorado oscuro   (204,136,  0) reliquia marco ext
// 19 = dorado claro    (255,184,  0) reliquia marco int
// 20 = azul claro      ( 93,173,226) reliquia anillo
// 21 = azul oscuro     ( 26,111,168) reliquia centro

// ── Sprites 8x8 como matrices de indices de color ───────────

// ARQUEOLOGA (@)
extern int SPR_ARQUEOLOGO[SP_FILAS][SP_COLS];

// HUAQUERO (X)
extern int SPR_HUAQUERO[SP_FILAS][SP_COLS];

// TRAFICANTE (T)
extern int SPR_TRAFICANTE[SP_FILAS][SP_COLS];

// COMPRADOR (C)
extern int SPR_COMPRADOR[SP_FILAS][SP_COLS];

// ALIADO (A)
extern int SPR_ALIADO[SP_FILAS][SP_COLS];

// RELIQUIA ($)
extern int SPR_RELIQUIA[SP_FILAS][SP_COLS];


