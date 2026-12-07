#include "raylib.h"

#include "EstadoPuzzle.h"

#include <vector>
#include <string>

using namespace std;

int main()
{
    InitWindow(
        1000,
        700,
        "8 Puzzle"
    );

    SetTargetFPS(60);

    EstadoPuzzle puzzle;

    puzzle.mezclar(15);

    while(
        !WindowShouldClose()
    )
    {
        BeginDrawing();

        ClearBackground(
            DARKBLUE
        );

        DrawText(
            "8 Puzzle",
            380,
            30,
            50,
            WHITE
        );

        vector<vector<int>> tablero =
            puzzle.getTablero();

        for(
            int i = 0;
            i < 3;
            i++
        )
        {
            for(
                int j = 0;
                j < 3;
                j++
            )
            {
                int valor =
                    tablero[i][j];

                int x =
                    300 +
                    j * 120;

                int y =
                    140 +
                    i * 120;

                Rectangle ficha =
                {
                    (float)x,
                    (float)y,
                    100,
                    100
                };

                if(valor != 0)
                {
                    DrawRectangleRounded(
                        ficha,
                        0.2f,
                        10,
                        SKYBLUE
                    );

                    string texto =
                        to_string(
                            valor
                        );

                    DrawText(
                        texto.c_str(),
                        x + 35,
                        y + 25,
                        40,
                        BLACK
                    );
                }

                if(
                    IsMouseButtonPressed(
                        MOUSE_LEFT_BUTTON
                    )
                )
                {
                    Vector2 mouse =
                        GetMousePosition();

                    if(
                        CheckCollisionPointRec(
                            mouse,
                            ficha
                        )
                    )
                    {
                        puzzle.moverPorPosicion(
                            i,
                            j
                        );
                    }
                }
            }
        }

        DrawText(
            "R = Facil",
            30,
            180,
            25,
            WHITE
        );

        DrawText(
            "T = Dificil",
            30,
            220,
            25,
            WHITE
        );

        if(
            IsKeyPressed(KEY_R)
        )
        {
            puzzle = EstadoPuzzle();

            puzzle.mezclar(15);
        }

        if(
            IsKeyPressed(KEY_T)
        )
        {
            puzzle = EstadoPuzzle();

            puzzle.mezclar(60);
        }

        if(
            puzzle.esMeta()
        )
        {
            DrawText(
                "GANASTE!",
                340,
                560,
                50,
                GREEN
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}