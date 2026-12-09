#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>
#include "Tablero.h"
using namespace std;

class Jugador {
private:
    string nombre;
    Tablero tablero;

public:
    Jugador() {
        nombre = "";
    }

    void setNombre(string n) {
        nombre = n;
    }

    string getNombre() {
        return nombre;
    }

    Tablero& getTablero() {
        return tablero;
    }
};

#endif
