#include "raylib.h"
#include "EstadoPuzzle.h"
#include "SolucionadorAStar.h"
#include "GestorArchivos.h"

#include <vector>
#include <string>
#include <queue>
#include <set>
#include <stack>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <utility>

using namespace std;

// pantallas o modos que tiene la interfaz
enum VistaApp {
    VISTA_MANUAL,
    VISTA_INTELIGENTE,
    VISTA_RANKING
};

// nodo parecido al de A* pero para la busqueda que usa la pantalla
struct NodoBusquedaUI {
    vector<vector<int>> estado;
    int g;
    int h;
    int f;
    NodoBusquedaUI* padre;
};

struct ComparadorBusquedaUI {
    bool operator()(NodoBusquedaUI* a, NodoBusquedaUI* b) const {
        return a->f > b->f;
    }
};

// pinta un boton y regresa true si le dieron clic encima
static bool DibujarBoton(Rectangle rect, const char* texto, Color baseColor, Color hoverColor, Color textColor = WHITE) {
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, rect);
    DrawRectangleRounded(rect, 0.2f, 8, hover ? hoverColor : baseColor);
    DrawRectangleLinesEx(rect, 1.5f, Fade(WHITE, 0.35f));

    // centra el texto dentro del boton
    int fontSize = 18;
    int textWidth = MeasureText(texto, fontSize);
    int tx = (int)(rect.x + (rect.width - textWidth) / 2.0f);
    int ty = (int)(rect.y + (rect.height - fontSize) / 2.0f);
    DrawText(texto, tx, ty, fontSize, textColor);

    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

// dibuja el tablero y mueve las fichas si estamos en modo interactivo
static void DibujarTablero(
    const vector<vector<int>>& tablero,
    int origenX,
    int origenY,
    int tamFicha,
    int separacion,
    int fichaSugerida,
    bool interactivo,
    EstadoPuzzle* puzzleManual,
    int* movimientosManual,
    bool* puntajeGuardadoPartida
)
{
    Vector2 mouse = GetMousePosition();
    bool clic = interactivo && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int valor = tablero[i][j];
            int x = origenX + j * (tamFicha + separacion);
            int y = origenY + i * (tamFicha + separacion);

            Rectangle rec = { (float)x, (float)y, (float)tamFicha, (float)tamFicha };

            // el 0 es el hueco vacio, se dibuja oscuro y pasamos a la siguiente casilla
            if (valor == 0) {
                DrawRectangleRounded(rec, 0.2f, 8, Fade(BLACK, 0.25f));
                DrawRectangleLinesEx(rec, 1.5f, Fade(RAYWHITE, 0.2f));
                continue;
            }

            bool esSugerida = (valor == fichaSugerida);
            bool hover = interactivo && CheckCollisionPointRec(mouse, rec);

            // resalta en dorado si es la ficha que sugiere A*
            Color colorFicha = esSugerida ? GOLD : (hover ? Color{ 150, 215, 255, 255 } : SKYBLUE);
            DrawRectangleRounded(rec, 0.2f, 10, colorFicha);

            if (esSugerida) {
                DrawRectangleLinesEx(rec, 3.0f, YELLOW);
            }

            string txt = to_string(valor);
            int fontSize = 42;
            int tw = MeasureText(txt.c_str(), fontSize);
            DrawText(txt.c_str(), x + (tamFicha - tw) / 2, y + (tamFicha - fontSize) / 2, fontSize, BLACK);

            // si le dio clic a esta ficha y el movimiento es valido, suma un movimiento
            if (clic && hover && puzzleManual != nullptr && movimientosManual != nullptr && puntajeGuardadoPartida != nullptr) {
                if (!puzzleManual->esMeta() && puzzleManual->moverPorPosicion(i, j)) {
                    (*movimientosManual)++;
                    *puntajeGuardadoPartida = false;
                }//if
            }//if
        }//j
    }//i
}

// revisa cual ficha conviene mover en el siguiente turno
static int ObtenerFichaSugeridaAStar(
    SolucionadorAStar& solver,
    const vector<vector<int>>& actual,
    const vector<vector<int>>& meta
)
{
    auto vecinos = solver.generarVecinos(actual);
    if (vecinos.empty()) {
        return -1;
    }

    int mejorF = 1000000000;
    vector<vector<int>> mejorVecino = vecinos[0];

    // busca el siguiente estado con menor costo estimado
    for (const auto& vec : vecinos) {
        int g = 1;
        int h = solver.distanciaManhattan(vec, meta);
        int f = g + h;
        if (f < mejorF) {
            mejorF = f;
            mejorVecino = vec;
        }//if
    }//for

    // compara tablero actual vs el mejor vecino para ver que ficha cambio
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (actual[i][j] != mejorVecino[i][j] && actual[i][j] != 0) {
                return actual[i][j];
            }//if
        }//j
    }//i

    return -1;
}

// arma toda la lista de tableros desde el inicio hasta la meta
static vector<vector<vector<int>>> CalcularCaminoAStar(
    SolucionadorAStar& solver,
    const vector<vector<int>>& inicio,
    const vector<vector<int>>& meta,
    int maxExpandidos = 25000
)
{
    vector<vector<vector<int>>> camino;
    vector<NodoBusquedaUI*> todosNodos;

    // libera la memoria de los nodos creados durante la busqueda
    auto limpiarNodos = [&]() {
        for (NodoBusquedaUI* n : todosNodos) {
            delete n;
        }
        todosNodos.clear();
        };

    if (inicio == meta) {
        camino.push_back(inicio);
        return camino;
    }

    priority_queue<NodoBusquedaUI*, vector<NodoBusquedaUI*>, ComparadorBusquedaUI> abiertos;
    set<string> cerrados;
    NodoBusquedaUI* raiz = new NodoBusquedaUI{
        inicio,
        0,
        solver.distanciaManhattan(inicio, meta),
        solver.distanciaManhattan(inicio, meta),
        nullptr
    };
    todosNodos.push_back(raiz);
    abiertos.push(raiz);

    int expandidos = 0;

    while (!abiertos.empty() && expandidos < maxExpandidos) {
        NodoBusquedaUI* actual = abiertos.top();
        abiertos.pop();

        // cuando encuentra la meta, saca el camino hacia atras y lo ordena
        if (actual->estado == meta) {
            stack<vector<vector<int>>> pila;
            NodoBusquedaUI* temp = actual;
            while (temp != nullptr) {
                pila.push(temp->estado);
                temp = temp->padre;
            }
            while (!pila.empty()) {
                camino.push_back(pila.top());
                pila.pop();
            }
            limpiarNodos();
            return camino;
        }

        string clave = solver.serializar(actual->estado);
        if (cerrados.count(clave)) {
            continue;
        }
        cerrados.insert(clave);
        expandidos++;

        auto vecinos = solver.generarVecinos(actual->estado);
        for (const auto& vec : vecinos) {
            string claveVecino = solver.serializar(vec);
            if (cerrados.count(claveVecino)) {
                continue;
            }
            int g = actual->g + 1;
            int h = solver.distanciaManhattan(vec, meta);
            NodoBusquedaUI* hijo = new NodoBusquedaUI{ vec, g, h, g + h, actual };
            todosNodos.push_back(hijo);
            abiertos.push(hijo);
        }
    }

    limpiarNodos();
    return camino;
}

// lee los puntajes del archivo y los acomoda de mayor a menor
static vector<pair<string, int>> LeerRankingOrdenado(const string& rutaArchivo)
{
    vector<pair<string, int>> lista;
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        return lista;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string nombre;
        string puntosStr;

        // separa por coma: alias,puntos
        if (getline(ss, nombre, ',') && getline(ss, puntosStr)) {
            try
            {
                int pts = stoi(puntosStr);
                lista.push_back({ nombre, pts });
            }
            catch (...)
            {
                // si alguna linea viene rara o corrupta, la brinca
            }
        }
    }

    sort(lista.begin(), lista.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
        });
    return lista;
}

int main() {
    InitWindow(1040, 720, "8 Puzzle - Estructuras de Datos II");
    SetTargetFPS(60);

    VistaApp vistaActual = VISTA_MANUAL;

    // variables del modo manual
    EstadoPuzzle puzzleManual;
    puzzleManual.mezclar(15);
    int movimientosManual = 0;
    int puntajeGuardado = 0;
    bool puntajeGuardadoPartida = false;
    int fichaSugerida = -1;

    string alias = "Jugador1";
    bool editandoAlias = false;

    SolucionadorAStar solver;
    GestorArchivos gestor;

    // variables del modo inteligente para ver la resolucion paso a paso
    EstadoPuzzle puzzleInteligente;
    puzzleInteligente.mezclar(18);
    vector<vector<int>> inicioInteligente = puzzleInteligente.getTablero();
    vector<vector<int>> metaInteligente = {
        { 1, 2, 3 },
        { 4, 5, 6 },
        { 7, 8, 0 }
    };
    vector<vector<vector<int>>> trazaSolucion;
    int indicePaso = 0;
    bool reproduciendoAuto = false;
    float temporizadorPaso = 0.0f;
    string estadoBusquedaMsg = "Listo para resolver con A*";

    while (!WindowShouldClose()) {
        // detecta si le dieron clic a la cajita del alias
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Rectangle cajaAlias = { 760.0f, 18.0f, 250.0f, 34.0f };
            editandoAlias = CheckCollisionPointRec(GetMousePosition(), cajaAlias);
        }

        // permite escribir el alias letra por letra cuando la caja esta activa
        if (editandoAlias) {
            int tecla = GetCharPressed();
            while (tecla > 0) {
                if (tecla >= 32 && tecla <= 126 && alias.size() < 18) {
                    alias.push_back((char)tecla);
                }
                tecla = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !alias.empty()) {
                alias.pop_back();
            }
            if (IsKeyPressed(KEY_ENTER)) {
                editandoAlias = false;
            }
        }

        // guarda puntos una sola vez al terminar el puzzle
        if (vistaActual == VISTA_MANUAL && puzzleManual.esMeta() && !puntajeGuardadoPartida) {
            int ganados = 100 - movimientosManual;
            if (ganados < 0) ganados = 0;
            puntajeGuardado += ganados;
            string nombreFinal = alias.empty() ? "Anonimo" : alias;
            gestor.guardarPuntaje(nombreFinal, puntajeGuardado);
            puntajeGuardadoPartida = true;
            fichaSugerida = -1;
        }

        // avanza solo cada cierto tiempo si esta en reproduccion automatica
        if (vistaActual == VISTA_INTELIGENTE && reproduciendoAuto && !trazaSolucion.empty()) {
            temporizadorPaso += GetFrameTime();
            if (temporizadorPaso >= 0.55f) {
                temporizadorPaso = 0.0f;
                if (indicePaso + 1 < (int)trazaSolucion.size()) {
                    indicePaso++;
                }
                else {
                    reproduciendoAuto = false;
                }
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 15, 52, 118, 255 });

        // barra superior de pestanas y alias
        if (DibujarBoton({ 25, 18, 150, 36 }, "Modo Manual",
            vistaActual == VISTA_MANUAL ? SKYBLUE : Color{ 30, 80, 160, 255 },
            Color{ 70, 140, 220, 255 },
            vistaActual == VISTA_MANUAL ? BLACK : WHITE)) {
            vistaActual = VISTA_MANUAL;
            reproduciendoAuto = false;
        }

        if (DibujarBoton({ 185, 18, 175, 36 }, "Modo Inteligente",
            vistaActual == VISTA_INTELIGENTE ? SKYBLUE : Color{ 30, 80, 160, 255 },
            Color{ 70, 140, 220, 255 },
            vistaActual == VISTA_INTELIGENTE ? BLACK : WHITE)) {
            vistaActual = VISTA_INTELIGENTE;
            // toma el tablero que llevabas en manual para resolverlo ahi
            inicioInteligente = puzzleManual.getTablero();
            trazaSolucion.clear();
            indicePaso = 0;
            reproduciendoAuto = false;
            estadoBusquedaMsg = "Listo para resolver con A*";
        }

        if (DibujarBoton({ 370, 18, 130, 36 }, "Ranking",
            vistaActual == VISTA_RANKING ? SKYBLUE : Color{ 30, 80, 160, 255 },
            Color{ 70, 140, 220, 255 },
            vistaActual == VISTA_RANKING ? BLACK : WHITE)) {
            vistaActual = VISTA_RANKING;
            reproduciendoAuto = false;
        }

        DrawText("Alias:", 705, 25, 20, WHITE);
        Rectangle cajaAlias = { 760.0f, 18.0f, 250.0f, 34.0f };
        DrawRectangleRounded(cajaAlias, 0.15f, 6, editandoAlias ? WHITE : Color{ 230, 240, 255, 255 });
        DrawRectangleLinesEx(cajaAlias, 2.0f, editandoAlias ? GOLD : LIGHTGRAY);
        DrawText(alias.c_str(), 770, 25, 20, BLACK);

        if (vistaActual == VISTA_MANUAL) {
            DrawText("8 PUZZLE - MODO MANUAL", 330, 74, 34, WHITE);

            string infoMov = "Movimientos: " + to_string(movimientosManual);
            string infoPts = "Puntos acumulados: " + to_string(puntajeGuardado);
            DrawText(infoMov.c_str(), 30, 130, 22, RAYWHITE);
            DrawText(infoPts.c_str(), 30, 162, 22, GOLD);

            if (DibujarBoton({ 30, 210, 220, 42 }, "Nuevo juego (facil)", Color{ 35, 110, 190, 255 }, Color{ 60, 145, 230, 255 })) {
                puzzleManual = EstadoPuzzle();
                puzzleManual.mezclar(15);
                movimientosManual = 0;
                puntajeGuardadoPartida = false;
                fichaSugerida = -1;
            }

            if (DibujarBoton({ 30, 262, 220, 42 }, "Nuevo juego (dificil)", Color{ 35, 110, 190, 255 }, Color{ 60, 145, 230, 255 })) {
                puzzleManual = EstadoPuzzle();
                puzzleManual.mezclar(60);
                movimientosManual = 0;
                puntajeGuardadoPartida = false;
                fichaSugerida = -1;
            }

            if (DibujarBoton({ 30, 314, 220, 42 }, "Sugerir Movimiento", Color{ 195, 135, 20, 255 }, Color{ 230, 165, 30, 255 }, BLACK)) {
                if (!puzzleManual.esMeta()) {
                    fichaSugerida = ObtenerFichaSugeridaAStar(solver, puzzleManual.getTablero(), metaInteligente);
                }
            }

            if (fichaSugerida != -1) {
                string sugTxt = "Sugerencia A*: ficha " + to_string(fichaSugerida);
                DrawText(sugTxt.c_str(), 30, 370, 20, YELLOW);
            }

            vector<vector<int>> tableroActual = puzzleManual.getTablero();
            int prevMov = movimientosManual;

            DibujarTablero(
                tableroActual,
                340,
                140,
                115,
                15,
                fichaSugerida,
                true,
                &puzzleManual,
                &movimientosManual,
                &puntajeGuardadoPartida
            );

            // quita la sugerencia vieja si el jugador ya hizo un movimiento
            if (movimientosManual != prevMov) {
                fichaSugerida = -1;
            }

            if (puzzleManual.esMeta()) {
                DrawText("GANASTE! Puntaje guardado.", 320, 540, 32, LIME);
            }
        }
        else if (vistaActual == VISTA_INTELIGENTE) {
            DrawText("8 PUZZLE - MODO INTELIGENTE (A*)", 280, 74, 34, WHITE);

            if (DibujarBoton({ 30, 130, 220, 40 }, "Aleatorizar Inicio", Color{ 35, 110, 190, 255 }, Color{ 60, 145, 230, 255 })) {
                EstadoPuzzle temp;
                temp.mezclar(24);
                inicioInteligente = temp.getTablero();
                trazaSolucion.clear();
                indicePaso = 0;
                reproduciendoAuto = false;
                estadoBusquedaMsg = "Nuevo estado inicial generado";
            }

            if (DibujarBoton({ 30, 180, 220, 40 }, "Resolver con A*", Color{ 30, 150, 85, 255 }, Color{ 45, 185, 110, 255 })) {
                reproduciendoAuto = false;
                trazaSolucion = CalcularCaminoAStar(solver, inicioInteligente, metaInteligente);
                indicePaso = 0;
                if (trazaSolucion.empty()) {
                    estadoBusquedaMsg = "No se encontro solucion en el limite";
                }
                else {
                    estadoBusquedaMsg = "Solucion hallada en " + to_string((int)trazaSolucion.size() - 1) + " pasos";
                }
            }

            if (DibujarBoton({ 30, 235, 105, 38 }, "< Paso", Color{ 50, 95, 165, 255 }, Color{ 80, 125, 195, 255 })) {
                reproduciendoAuto = false;
                if (!trazaSolucion.empty() && indicePaso > 0) {
                    indicePaso--;
                }
            }

            if (DibujarBoton({ 145, 235, 105, 38 }, "Paso >", Color{ 50, 95, 165, 255 }, Color{ 80, 125, 195, 255 })) {
                reproduciendoAuto = false;
                if (!trazaSolucion.empty() && indicePaso + 1 < (int)trazaSolucion.size()) {
                    indicePaso++;
                }
            }

            if (DibujarBoton({ 30, 283, 220, 38 }, reproduciendoAuto ? "Pausar Auto" : "Reproducir Paso a Paso",
                Color{ 180, 120, 25, 255 }, Color{ 215, 150, 35, 255 }, BLACK)) {
                if (!trazaSolucion.empty()) {
                    reproduciendoAuto = !reproduciendoAuto;
                }
            }

            DrawText(estadoBusquedaMsg.c_str(), 30, 340, 19, YELLOW);

            vector<vector<int>> tableroMostrar = trazaSolucion.empty() ? inicioInteligente : trazaSolucion[indicePaso];
            string etiquetaPaso = trazaSolucion.empty()
                ? "Estado Inicial"
                : ("Paso " + to_string(indicePaso) + " de " + to_string((int)trazaSolucion.size() - 1));

            DrawText(etiquetaPaso.c_str(), 350, 116, 22, RAYWHITE);
            DibujarTablero(tableroMostrar, 350, 148, 110, 14, -1, false, nullptr, nullptr, nullptr);

            // mini tablero meta a la derecha
            DrawText("Meta deseada:", 760, 148, 20, WHITE);
            DibujarTablero(metaInteligente, 760, 180, 62, 8, -1, false, nullptr, nullptr, nullptr);
        }
        else if (vistaActual == VISTA_RANKING) {
            DrawText("TABLA DE PUNTUACIONES (RANKING)", 270, 74, 34, WHITE);

            vector<pair<string, int>> ranking = LeerRankingOrdenado("puntajes.txt");
            if (ranking.empty()) {
                DrawText("Aun no hay puntajes registrados en puntajes.txt", 260, 200, 24, LIGHTGRAY);
            }
            else {
                // muestra maximo 15 lugares para que quepan bien en la ventana
                int maxMostrar = min((int)ranking.size(), 15);
                for (int i = 0; i < maxMostrar; i++) {
                    string fila = to_string(i + 1) + ". " + ranking[i].first + "  --->  " + to_string(ranking[i].second) + " pts";
                    int yFila = 135 + i * 34;
                    DrawText(fila.c_str(), 280, yFila, 24, i == 0 ? GOLD : WHITE);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}