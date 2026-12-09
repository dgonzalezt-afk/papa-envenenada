#ifndef JUEGO_H
#define JUEGO_H

#include <cstdlib>
#include "Jugador.h"

class Juego {
private:
    Jugador jugadores[2];
    int tam;
    int papas;
    int opcionInicio;
    int turno;
    int ganador;

public:
    Juego() {
        tam = 3;
        papas = 3;
        opcionInicio = 0;
        turno = 0;
        ganador = -1;
    }

    void configurar(int t, int inicio) {
        tam = t;
        papas = t;
        opcionInicio = inicio;
        reiniciar();
    }

    void reiniciar() {
        for (int i = 0; i < 2; i++) {
            jugadores[i].getTablero().iniciar(tam, papas);
        }
        if (opcionInicio == 2) {
            turno = rand() % 2;
        } else {
            turno = opcionInicio;
        }
        ganador = -1;
    }

    Jugador& getJugador(int i) {
        return jugadores[i];
    }

    int getPapas() {
        return papas;
    }

    int getTurno() {
        return turno;
    }

    int getRival() {
        return 1 - turno;
    }

    int getGanador() {
        return ganador;
    }

    int envenenadasComidas(int i) {
        return jugadores[1 - i].getTablero().contar(ENVENENADA_COMIDA);
    }

    bool perdio(int i) {
        return jugadores[1 - i].getTablero().todasEnvenenadasComidas();
    }

    int jugar(int f, int c) {
        int resultado = jugadores[getRival()].getTablero().comer(f, c);
        if (resultado == -1) {
            return -1;
        }
        if (perdio(turno)) {
            ganador = getRival();
        } else {
            turno = getRival();
        }
        return resultado;
    }
};

#endif
