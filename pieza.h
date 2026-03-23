#ifndef PIEZA_H
#define PIEZA_H

#include <iostream>
#include "tablero.h"
using namespace std;

// --- Constantes ---
const int TOTAL_PIEZAS     = 7;
const int TOTAL_ROTACIONES = 4;
const int TAMANO_PIEZA     = 4;  // matriz 4x4

// --- Tipos de pieza ---
const int PIEZA_I = 0;
const int PIEZA_O = 1;
const int PIEZA_T = 2;
const int PIEZA_S = 3;
const int PIEZA_Z = 4;
const int PIEZA_L = 5;
const int PIEZA_J = 6;

// --- Controles del usuario ---
const char TECLA_IZQUIERDA = 'a';
const char TECLA_DERECHA   = 'd';
const char TECLA_ABAJO     = 's';
const char TECLA_ROTAR     = 'w';
const char TECLA_SALIR     = 'q';

// --- Formas precalculadas [pieza][rotacion][fila][col] ---
// 1 = celda ocupada, 0 = celda vacia
const int FORMAS[TOTAL_PIEZAS][TOTAL_ROTACIONES][TAMANO_PIEZA][TAMANO_PIEZA] = {

// PIEZA I
{
    { {0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0} },  // horizontal
    { {0,0,1,0}, {0,0,1,0}, {0,0,1,0}, {0,0,1,0} },  // vertical
    { {0,0,0,0}, {0,0,0,0}, {1,1,1,1}, {0,0,0,0} },  // horizontal 2
    { {0,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,1,0,0} }   // vertical 2
},
    // PIEZA O
    {
        { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} },
        { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} },
        { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} },
        { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} }
    },
    // PIEZA T
    {
        { {0,0,0,0}, {0,1,0,0}, {1,1,1,0}, {0,0,0,0} },  // T hacia abajo
        { {0,0,0,0}, {0,1,0,0}, {0,1,1,0}, {0,1,0,0} },  // T hacia derecha
        { {0,0,0,0}, {0,0,0,0}, {1,1,1,0}, {0,1,0,0} },  // T hacia arriba
        { {0,0,0,0}, {0,1,0,0}, {1,1,0,0}, {0,1,0,0} }   // T hacia izquierda
    },
    // PIEZA S
    {
        { {0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0} },
        { {0,0,0,0}, {1,0,0,0}, {1,1,0,0}, {0,1,0,0} },
        { {0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0} },
        { {0,0,0,0}, {1,0,0,0}, {1,1,0,0}, {0,1,0,0} }
    },
    // PIEZA Z
    {
        { {0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0} },
        { {0,0,0,0}, {0,1,0,0}, {1,1,0,0}, {1,0,0,0} },
        { {0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0} },
        { {0,0,0,0}, {0,1,0,0}, {1,1,0,0}, {1,0,0,0} }
    },
    // PIEZA L
    {
        { {0,0,0,0}, {1,0,0,0}, {1,1,1,0}, {0,0,0,0} },  // L normal
        { {0,0,0,0}, {1,1,0,0}, {1,0,0,0}, {1,0,0,0} },  // L rotada 90
        { {0,0,0,0}, {1,1,1,0}, {0,0,1,0}, {0,0,0,0} },  // L rotada 180
        { {0,0,0,0}, {0,1,0,0}, {0,1,0,0}, {1,1,0,0} }   // L rotada 270
    },
// PIEZA J
{
    { {0,0,0,0}, {0,0,1,0}, {1,1,1,0}, {0,0,0,0} },  // J normal
        { {0,0,0,0}, {1,0,0,0}, {1,0,0,0}, {1,1,0,0} },  // J rotada 90
        { {0,0,0,0}, {1,1,1,0}, {1,0,0,0}, {0,0,0,0} },  // J rotada 180
    { {0,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,1,0,0} }   // J rotada 270
}
};

// --- Clase de una pieza activa ---
class Pieza {
public:
    int tipo;
    int rotacion;
    int posX;  // columna en el tablero
    int posY;  // fila en el tablero
};

// --- Declaraciones ---
unsigned int aleatorio();
int piezaAleatoria();
Pieza crearPieza(int anchoTablero);
bool movimientoValido(const Pieza& p, const Tablero& t);
bool moverIzquierda(Pieza& p, const Tablero& t);
bool moverDerecha(Pieza& p, const Tablero& t);
bool moverAbajo(Pieza& p, const Tablero& t);
bool rotar(Pieza& p, const Tablero& t);
void fijarPieza(const Pieza& p, Tablero& t);
int  limpiarFilas(Tablero& t);

#endif
