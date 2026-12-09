#include "raylib.h"
#include "Juego.h"
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

enum Pantalla { MENU, NOMBRES, CAMBIO, COLOCAR, JUGAR, FIN };

const int ANCHO = 1000;
const int ALTO = 650;
const int MAX_NOMBRE = 12;

Color FONDO = { 255, 243, 214, 255 };
Color CASILLA = { 222, 184, 135, 255 };
Color PAPA = { 181, 126, 66, 255 };
Color PAPA_VENENO = { 120, 160, 60, 255 };

void textoCentrado(const char* texto, int y, int tam, Color color) {
    DrawText(texto, (ANCHO - MeasureText(texto, tam)) / 2, y, tam, color);
}

bool boton(Rectangle r, const char* texto, bool activo, bool marcado) {
    bool encima = activo && CheckCollisionPointRec(GetMousePosition(), r);
    Color fondo = GOLD;
    if (!activo) {
        fondo = LIGHTGRAY;
    } else if (marcado) {
        fondo = ORANGE;
    } else if (encima) {
        fondo = YELLOW;
    }
    DrawRectangleRounded(r, 0.3f, 8, fondo);
    DrawRectangleRoundedLines(r, 0.3f, 8, BROWN);
    int w = MeasureText(texto, 22);
    DrawText(texto, (int)(r.x + (r.width - w) / 2), (int)(r.y + (r.height - 22) / 2), 22, activo ? BLACK : GRAY);
    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void dibujarPapa(int cx, int cy, int radio, Color color) {
    DrawEllipse(cx, cy, radio, radio * 0.75f, color);
    DrawCircle(cx - radio / 3, cy - radio / 5, radio / 10.0f, DARKBROWN);
    DrawCircle(cx + radio / 4, cy + radio / 6, radio / 10.0f, DARKBROWN);
    DrawCircle(cx + radio / 2, cy - radio / 4, radio / 12.0f, DARKBROWN);
}

void dibujarTablero(Tablero& t, int x, int y, int lado, bool mostrarEscondidas, bool resaltado) {
    int n = t.getTam();
    int celda = lado / n;
    if (resaltado) {
        DrawRectangle(x - 8, y - 8, lado + 16, lado + 16, ORANGE);
    }
    for (int f = 0; f < n; f++) {
        for (int c = 0; c < n; c++) {
            int cx = x + c * celda;
            int cy = y + f * celda;
            int valor = t.getValor(f, c);
            Color fondo = CASILLA;
            if (valor == ENVENENADA_COMIDA) {
                fondo = RED;
            } else if (valor == SANA_COMIDA) {
                fondo = BEIGE;
            }
            DrawRectangle(cx, cy, celda, celda, fondo);
            DrawRectangleLines(cx, cy, celda, celda, BROWN);
            int centroX = cx + celda / 2;
            int centroY = cy + celda / 2;
            int radio = celda / 3;
            if (valor == SANA) {
                dibujarPapa(centroX, centroY, radio, PAPA);
            } else if (valor == ENVENENADA) {
                if (mostrarEscondidas) {
                    dibujarPapa(centroX, centroY, radio, PAPA_VENENO);
                    DrawText("X", centroX - 8, centroY - 12, 26, DARKPURPLE);
                } else {
                    dibujarPapa(centroX, centroY, radio, PAPA);
                }
            } else if (valor == SANA_COMIDA) {
                DrawCircle(centroX, centroY, (float)radio, RAYWHITE);
                DrawCircleLines(centroX, centroY, (float)radio, GRAY);
            } else if (valor == ENVENENADA_COMIDA) {
                DrawCircle(centroX, centroY, (float)radio, MAROON);
                DrawText("X", centroX - 10, centroY - 15, 32, WHITE);
            }
        }
    }
}

bool casillaClickeada(Tablero& t, int x, int y, int lado, int& f, int& c) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return false;
    }
    Vector2 mouse = GetMousePosition();
    if (mouse.x < x || mouse.x >= x + lado || mouse.y < y || mouse.y >= y + lado) {
        return false;
    }
    int celda = lado / t.getTam();
    c = ((int)mouse.x - x) / celda;
    f = ((int)mouse.y - y) / celda;
    return t.estaDentro(f, c);
}

void leerTexto(string& texto) {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        if (tecla >= 32 && tecla <= 125 && (int)texto.length() < MAX_NOMBRE) {
            texto += (char)tecla;
        }
        tecla = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && texto.length() > 0) {
        texto.pop_back();
    }
}

bool nombresValidos(string n1, string n2) {
    if (n1.length() == 0 || n2.length() == 0) {
        return false;
    }
    if (n1 == n2) {
        return false;
    }
    return true;
}

int main() {
    srand(time(NULL));
    InitWindow(ANCHO, ALTO, "La Papa Envenenada");
    SetTargetFPS(60);

    Juego juego;
    Pantalla pantalla = MENU;
    Pantalla siguiente = COLOCAR;
    int tamElegido = 3;
    int inicioElegido = 0;
    string nombres[2] = { "", "" };
    int campoActivo = 0;
    int jugadorColocando = 0;
    string mensajeCambio = "";
    string mensajeJuego = "";
    float tiempoMensaje = 0;
    Color colorMensaje = DARKBROWN;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(FONDO);

        if (pantalla == MENU) {
            textoCentrado("LA PAPA ENVENENADA", 60, 50, MAROON);
            textoCentrado("Modo de juego", 170, 28, DARKBROWN);
            if (boton({ 300, 215, 180, 55 }, "3x3 (3 papas)", true, tamElegido == 3)) {
                tamElegido = 3;
            }
            if (boton({ 520, 215, 180, 55 }, "4x4 (4 papas)", true, tamElegido == 4)) {
                tamElegido = 4;
            }
            textoCentrado("Quien empieza", 310, 28, DARKBROWN);
            if (boton({ 220, 355, 170, 55 }, "Jugador 1", true, inicioElegido == 0)) {
                inicioElegido = 0;
            }
            if (boton({ 415, 355, 170, 55 }, "Jugador 2", true, inicioElegido == 1)) {
                inicioElegido = 1;
            }
            if (boton({ 610, 355, 170, 55 }, "Aleatorio", true, inicioElegido == 2)) {
                inicioElegido = 2;
            }
            if (boton({ 400, 480, 200, 60 }, "Continuar", true, false)) {
                pantalla = NOMBRES;
            }
        }

        else if (pantalla == NOMBRES) {
            textoCentrado("Nombres de los jugadores", 80, 36, MAROON);
            for (int i = 0; i < 2; i++) {
                Rectangle campo = { 330, 200.0f + i * 110, 340, 55 };
                DrawText(TextFormat("Jugador %d", i + 1), 330, (int)campo.y - 30, 24, DARKBROWN);
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), campo)) {
                    campoActivo = i;
                }
                DrawRectangleRec(campo, WHITE);
                DrawRectangleLinesEx(campo, 3, campoActivo == i ? ORANGE : BROWN);
                DrawText(nombres[i].c_str(), (int)campo.x + 12, (int)campo.y + 14, 28, BLACK);
            }
            leerTexto(nombres[campoActivo]);
            if (IsKeyPressed(KEY_TAB)) {
                campoActivo = 1 - campoActivo;
            }
            if (nombres[0].length() > 0 && nombres[0] == nombres[1]) {
                textoCentrado("Los nombres no pueden ser iguales", 420, 22, RED);
            }
            if (boton({ 400, 480, 200, 60 }, "Comenzar", nombresValidos(nombres[0], nombres[1]), false)) {
                juego.configurar(tamElegido, inicioElegido);
                juego.getJugador(0).setNombre(nombres[0]);
                juego.getJugador(1).setNombre(nombres[1]);
                jugadorColocando = 0;
                mensajeCambio = nombres[0] + ": esconde tus papas. " + nombres[1] + " no mires!";
                siguiente = COLOCAR;
                pantalla = CAMBIO;
            }
        }

        else if (pantalla == CAMBIO) {
            textoCentrado(mensajeCambio.c_str(), 250, 28, MAROON);
            if (boton({ 400, 380, 200, 60 }, "Continuar", true, false)) {
                pantalla = siguiente;
            }
        }

        else if (pantalla == COLOCAR) {
            Jugador& j = juego.getJugador(jugadorColocando);
            Tablero& t = j.getTablero();
            string titulo = j.getNombre() + ", esconde tus papas envenenadas";
            textoCentrado(titulo.c_str(), 30, 30, MAROON);
            textoCentrado("Click para poner o quitar una papa envenenada", 70, 20, DARKBROWN);
            int lado = 400;
            int x = (ANCHO - lado) / 2;
            int y = 110;
            dibujarTablero(t, x, y, lado, true, false);
            int f, c;
            if (casillaClickeada(t, x, y, lado, f, c)) {
                t.colocarPapa(f, c);
            }
            string contador = "Papas escondidas: " + to_string(t.contar(ENVENENADA)) + " / " + to_string(t.getPapas());
            textoCentrado(contador.c_str(), 530, 24, DARKBROWN);
            if (boton({ 400, 570, 200, 55 }, "Listo", t.estaCompleto(), false)) {
                if (jugadorColocando == 0) {
                    jugadorColocando = 1;
                    mensajeCambio = nombres[1] + ": esconde tus papas. " + nombres[0] + " no mires!";
                    siguiente = COLOCAR;
                } else {
                    mensajeCambio = "Todo listo! Empieza " + juego.getJugador(juego.getTurno()).getNombre();
                    siguiente = JUGAR;
                    mensajeJuego = "";
                }
                pantalla = CAMBIO;
            }
        }

        else if (pantalla == JUGAR) {
            int turno = juego.getTurno();
            int rival = juego.getRival();
            string titulo = "Turno de " + juego.getJugador(turno).getNombre() + ": comete una papa de " + juego.getJugador(rival).getNombre();
            textoCentrado(titulo.c_str(), 25, 26, MAROON);
            int lado = 360;
            int xs[2] = { 90, 550 };
            int y = 130;
            for (int i = 0; i < 2; i++) {
                Tablero& t = juego.getJugador(i).getTablero();
                string nombre = "Papas de " + juego.getJugador(i).getNombre();
                DrawText(nombre.c_str(), xs[i], y - 45, 24, DARKBROWN);
                dibujarTablero(t, xs[i], y, lado, false, i == rival);
                string comidas = juego.getJugador(1 - i).getNombre() + " comio " + to_string(juego.envenenadasComidas(1 - i)) + " / " + to_string(juego.getPapas()) + " envenenadas";
                DrawText(comidas.c_str(), xs[i], y + lado + 20, 22, MAROON);
            }
            Tablero& tRival = juego.getJugador(rival).getTablero();
            int f, c;
            if (casillaClickeada(tRival, xs[rival], y, lado, f, c)) {
                string quien = juego.getJugador(turno).getNombre();
                int resultado = juego.jugar(f, c);
                if (resultado == -1) {
                    mensajeJuego = "Esa papa ya fue comida, elige otra";
                    colorMensaje = GRAY;
                } else if (resultado == 1) {
                    mensajeJuego = quien + " se comio una papa ENVENENADA!";
                    colorMensaje = RED;
                } else {
                    mensajeJuego = quien + " se comio una papa sana";
                    colorMensaje = DARKGREEN;
                }
                tiempoMensaje = 2.0f;
                if (juego.getGanador() != -1) {
                    pantalla = FIN;
                }
            }
            if (tiempoMensaje > 0) {
                textoCentrado(mensajeJuego.c_str(), 590, 26, colorMensaje);
                tiempoMensaje -= GetFrameTime();
            }
        }

        else if (pantalla == FIN) {
            int ganador = juego.getGanador();
            int perdedor = 1 - ganador;
            string linea1 = juego.getJugador(perdedor).getNombre() + " se comio las " + to_string(juego.getPapas()) + " papas envenenadas";
            string linea2 = "GANA " + juego.getJugador(ganador).getNombre() + "!";
            textoCentrado(linea1.c_str(), 20, 28, MAROON);
            textoCentrado(linea2.c_str(), 60, 40, DARKGREEN);
            int lado = 300;
            int xs[2] = { 150, 550 };
            for (int i = 0; i < 2; i++) {
                string nombre = "Papas de " + juego.getJugador(i).getNombre();
                DrawText(nombre.c_str(), xs[i], 125, 22, DARKBROWN);
                dibujarTablero(juego.getJugador(i).getTablero(), xs[i], 160, lado, true, false);
            }
            if (boton({ 280, 520, 200, 60 }, "Revancha", true, false)) {
                juego.reiniciar();
                jugadorColocando = 0;
                mensajeCambio = nombres[0] + ": esconde tus papas. " + nombres[1] + " no mires!";
                siguiente = COLOCAR;
                pantalla = CAMBIO;
            }
            if (boton({ 520, 520, 200, 60 }, "Menu", true, false)) {
                pantalla = MENU;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
