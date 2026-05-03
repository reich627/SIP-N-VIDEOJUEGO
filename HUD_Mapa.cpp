#include "pch.h"
#include "HUD_Mapa.h"

// ============================================================
//  HUD — caracteres DOS, sin Unicode
// ============================================================
void HUD::mostrar(const Arqueologo& arq, int tiempo,
    int reputacion, const char* nivel) {

    Console::SetCursorPosition(0, 0);
    cout << "\033[38;2;255;184;0m";

    // Borde superior
    cout << (char)201;
    for (int i = 0; i < 54; i++) cout << (char)205;
    cout << (char)187 << "\n";

    // Titulo
    cout << (char)186 << "  \033[38;2;255;255;255mSIPAN: El Tesoro Robado";
    cout << "\033[38;2;255;184;0m  |  \033[38;2;200;200;200m" << nivel;
    int pad = 14 - (int)strlen(nivel);
    for (int i = 0; i < pad; i++) cout << ' ';
    cout << "\033[38;2;255;184;0m" << (char)186 << "\n";

    // Separador
    cout << (char)204;
    for (int i = 0; i < 54; i++) cout << (char)205;
    cout << (char)185 << "\n";

    // Vidas
    cout << (char)186 << " \033[38;2;255;80;80mVidas: ";
    for (int i = 0; i < arq.getVidas(); i++)  cout << (char)3 << " ";
    for (int i = arq.getVidas(); i < VIDAS_MAX; i++) cout << "- ";

    cout << "\033[38;2;255;184;0m Tiempo: ";
    if (tiempo < 10) cout << '0';
    cout << tiempo << "s";

    cout << "  Reliq: \033[38;2;255;255;0m"
        << arq.getReliquiasEntregadas() << "/" << NUM_RELIQUIAS;
    cout << "\033[38;2;255;184;0m  Rep: " << reputacion;
    cout << "      " << (char)186 << "\n";

    // Estado reliquia
    cout << (char)186 << "  ";
    if (arq.getTieneReliquia())
        cout << "\033[38;2;0;255;180m>> Llevas reliquia! Ve al estante [           ";
    else
        cout << "\033[38;2;180;180;180m   Busca $ y lleva al estante [              ";
    cout << "\033[38;2;255;184;0m" << (char)186 << "\n";

    // Boost
    cout << (char)186 << "  ";
    if (arq.getBoost())
        cout << "\033[38;2;0;255;100m*** BOOST del Aliado activo! ***             ";
    else
        cout << "                                             ";
    cout << "\033[38;2;255;184;0m" << (char)186 << "\n";

    // Borde inferior
    cout << (char)200;
    for (int i = 0; i < 54; i++) cout << (char)205;
    cout << (char)188 << "\n\033[0m";
}

// ============================================================
//  Mapa
// ============================================================
Mapa::Mapa(Nivel* niv, int px, int py)
    : nivel(niv), jugador(px, py), aliado(nullptr), reputacion(100) {
}

Mapa::~Mapa() {
    for (auto* e : enemigos) delete e;
    delete aliado;
}

void Mapa::agregarEnemigo(Enemigo* e) { enemigos.push_back(e); }
void Mapa::agregarReliquia(int x, int y) { reliquias.emplace_back(x, y); }
void Mapa::setAliado(Aliado* a) { aliado = a; }

void Mapa::actualizar(char tecla) {
    jugador.procesarTecla(tecla);

    if (aliado && aliado->cercaDe(jugador)) jugador.setBoost(true);
    else jugador.setBoost(false);

    if (!jugador.getTieneReliquia()) {
        for (auto& r : reliquias) {
            if (!r.isRecogido() &&
                r.getX() == jugador.getX() &&
                r.getY() == jugador.getY()) {
                r.recoger();
                jugador.recogerReliquia();
                reputacion += 5;
                break;
            }
        }
    }

    if (jugador.getTieneReliquia()) {
        int jx = jugador.getX(), jy = jugador.getY();
        for (int dy2 = -1; dy2 <= 1; dy2++)
            for (int dx2 = -1; dx2 <= 1; dx2++) {
                int ny2 = jy + dy2, nx2 = jx + dx2;
                if (ny2 >= 0 && ny2 < MAPA_FILAS &&
                    nx2 >= 0 && nx2 < MAPA_COLS &&
                    mapaActual[ny2][nx2] == '[') {
                    jugador.entregarReliquia();
                    reputacion += 10;
                }
            }
    }

    for (auto* e : enemigos) e->actualizar();

    for (auto* e : enemigos) {
        if (e->colisionaCon(jugador)) {
            jugador.perderVida();
            reputacion -= 15;
            if (reputacion < 0) reputacion = 0;
            jugador.respawn();
            Sleep(300);
            break;
        }
    }
}

void Mapa::render(int tiempoRestante) const {
    // ── HUD primero (filas 0-7) ───────────────────────────────
    HUD::mostrar(jugador, tiempoRestante, reputacion, nivel->getNombre());

    // ── Mapa ASCII (filas 8 en adelante) ─────────────────────
    int offsetY = 8;

    for (int f = 0; f < MAPA_FILAS; f++) {
        Console::SetCursorPosition(0, offsetY + f);
        for (int c = 0; c < MAPA_COLS; c++) {
            char celda = mapaActual[f][c];
            bool dibujada = false;

            // Jugador — sprite de la Arqueologa
            if (c == jugador.getX() && f == jugador.getY()) {
                cout << "\033[38;2;20;138;120m" << (char)2 << "\033[0m";
                dibujada = true;
            }

            // Reliquias
            if (!dibujada) {
                for (const auto& r : reliquias) {
                    if (!r.isRecogido() && r.getX() == c && r.getY() == f) {
                        cout << "\033[38;2;255;184;0m" << (char)15 << "\033[0m";
                        dibujada = true; break;
                    }
                }
            }

            // Aliado
            if (!dibujada && aliado && aliado->isActivo() &&
                aliado->getX() == c && aliado->getY() == f) {
                cout << "\033[38;2;212;169;106m" << (char)1 << "\033[0m";
                dibujada = true;
            }

            // Enemigos — cada uno con su color de paleta
            if (!dibujada) {
                for (const auto* e : enemigos) {
                    if (e->isActivo() && e->getX() == c && e->getY() == f) {
                        char s = e->getSim();
                        if (s == 'X') cout << "\033[38;2;203;45;45m" << (char)4 << "\033[0m";  // Huaquero   — rombo rojo
                        else if (s == 'T') cout << "\033[38;2;224;128;32m" << (char)5 << "\033[0m";  // Traficante — trebol naranja
                        else if (s == 'C') cout << "\033[38;2;123;45;139m" << (char)6 << "\033[0m";  // Comprador  — pico morado
                        else cout << s;
                        dibujada = true; break;
                    }
                }
            }

            // Celda del mapa
            if (!dibujada) {
                switch (celda) {
                case '#': cout << "\033[38;2;194;178;128m" << (char)219 << "\033[0m"; break;
                case 'H': cout << "\033[38;2;255;255;100mH\033[0m"; break;
                case '[': cout << "\033[38;2;0;200;255m[\033[0m"; break;
                default:  cout << ' '; break;
                }
            }
        }
    }

    // ── Leyenda ───────────────────────────────────────────────
    Console::SetCursorPosition(0, offsetY + MAPA_FILAS + 1);
    cout << "\033[38;2;150;150;150m";
    printf(" %c Arqueologa  %c Reliquia  %c Huaquero  %c Traficante  %c Comprador  %c Aliado\n",
        (char)2, (char)15, (char)4, (char)5, (char)6, (char)1);
    cout << " Controles: W A S D  |  Q = salir\033[0m\n";

    // ── Preview de sprites en columna derecha (col 45-89) ────
    // Muestra los sprites de matriz a la derecha del mapa
    int sprX = MAPA_COLS + 2;  // columna de inicio del panel lateral
    int sprY = offsetY;

    Console::SetCursorPosition(sprX, sprY);
    cout << "\033[38;2;255;184;0mSprites:\033[0m";

    // Arqueologa
    Console::SetCursorPosition(sprX, sprY + 1);
    cout << "\033[38;2;20;138;120m@\033[0m";
    jugador.renderSprite(sprX + 2, sprY + 1);

    // Enemigos
    int sy = sprY + 11;
    for (const auto* e : enemigos) {
        if (!e->isActivo()) continue;
        Console::SetCursorPosition(sprX, sy);
        char s = e->getSim();
        if (s == 'X') cout << "\033[38;2;203;45;45mX\033[0m";
        else if (s == 'T') cout << "\033[38;2;224;128;32mT\033[0m";
        else if (s == 'C') cout << "\033[38;2;123;45;139mC\033[0m";
        e->renderSprite(sprX + 2, sy);
        sy += 10;
        if (sy > offsetY + MAPA_FILAS - 2) break;
    }
}

bool Mapa::gano()   const { return jugador.gano(); }
bool Mapa::perdio() const { return jugador.getVidas() <= 0; }