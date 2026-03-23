#ifndef TABLERO_H
#define TABLERO_H

#include <iostream>
using namespace std;

// --- Constantes ---
const int TAMANO_MINIMO = 8;

// --- Clase del tablero ---
class Tablero {
public:
    int ancho;
    int alto;
    int tipoDeFila;  // 8, 16, 32 o 64 bits por fila

    unsigned long long* cuadricula;
    unsigned long long mascaraFila;
};

// --- Declaraciones ---
int obtenerTipoDeFila(int ancho);
Tablero crearTablero();
void destruirTablero(Tablero& t);

#endif
