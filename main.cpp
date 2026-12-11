#include <graphics.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>

using namespace std;

const int VIDAS_INICIALES = 5;
const int PUNTOS_POR_PAR  = 100;
const int COSTO_PISTA     = 30;
const int VALOR_TRAMPA    = -1;


class Carta {
private:
    int valor;   
    int estado;  // 0 = Oculta, 1 = Volteada, 2 = Emparejada

public:
    Carta() { valor = 0; estado = 0; }

    void configurar(int v) { valor = v; estado = 0; }
    int getValor()  { return valor; }
    int getEstado() { return estado; }
    bool esTrampa() { return valor == VALOR_TRAMPA; }

    void voltear()   { if (estado == 0) estado = 1; }
    void ocultar()   { if (estado == 1) estado = 0; }
    void emparejar() { estado = 2; }
};


class Tablero {
private:
    Carta grid[4][5]; 
    int filas;
    int cols;

public:
    Tablero() { filas = 4; cols = 4; }

    void inicializar(int f, int c) {
        filas = f;
        cols = c;
        int total = filas * cols;
        int valores[20];
        int k = 0;

      
        valores[k++] = VALOR_TRAMPA;
        valores[k++] = VALOR_TRAMPA;
        int pareja = 1;
        while (k < total) {
            valores[k++] = pareja;
            valores[k++] = pareja;
            pareja++;
        }

        
        srand(time(0));
        for (int i = total - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int aux = valores[i];
            valores[i] = valores[j];
            valores[j] = aux;
        }

        
        k = 0;
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                grid[i][j].configurar(valores[k++]);
            }
        }
    }

    int getFilas() { return filas; }
    int getCols()  { return cols; }
    Carta& getCarta(int f, int c) { return grid[f][c]; }

    // RECURSIVA 1: Cuenta cuántas cartas faltan por emparejar (ignorando trampas)
    int contarRestantesRec(int f, int c) {
        if (f == filas) return 0;                            
        if (c == cols)  return contarRestantesRec(f + 1, 0); 
        int falta = 0;
        if (!grid[f][c].esTrampa() && grid[f][c].getEstado() != 2) {
            falta = 1;
        }
        return falta + contarRestantesRec(f, c + 1);
    }

    // RECURSIVA 2: Calcula el puntaje sumando 50 pts por cada carta emparejada (100 por par)
    int calcularPuntajeRec(int f, int c) {
        if (f == filas) return 0;
        if (c == cols)  return calcularPuntajeRec(f + 1, 0);

        int pts = 0;
        if (grid[f][c].getEstado() == 2) {
            pts = PUNTOS_POR_PAR / 2;
        }
        return pts + calcularPuntajeRec(f, c + 1);
    }

    // RECURSIVA 3: Busca la primera carta oculta (que no sea trampa) para dar pista
    bool buscarPistaRec(int f, int c, int &resF, int &resC) {
        if (f == filas) return false;
        if (c == cols)  return buscarPistaRec(f + 1, 0, resF, resC);

        if (grid[f][c].getEstado() == 0 && !grid[f][c].esTrampa()) {
            resF = f;
            resC = c;
            return true;
        }
        return buscarPistaRec(f, c + 1, resF, resC);
    }

    // RECURSIVA 4: Busca la pareja exacta de un número 'val' en otra posición
    bool buscarParejaRec(int f, int c, int val, int exF, int exC, int &resF, int &resC) {
        if (f == filas) return false;
        if (c == cols)  return buscarParejaRec(f + 1, 0, val, exF, exC, resF, resC);

        if (!(f == exF && c == exC) && grid[f][c].getValor() == val && grid[f][c].getEstado() == 0) {
            resF = f;
            resC = c;
            return true;
        }
        return buscarParejaRec(f, c + 1, val, exF, exC, resF, resC);
    }

    bool juegoGanado() { return contarRestantesRec(0, 0) == 0; }
};


class Juego {
private:
    Tablero tablero;
    int vidas;
    int intentos;
    int bonusPuntos;
    int selF1, selC1, selF2, selC2; /
    int cartasVolteadas;           
    int pistaF1, pistaC1, pistaF2, pistaC2;

public:
    Juego() { iniciar(4, 4); }

    void iniciar(int f, int c) {
        tablero.inicializar(f, c);
        vidas = VIDAS_INICIALES;
        intentos = 0;
        bonusPuntos = 50;
        selF1 = selC1 = selF2 = selC2 = -1;
        pistaF1 = pistaC1 = pistaF2 = pistaC2 = -1;
        cartasVolteadas = 0;
    }

    int getPuntajeTotal() {
        return tablero.calcularPuntajeRec(0, 0) + bonusPuntos;
    }

    void dibujar() {
        setbkcolor(COLOR(30, 35, 45));
        cleardevice();

        //Barra superior (Puntaje, Vidas y Botones)
        setcolor(WHITE);
        settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
        char hud[80];
        sprintf(hud, "PTS: %d  |  VIDAS: %d  |  INTENTOS: %d", getPuntajeTotal(), vidas, intentos);
        outtextxy(30, 20, hud);

        // Botones superiores: PISTA, 4x4, 4x5
        setfillstyle(SOLID_FILL, COLOR(210, 140, 20));
        bar(460, 15, 550, 50);
        outtextxy(475, 22, (char*)"PISTA");

        setfillstyle(SOLID_FILL, COLOR(46, 160, 67));
        bar(560, 15, 630, 50);
        outtextxy(572, 22, (char*)"4x4");

        setfillstyle(SOLID_FILL, COLOR(190, 60, 70));
        bar(640, 15, 710, 50);
        outtextxy(652, 22, (char*)"4x5");

      // Dibujar matriz de cartas
        int margenX = 50, margenY = 75;
        int tam = 105, espacio = 15;

        for (int f = 0; f < tablero.getFilas(); f++) {
            for (int c = 0; c < tablero.getCols(); c++) {
                int x1 = margenX + c * (tam + espacio);
                int y1 = margenY + f * (tam + espacio);
                int x2 = x1 + tam;
                int y2 = y1 + tam;

                Carta& carta = tablero.getCarta(f, c);
                int est = carta.getEstado();
                bool esPista = (f == pistaF1 && c == pistaC1) || (f == pistaF2 && c == pistaC2);

                if (est == 0) {
                    // CARTA OCULTA: Amarilla si es pista, Azul si está normal
                    if (esPista) {
                        setfillstyle(SOLID_FILL, COLOR(230, 180, 30));
                    } else {
                        setfillstyle(SOLID_FILL, COLOR(45, 110, 190));
                    }
                    bar(x1, y1, x2, y2);
                    setcolor(WHITE);
                    rectangle(x1, y1, x2, y2);
                    outtextxy(x1 + 45, y1 + 40, (char*)"?");
                } else {
                    // CARTA DESCUBIERTA: Elegimos color de fondo y color de letra
                    int colorFondo;
                    int colorLetra;
                    char texto[10];

                    if (carta.esTrampa()) {
                        colorFondo = COLOR(200, 50, 60); // Rojo
                        colorLetra = WHITE;
                        sprintf(texto, "X");
                    } else if (est == 2) {
                        colorFondo = COLOR(46, 160, 67); // Verde
                        colorLetra = WHITE;
                        sprintf(texto, "%d", carta.getValor());
                    } else {
                        colorFondo = WHITE;              // Blanca
                        colorLetra = BLACK;
                        sprintf(texto, "%d", carta.getValor());
                    }

                    setfillstyle(SOLID_FILL, colorFondo);
                    bar(x1, y1, x2, y2);
                    setcolor(BLACK);
                    rectangle(x1, y1, x2, y2);

                    setbkcolor(colorFondo);
                    setcolor(colorLetra);
                    outtextxy(x1 + 45, y1 + 40, texto);
                    setbkcolor(COLOR(30, 35, 45));
                }
            }
        }

      // Mensajes de Victoria o Derrota
        settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
        if (vidas <= 0) {
            setcolor(LIGHTRED);
            outtextxy(140, 565, (char*)"DERROTA - SIN VIDAS (Elige 4x4 o 4x5)");
        } else if (tablero.juegoGanado()) {
            setcolor(YELLOW);
            outtextxy(150, 565, (char*)"!VICTORIA! (Elige 4x4 o 4x5)");
        }
    }

    void activarPista() {
        if (getPuntajeTotal() < COSTO_PISTA) return;
        int f1, c1, f2, c2;

        // Usa las funciones recursivas 3 y 4 para encontrar una pareja oculta
        if (tablero.buscarPistaRec(0, 0, f1, c1)) {
            int val = tablero.getCarta(f1, c1).getValor();
            if (tablero.buscarParejaRec(0, 0, val, f1, c1, f2, c2)) {
                bonusPuntos -= COSTO_PISTA;
                pistaF1 = f1; pistaC1 = c1;
                pistaF2 = f2; pistaC2 = c2;
                dibujar();
                delay(1000); 
                pistaF1 = pistaC1 = pistaF2 = pistaC2 = -1;
                dibujar();
            }
        }
    }

    void procesarClic(int mx, int my) {
        // 1. Verificar si hizo clic en los botones de arriba
        if (my >= 15 && my <= 50) {
            if (mx >= 460 && mx <= 550 && vidas > 0 && !tablero.juegoGanado()) activarPista();
            if (mx >= 560 && mx <= 630) { iniciar(4, 4); dibujar(); }
            if (mx >= 640 && mx <= 710) { iniciar(4, 5); dibujar(); }
            return;
        }

        if (vidas <= 0 || tablero.juegoGanado()) return;

        // 2. Convertir píxeles del mouse (mx, my) a fila y columna (f, c)
        int margenX = 50, margenY = 75;
        int tam = 105, espacio = 15;
        int c = (mx - margenX) / (tam + espacio);
        int f = (my - margenY) / (tam + espacio);

        if (f >= 0 && f < tablero.getFilas() && c >= 0 && c < tablero.getCols()) {
            int x1 = margenX + c * (tam + espacio);
            int y1 = margenY + f * (tam + espacio);
            if (mx > x1 + tam || my > y1 + tam) return; // Clic en el espacio vacío entre cartas

            Carta& elegida = tablero.getCarta(f, c);
            if (elegida.getEstado() != 0) return; // Si ya está volteada, ignorar

            elegida.voltear();

            // Si tocó carta trampa (-1), pierde 1 vida
            if (elegida.esTrampa()) {
                vidas--;
                if (cartasVolteadas == 1) {
                    dibujar();
                    delay(700);
                    tablero.getCarta(selF1, selC1).ocultar();
                    cartasVolteadas = 0;
                }
                dibujar();
                return;
            }

            // Si es la primera carta del turno
            if (cartasVolteadas == 0) {
                selF1 = f; selC1 = c;
                cartasVolteadas = 1;
                dibujar();
            }
            // Si es la segunda carta del turno
            else if (cartasVolteadas == 1) {
                selF2 = f; selC2 = c;
                intentos++;
                dibujar();

                Carta& c1 = tablero.getCarta(selF1, selC1);
                Carta& c2 = tablero.getCarta(selF2, selC2);

                if (c1.getValor() == c2.getValor()) {
                    c1.emparejar();
                    c2.emparejar();
                } else {
                    delay(800); 
                    c1.ocultar();
                    c2.ocultar();
                }
                cartasVolteadas = 0;
                dibujar();
            }
        }
    }

    void ejecutar() {
        initwindow(740, 620, "Memorama - Proyecto Final POO");
        dibujar();

        while (!kbhit()) {
            if (ismouseclick(WM_LBUTTONDOWN)) {
                int x, y;
                getmouseclick(WM_LBUTTONDOWN, x, y);
                procesarClic(x, y);
            }
            delay(30);
        }
        closegraph();
    }  
};


int main() {
    Juego memorama;
    memorama.ejecutar();
    return 0;
}
