#include <iostream>
#include "tablero.h"
#include "pieza.h"

using namespace std;

// --- Caracteres visuales ---
const char BLOQUE_OCUPADO = '#';
const char BLOQUE_VACIO   = '.';
const char BORDE          = '|';
const char BORDE_PISO     = '-';

bool piezaEnCelda(const Pieza& p, int filaTablero, int colTablero) {
    int filaLocal = filaTablero - p.posY;
    int colLocal  = colTablero  - p.posX;

    if (filaLocal < 0 || filaLocal >= TAMANO_PIEZA) return false;
    if (colLocal  < 0 || colLocal  >= TAMANO_PIEZA) return false;

    // Acceso directo a la matriz, sin operaciones de bits
    return FORMAS[p.tipo][p.rotacion][filaLocal][colLocal];
}

void dibujarTablero(const Tablero& t, const Pieza& p) {
    // Borde superior
    cout << "+";
    for (int col = 0; col < t.ancho; col++) cout << BORDE_PISO;
    cout << "+" << endl;

    // Filas
    for (int fila = 0; fila < t.alto; fila++) {
        cout << BORDE;
        for (int col = 0; col < t.ancho; col++) {
            if (piezaEnCelda(p, fila, col))
                cout << BLOQUE_OCUPADO;
            else if ((t.cuadricula[fila] >> col) & 1ULL)
                cout << BLOQUE_OCUPADO;
            else
                cout << BLOQUE_VACIO;
        }
        cout << BORDE << endl;
    }

    // Borde inferior
    cout << "+";
    for (int col = 0; col < t.ancho; col++) cout << BORDE_PISO;
    cout << "+" << endl;
}

void mostrarGameOver() {
    cout << endl;
    cout << "+----------------------+" << endl;
    cout << "|      GAME  OVER      |" << endl;
    cout << "+----------------------+" << endl;
    cout << endl;
}

// ============================================================
// VERIFICAR GAME OVER
// ============================================================

bool esGameOver(const Pieza& p, const Tablero& t) {
    return !movimientoValido(p, t);
}

// ============================================================
// MAIN
// ============================================================

int main() {
    // --- Crear tablero ---
    Tablero tablero = crearTablero();

    // --- Crear primera pieza ---
    Pieza piezaActual = crearPieza(tablero.ancho);

    // --- Verificar game over inmediato ---
    if (esGameOver(piezaActual, tablero)) {
        mostrarGameOver();
        destruirTablero(tablero);
        return 0;
    }
    // --- Dibujar estado inicial ---
    dibujarTablero(tablero, piezaActual);
    cout << "Controles: a=izquierda | d=derecha | s=bajar | w=rotar | q=salir" << endl;
    cout << "Ingresa tu movimiento: ";
    bool jugando = true;

    // ============================================================
    // BUCLE PRINCIPAL (por turnos)
    // ============================================================

    while (jugando) {
        char tecla;
        cin >> tecla;

        bool fijarYContinuar = false;

        switch (tecla) {
        case TECLA_IZQUIERDA:
            moverIzquierda(piezaActual, tablero);
            // bajar una celda despues de mover
            if (!moverAbajo(piezaActual, tablero))
                fijarYContinuar = true;
            break;
        case TECLA_DERECHA:
            moverDerecha(piezaActual, tablero);
            // bajar una celda despues de mover
            if (!moverAbajo(piezaActual, tablero))
                fijarYContinuar = true;
            break;
        case TECLA_ABAJO:
            if (!moverAbajo(piezaActual, tablero))
                fijarYContinuar = true;
            break;
        case TECLA_ROTAR:
            rotar(piezaActual, tablero);
            // bajar una celda despues de rotar
            if (!moverAbajo(piezaActual, tablero))
                fijarYContinuar = true;
            break;
        case TECLA_SALIR:
            jugando = false;
            break;
        default:
            // cualquier otra tecla baja la pieza un paso
            if (!moverAbajo(piezaActual, tablero))
                fijarYContinuar = true;
            break;
        }

        // --- Fijar pieza si no pudo bajar ---
        if (fijarYContinuar) {
            fijarPieza(piezaActual, tablero);

            int filasEliminadas = limpiarFilas(tablero);
            if (filasEliminadas > 0)
                cout << "  +" << filasEliminadas << " fila(s) eliminada(s)!" << endl;

            // Nueva pieza
            piezaActual = crearPieza(tablero.ancho);

            if (esGameOver(piezaActual, tablero)) {
                dibujarTablero(tablero, piezaActual);
                mostrarGameOver();
                jugando = false;
                break;
            }
        }
        // --- Redibujar tablero ---
        if (jugando) {
            dibujarTablero(tablero, piezaActual);
            cout << "Controles: a=izquierda | d=derecha | s=bajar | w=rotar | q=salir" << endl;
            cout << "Ingresa tu movimiento: ";
        }
    }
    // --- Liberar memoria ---
    destruirTablero(tablero);

    return 0;
}
