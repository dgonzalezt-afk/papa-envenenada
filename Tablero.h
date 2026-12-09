#ifndef TABLERO_H
#define TABLERO_H

const int MAX = 6;

const int SANA = 0;
const int ENVENENADA = 1;
const int SANA_COMIDA = 2;
const int ENVENENADA_COMIDA = 3;

class Tablero {
private:
    int m[MAX][MAX];
    int tam;
    int papas;

    int contar(int valor, int f, int c) {
        if (f == tam) {
            return 0;
        }
        if (c == tam) {
            return contar(valor, f + 1, 0);
        }
        int suma = 0;
        if (m[f][c] == valor) {
            suma = 1;
        }
        return suma + contar(valor, f, c + 1);
    }

public:
    Tablero() {
        iniciar(3, 3);
    }

    void iniciar(int t, int p) {
        tam = t;
        papas = p;
        for (int f = 0; f < MAX; f++) {
            for (int c = 0; c < MAX; c++) {
                m[f][c] = SANA;
            }
        }
    }

    int getTam() {
        return tam;
    }

    int getPapas() {
        return papas;
    }

    int getValor(int f, int c) {
        return m[f][c];
    }

    bool estaDentro(int f, int c) {
        return f >= 0 && f < tam && c >= 0 && c < tam;
    }

    int contar(int valor) {
        return contar(valor, 0, 0);
    }

    bool esColocacionValida(int f, int c) {
        if (!estaDentro(f, c)) {
            return false;
        }
        if (contar(ENVENENADA) == papas) {
            return false;
        }
        return true;
    }

    bool colocarPapa(int f, int c) {
        if (estaDentro(f, c) && m[f][c] == ENVENENADA) {
            m[f][c] = SANA;
            return true;
        }
        if (!esColocacionValida(f, c)) {
            return false;
        }
        m[f][c] = ENVENENADA;
        return true;
    }

    bool estaCompleto() {
        return contar(ENVENENADA) == papas;
    }

    int comer(int f, int c) {
        if (!estaDentro(f, c)) {
            return -1;
        }
        if (m[f][c] == SANA_COMIDA || m[f][c] == ENVENENADA_COMIDA) {
            return -1;
        }
        if (m[f][c] == ENVENENADA) {
            m[f][c] = ENVENENADA_COMIDA;
            return 1;
        }
        m[f][c] = SANA_COMIDA;
        return 0;
    }

    bool todasEnvenenadasComidas() {
        return contar(ENVENENADA_COMIDA) == papas;
    }
};

#endif
