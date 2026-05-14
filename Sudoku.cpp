#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9
#define CELL_SIZE 50

int sel_fila, sel_columna, sudoku[SIZE][SIZE], x, y, i, j, inicio_fila, inicio_columna, num, pos;
int temp;
int anchoBarra;
int altoBarra;
int xInicio;
int yInicio;
int anchoPantalla;
int altoPantalla;
int gd = DETECT, gm;
char key;

// Declaraciones de funciones
bool es_valido(int tablero[SIZE][SIZE], int fila, int columna, int num);
bool rellenar_sudoku(int tablero[SIZE][SIZE]);
void generar_sudoku_completo(int sudoku[SIZE][SIZE]);
void generar_sudoku_con_17_numeros(int sudoku[SIZE][SIZE]);
void dibujar_tablero(int tablero[SIZE][SIZE], int sel_fila, int sel_columna);
void pantallaDeCarga();
int main() {
    pantallaDeCarga(); // Mostrar la pantalla de carga
    initgraph(&gd, &gm, "");

    sudoku[SIZE][SIZE] = {0};
    generar_sudoku_con_17_numeros(sudoku);
    outtextxy( 300 , 40, "Cargando...");

    sel_fila = -1, sel_columna = -1;

while (true) {
    dibujar_tablero(sudoku, sel_fila, sel_columna);
    delay(100);

    // Detectar clic del mouse
    if (ismouseclick(WM_LBUTTONDOWN)) {
        x = mousex();
        y = mousey();
        clearmouseclick(WM_LBUTTONDOWN);

        sel_fila = y / CELL_SIZE;
        sel_columna = x / CELL_SIZE;
    }

    // Detectar entrada de teclado
    if (kbhit()) {
        key = getch();
        if (key >= '1' && key <= '9') {
            num = key - '0';
            if (sel_fila != -1 && sel_columna != -1 && sudoku[sel_fila][sel_columna] == 0) {
                if (es_valido(sudoku, sel_fila, sel_columna, num)) {
                    sudoku[sel_fila][sel_columna] = num;
                } else {
                    // Mostrar mensaje de número no válido
                    setcolor(RED);
                    char mensaje[30];
                    sprintf(mensaje, "Numero %d incorrecto", num);
                    
                    outtextxy(150, 200, mensaje); 
                    delay(500); 

                    setcolor(WHITE);
                    bar(450, 300, 650, 320); 
                }
            }
        } else if (key == 27) { 
            break;
        }
    }
}

closegraph();
    return 0;
}
// Función principal para la pantalla de carga
void pantallaDeCarga() {

    

    initgraph(&gd, &gm, "");

    anchoPantalla = getmaxx();
    altoPantalla = getmaxy();

    // Configuración de la pantalla de carga
    anchoBarra = 300;
    altoBarra = 30;
    xInicio = (anchoPantalla - anchoBarra) / 2;
    yInicio = (altoPantalla - altoBarra) / 2;

    // Dibujar el título "SUDOKU" en la parte superior
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 7); // Fuente grande
    setcolor(YELLOW); // Color amarillo
    outtextxy(anchoPantalla / 2 - 190, 50, "SUDOKU");
    
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 2); // Fuente grande
    setcolor(BLUE); // Color 
    outtextxy(anchoPantalla / 2 - 100, 350, "Proyecto Final");
    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2); // Fuente grande
    setcolor(GREEN); // Color 
    outtextxy(anchoPantalla / 2 - 250, 400, "CASTAÑEDA NOGUERÓN GAEL IGNACIO");
    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2); // Fuente grande
    setcolor(GREEN); // Color 
    outtextxy(anchoPantalla / 2 - 250, 430, "HERNANDEZ NOCHEBUENA SALVADOR");

    // Dibujar borde de la barra de carga
    setcolor(WHITE);
    rectangle(xInicio, yInicio, xInicio + anchoBarra, yInicio + altoBarra);
    settextstyle(SIMPLEX_FONT, HORIZ_DIR, 2);
    outtextxy(anchoPantalla / 2 - 80, yInicio - 40, "Cargando...");

    // Simular la carga
    for (i = 0; i <= anchoBarra; i++) {
        setcolor(GREEN);
        bar(xInicio, yInicio, xInicio + i, yInicio + altoBarra); // Llenar la barra
        delay(30); // Retardo para simular carga
    }

    // Mensaje de carga completada
    setcolor(WHITE);
    outtextxy(anchoPantalla / 2 - 100, yInicio + altoBarra + 20, "Carga completada!");

    delay(2000); // Espera antes de cerrar
    closegraph();
}

// Función principal para el juego Sudoku


// Verificar si un número es válido en una posición específica
bool es_valido(int tablero[SIZE][SIZE], int fila, int columna, int num) {
    for (i = 0; i < SIZE; i++) {
        if (tablero[fila][i] == num || tablero[i][columna] == num) return false;
    }
    inicio_fila = (fila / 3) * 3;
    inicio_columna = (columna / 3) * 3;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (tablero[inicio_fila + i][inicio_columna + j] == num) return false;
        }
    }
    return true;
}

// Funciones para rellenar el tablero
bool rellenar_sudoku(int tablero[SIZE][SIZE]) {
    for (int fila = 0; fila < SIZE; fila++) {
        for (int columna = 0; columna < SIZE; columna++) {
            if (tablero[fila][columna] == 0) {
                int nums[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
                for (i = 0; i < SIZE; i++) {
                    j = rand() % SIZE;
                    temp = nums[i];
                    nums[i] = nums[j];
                    nums[j] = temp;
                }
                for (int i = 0; i < SIZE; i++) {
                    if (es_valido(tablero, fila, columna, nums[i])) {
                        tablero[fila][columna] = nums[i];
                        if (rellenar_sudoku(tablero)) return true;
                        tablero[fila][columna] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void generar_sudoku_completo(int sudoku[SIZE][SIZE]) {
    rellenar_sudoku(sudoku);
}

void generar_sudoku_con_17_numeros(int sudoku[SIZE][SIZE]) {
    generar_sudoku_completo(sudoku);
    int posiciones[SIZE * SIZE][2], index = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            posiciones[index][0] = i;
            posiciones[index][1] = j;
            index++;
        }
    }
    srand(time(NULL));
    for (i = 80; i > 0; i--) {
        j = rand() % (i + 1);
        int temp[2] = {posiciones[i][0], posiciones[i][1]};
        posiciones[i][0] = posiciones[j][0];
        posiciones[i][1] = posiciones[j][1];
        posiciones[j][0] = temp[0];
        posiciones[j][1] = temp[1];
    }
    int contador = SIZE * SIZE;
    for (i = 0; i < SIZE * SIZE; i++) {
        int fila = posiciones[i][0];
        int columna = posiciones[i][1];
        if (sudoku[fila][columna] != 0) {
            sudoku[fila][columna] = 0;
            contador--;
        }
        if (contador == 38) break;
    }
}

// Dibujar el tablero
void dibujar_tablero(int tablero[SIZE][SIZE], int sel_fila, int sel_columna) {
    cleardevice();
    setbkcolor(WHITE);
    setcolor(BLACK);
    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2); // Fuente grande
    setcolor(GREEN); // Color 
    outtextxy(450,100, "De click en ");
    outtextxy(450,125, "la casilla");
    outtextxy(450,150, "que desee");
    outtextxy(450,200, "Ingrese el");
    outtextxy(450,225, "numero");
    outtextxy(450,250, "correcto");

    for (i = 0; i <= SIZE; i++) {
        pos = i * CELL_SIZE;
        setcolor(i % 3 == 0 ? BLACK : CYAN);
        line(pos, 0, pos, SIZE * CELL_SIZE);
        line(0, pos, SIZE * CELL_SIZE, pos);
    }

    setcolor(BLACK);
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (tablero[i][j] != 0) {
                char num[2];
                sprintf(num, "%d", tablero[i][j]);
                outtextxy(j * CELL_SIZE + CELL_SIZE / 2 - 10, i * CELL_SIZE + CELL_SIZE / 2 - 10, num);
            }
        }
    }

    if (sel_fila != -1 && sel_columna != -1) {
        setcolor(RED);
        rectangle(sel_columna * CELL_SIZE, sel_fila * CELL_SIZE,
                  (sel_columna + 1) * CELL_SIZE, (sel_fila + 1) * CELL_SIZE);
    }
}

