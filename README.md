# La Papa Envenenada

Proyecto final de Programación I. Juego por turnos para 2 jugadores en una misma pantalla, hecho en C++ con POO, matrices, recursión e interfaz gráfica (raylib).

## Reglas

1. Se elige el modo: 3x3 (3 papas envenenadas) o 4x4 (4 papas envenenadas).
2. Se elige quién empieza: Jugador 1, Jugador 2 o aleatorio.
3. Cada jugador escribe su nombre (no pueden quedar vacíos ni ser iguales).
4. El Jugador 1 esconde sus papas envenenadas en su tablero, y después el Jugador 2 hace lo mismo con las suyas (el otro no mira).
5. Por turnos, cada jugador se come una papa del tablero del rival.
6. Pierde el que se come todas las papas envenenadas del rival.

## Archivos

| Archivo | Contenido |
|---|---|
| `Tablero.h` | Clase `Tablero`: la matriz, colocar papas, comer papas y conteo recursivo |
| `Jugador.h` | Clase `Jugador`: nombre y su tablero |
| `Juego.h` | Clase `Juego`: los 2 jugadores, turnos, quién gana |
| `main.cpp` | Interfaz gráfica: pantallas, botones, dibujo de los tableros y clicks |

Valores de la matriz: `0` papa sana, `1` envenenada, `2` sana comida, `3` envenenada comida.

## Cómo compilar (Windows)

1. Instala raylib desde https://raysan5.itch.io/raylib (el instalador trae su propio compilador, w64devkit, en `C:\raylib`).
2. Abre `C:\raylib\w64devkit\w64devkit.exe`, entra a la carpeta del proyecto con `cd` y compila:

```
g++ main.cpp -o papa.exe -O2 -lraylib -lopengl32 -lgdi32 -lwinmm
```

3. Ejecuta `papa.exe`.

En Linux: `g++ main.cpp -o papa -lraylib -lGL -lm -lpthread -ldl -lrt -lX11`
