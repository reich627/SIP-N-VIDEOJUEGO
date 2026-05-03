#pragma once
#include "Sprites.h"

// ============================================================
//  Titulo.h
//  Letras del titulo "SIPAN" como matrices de pixeles
//  Mismo sistema de indices que Sprites.h / Mapas.cpp
//
//  Paleta usada:
//   0 = apagado / fondo negro
//   1 = dorado principal  (255, 184,   0)  letras SIPAN
//   2 = teal subtitulo    ( 26, 138, 120)  "EL TESORO ROBADO"
//   3 = rojo acento       (203,  45,  45)  borde decorativo
// ============================================================

#define TIT_FILAS  9
#define TIT_COLS   5
#define SUB_FILAS  5

// ?? Letras del titulo (9x5 cada una) ?????????????????????????
extern int LETRA_S[TIT_FILAS][TIT_COLS];
extern int LETRA_I[TIT_FILAS][TIT_COLS];
extern int LETRA_P[TIT_FILAS][TIT_COLS];
extern int LETRA_A[TIT_FILAS][TIT_COLS];
extern int LETRA_N[TIT_FILAS][TIT_COLS];

// ?? Letras del subtitulo "EL TESORO ROBADO" (5x5 cada una) ??
extern int SUB_E[SUB_FILAS][4];
extern int SUB_L[SUB_FILAS][4];
extern int SUB_T[SUB_FILAS][5];
extern int SUB_S[SUB_FILAS][4];
extern int SUB_O[SUB_FILAS][4];
extern int SUB_R[SUB_FILAS][5];
extern int SUB_B[SUB_FILAS][4];
extern int SUB_D[SUB_FILAS][4];
extern int SUB_A[SUB_FILAS][4];
extern int SUB_SP[SUB_FILAS][3];   // espacio


