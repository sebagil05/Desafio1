#include "pieza.h"

static unsigned int semilla = 12345;

unsigned int aleatorio() {
    semilla ^= (semilla << 13);
    semilla ^= (semilla >> 17);
    semilla ^= (semilla << 5);
    return semilla;
}

int piezaAleatoria() {
    return aleatorio() % TOTAL_PIEZAS;
}

// ============================================================
// CREAR PIEZA
// ============================================================

Pieza crearPieza(int anchoTablero) {
    Pieza p;
    p.tipo     = piezaAleatoria();
    p.rotacion = 0;
    p.posY     = 0;
    p.posX     = (anchoTablero / 2) - 2;  // centrar en el tablero
    return p;
}

// ============================================================
// DETECCION DE COLISIONES
// ============================================================

bool movimientoValido(const Pieza& p, const Tablero& t) {
    for (int fila = 0; fila < TAMANO_PIEZA; fila++) {
        for (int col = 0; col < TAMANO_PIEZA; col++) {

            // Si la celda de la pieza esta vacia, ignorar
            if (!FORMAS[p.tipo][p.rotacion][fila][col]) continue;

            int filaTablero = p.posY + fila;
            int colTablero  = p.posX + col;

            // Verificar limite inferior
            if (filaTablero >= t.alto) return false;

            // Verificar limite superior
            if (filaTablero < 0) continue;

            // Verificar limites laterales
            if (colTablero < 0 || colTablero >= t.ancho) return false;

            // Verificar colision con celda ocupada en el tablero
            if ((t.cuadricula[filaTablero] >> colTablero) & 1ULL) return false;
        }
    }
    return true;
}

// ============================================================
// MOVIMIENTOS
// ============================================================

bool moverIzquierda(Pieza& p, const Tablero& t) {
    p.posX--;
    if (!movimientoValido(p, t)) { p.posX++; return false; }
    return true;
}

bool moverDerecha(Pieza& p, const Tablero& t) {
    p.posX++;
    if (!movimientoValido(p, t)) { p.posX--; return false; }
    return true;
}

bool moverAbajo(Pieza& p, const Tablero& t) {
    p.posY++;
    if (!movimientoValido(p, t)) { p.posY--; return false; }
    return true;
}

bool rotar(Pieza& p, const Tablero& t) {
    p.rotacion = (p.rotacion + 1) % TOTAL_ROTACIONES;
    if (!movimientoValido(p, t)) {
        p.rotacion = (p.rotacion + 3) % TOTAL_ROTACIONES;  // revertir
        return false;
    }
    return true;
}

// ============================================================
// FIJAR PIEZA EN EL TABLERO
// ============================================================

void fijarPieza(const Pieza& p, Tablero& t) {
    for (int fila = 0; fila < TAMANO_PIEZA; fila++) {
        for (int col = 0; col < TAMANO_PIEZA; col++) {

            if (!FORMAS[p.tipo][p.rotacion][fila][col]) continue;

            int filaTablero = p.posY + fila;
            int colTablero  = p.posX + col;

            if (filaTablero < 0 || filaTablero >= t.alto)  continue;
            if (colTablero  < 0 || colTablero  >= t.ancho) continue;

            // Activar el bit correspondiente con OR
            t.cuadricula[filaTablero] |= (1ULL << colTablero);
        }
    }
}

// ============================================================
// LIMPIEZA DE FILAS COMPLETAS
// ============================================================

int limpiarFilas(Tablero& t) {
    int filasEliminadas = 0;

    for (int fila = t.alto - 1; fila >= 0; fila--) {
        // Fila completa = todos los bits del ancho en 1
        if ((t.cuadricula[fila] & t.mascaraFila) == t.mascaraFila) {
            // Bajar todas las filas superiores usando punteros
            unsigned long long* puntero = &t.cuadricula[fila];
            while (puntero > t.cuadricula) {
                *puntero = *(puntero - 1);  // copiar fila superior
                puntero--;
            }
            // La fila mas alta queda vacia
            t.cuadricula[0] = 0ULL;

            filasEliminadas++;
            fila++;  // revisar la misma posicion de nuevo
        }
    }
    return filasEliminadas;
}
