#include "tablero.h"

// --- Determina cuantos bits por fila se usaran ---
int obtenerTipoDeFila(int ancho) {
    if (ancho <= 8)  return 8;
    if (ancho <= 16) return 16;
    if (ancho <= 32) return 32;
    return 64;
}

// --- Crear tablero pidiendo datos al usuario ---
Tablero crearTablero() {
    Tablero t;

    // --- Pedir ancho ---
    do {
        cout << "Ingresa el ancho del tablero (minimo 8, multiplo de 8): ";
        cin >> t.ancho;
        if (t.ancho < TAMANO_MINIMO)
            cout << "  Error: el ancho minimo es 8.\n";
        else if (t.ancho % 8 != 0)
            cout << "  Error: el ancho debe ser multiplo de 8.\n";
    } while (t.ancho < TAMANO_MINIMO || t.ancho % 8 != 0);

    // --- Pedir alto ---
    do {
        cout << "Ingresa el alto del tablero (minimo 8): ";
        cin >> t.alto;
        if (t.alto < TAMANO_MINIMO)
            cout << "  Error: el alto minimo es 8.\n";
    } while (t.alto < TAMANO_MINIMO);

    // --- Tipo de fila y mascara ---
    t.tipoDeFila = obtenerTipoDeFila(t.ancho);

    if (t.ancho == 64)
        t.mascaraFila = ~0ULL;
    else
        t.mascaraFila = (1ULL << t.ancho) - 1;

    // --- Inicializar cuadricula ---
    t.cuadricula = new unsigned long long[t.alto];
    for (int i = 0; i < t.alto; i++)
        t.cuadricula[i] = 0ULL;

    return t;
}

// --- Liberar memoria ---
void destruirTablero(Tablero& t) {
    delete[] t.cuadricula;
    t.cuadricula = nullptr;
}
