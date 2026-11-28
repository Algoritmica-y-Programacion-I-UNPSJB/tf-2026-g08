#include "interfaz.h"
#include "raylib.h"

#include <stdio.h>
#include <string.h>

#define ANCHO 1200
#define ALTO 800

#define VERDE (Color){18,91,59,255}
#define VERDE_OSCURO (Color){8,55,38,255}
#define ORO (Color){230,190,85,255}

typedef enum {
    INGRESAR_NOMBRE,
    MENU,
    ELEGIR_MAZOS,
    APUESTAS,
    JUEGO,
    RESULTADO,
    RANKING,
    REGLAS
} Pantalla;

static int Boton(Rectangle r, const char *txt, int activo) {
    Vector2 m = GetMousePosition();
    int dentro = CheckCollisionPointRec(m, r);

    DrawRectangleRounded(
        r,
        0.18f,
        8,
        dentro ? (Color){218,178,83,255} : (Color){36,115,77,255}
    );

    DrawRectangleRoundedLinesEx(r, 0.18f, 8, 2, ORO);

    int tam = 20;
    int w = MeasureText(txt, tam);

    DrawText(
        txt,
        (int)(r.x + r.width / 2 - w / 2),
        (int)(r.y + r.height / 2 - tam / 2),
        tam,
        RAYWHITE
    );

    return activo && dentro &&
           IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

static int BotonGrande(Rectangle r, const char *txt, int activo) {
    Vector2 m = GetMousePosition();
    int dentro = CheckCollisionPointRec(m, r);

    DrawRectangleRounded(
        r,
        0.18f,
        8,
        dentro ? (Color){218,178,83,255} : (Color){36,115,77,255}
    );

    DrawRectangleRoundedLinesEx(r, 0.18f, 8, 2, ORO);

    int tam = 22;
    int w = MeasureText(txt, tam);

    DrawText(
        txt,
        (int)(r.x + r.width / 2 - w / 2),
        (int)(r.y + r.height / 2 - tam / 2),
        tam,
        RAYWHITE
    );

    return activo && dentro &&
           IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

static void TextoCentrado(const char *s, int y, int tam, Color c) {
    DrawText(
        s,
        ANCHO / 2 - MeasureText(s, tam) / 2,
        y,
        tam,
        c
    );
}

static void CartaDibujar(struct cartas c, int x, int y, int oculta) {
    Rectangle r = {(float)x, (float)y, 92, 132};

    DrawRectangleRounded(
        r,
        0.09f,
        8,
        oculta ? (Color){35,55,100,255} : RAYWHITE
    );

    DrawRectangleRoundedLinesEx(
        r,
        0.09f,
        8,
        2,
        oculta ? ORO : (Color){30,30,30,255}
    );

    if (oculta) {
        DrawText("?", x + 30, y + 35, 55, ORO);
        return;
    }

    Color col = (
        c.palo == CORAZONES ||
        c.palo == DIAMANTES
    ) ? RED : BLACK;

    const char *s = NombreCarta(c.posCarta);
    DrawText(s, x + 8, y + 8, 25, col);

    const char *p = NombrePalo(c.palo);
    int anchoPalo = MeasureText(p, 12);

    DrawText(
        p,
        x + (92 - anchoPalo) / 2,
        y + 58,
        12,
        col
    );

    DrawText(s, x + 65, y + 103, 20, col);
}

static void MostrarMano(
    const char *titulo,
    const struct cartas mano[],
    int n,
    int x,
    int y,
    int ocultarSegunda
) {
    DrawText(titulo, x, y - 32, 24, RAYWHITE);

    for (int i = 0; i < n; i++) {
        CartaDibujar(
            mano[i],
            x + i * 105,
            y,
            ocultarSegunda && i == 1
        );
    }
}

static void PanelSaldo(const Juego *j) {
    DrawRectangleRounded(
        (Rectangle){20,18,350,76},
        0.15f,
        8,
        VERDE_OSCURO
    );

    DrawText(
        TextFormat("SALDO  $%d", j->saldo),
        40,
        31,
        24,
        ORO
    );

    DrawText(
        TextFormat("GANANCIA NETA  $%d", j->gananciasTotales),
        40,
        61,
        16,
        RAYWHITE
    );
}

static void Mesa(void) {
    ClearBackground(VERDE);

    DrawEllipse(
        600,
        400,
        510,
        340,
        VERDE_OSCURO
    );

    DrawEllipseLines(
        600,
        400,
        510,
        340,
        ORO
    );
}

void EjecutarInterfaz(void) {
    InitWindow(ANCHO, ALTO, "Blackjack - Casino");
    SetTargetFPS(60);

    Juego j;
    InicializarJuego(&j);

    Pantalla pantalla = INGRESAR_NOMBRE;

    char nombre[31] = "";
    int cursorNombre = 0;

    int rankingGuardado = 0;

    while (!WindowShouldClose()) {
        Mesa();

        if (pantalla != INGRESAR_NOMBRE) {
            PanelSaldo(&j);
        }

        // INGRESAR NOMBRE

        if (pantalla == INGRESAR_NOMBRE) {
            TextoCentrado("BLACKJACK", 180, 54, ORO);
            TextoCentrado("Ingresa tu nombre de usuario", 270, 26, RAYWHITE);
            TextoCentrado("(Sin espacios)", 305, 18, RAYWHITE);

            DrawRectangle(420, 365, 360, 50, RAYWHITE);

            DrawText(nombre, 435, 378, 24, DARKGRAY);

            int ch = GetCharPressed();

            while (ch > 0) {
                if (ch >= 33 && ch <= 125 && cursorNombre < 30) {
                    nombre[cursorNombre++] = (char)ch;
                    nombre[cursorNombre] = '\0';
                }

                ch = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && cursorNombre > 0) {
                nombre[--cursorNombre] = '\0';
            }

            if (Boton(
                (Rectangle){440,470,320,58},
                "CONTINUAR",
                cursorNombre > 0
            )) {
                pantalla = MENU;
            }

            if (cursorNombre > 0 && IsKeyPressed(KEY_ENTER)) {
                pantalla = MENU;
            }
        }

        // MENU PRINCIPAL

        else if (pantalla == MENU) {
            TextoCentrado("BLACKJACK", 155, 54, ORO);

            TextoCentrado(
                TextFormat("Bienvenido, %s", nombre),
                220,
                24,
                RAYWHITE
            );

            if (Boton((Rectangle){440,310,320,58}, "JUGAR", 1)) {
                InicializarJuego(&j);
                rankingGuardado = 0;
                pantalla = ELEGIR_MAZOS;
            }

            if (Boton((Rectangle){440,390,320,58}, "RANKING", 1)) {
                pantalla = RANKING;
            }

            if (Boton((Rectangle){440,470,320,58}, "COMO JUGAR", 1)) {
                pantalla = REGLAS;
            }

            if (Boton((Rectangle){440,550,320,58}, "SALIR", 1)) {
                break;
            }
        }

        // ELEGIR MAZOS

        else if (pantalla == ELEGIR_MAZOS) {
            TextoCentrado(
                "SELECCIONA LA CANTIDAD DE MAZOS",
                230,
                30,
                RAYWHITE
            );

            for (int i = 3; i <= 6; i++) {
                if (Boton(
                    (Rectangle){
                        300 + (i - 3) * 155,
                        330,
                        125,
                        65
                    },
                    TextFormat("%d MAZOS", i),
                    1
                )) {
                    PrepararMazo(&j, i);
                    NuevaRonda(&j);
                    pantalla = APUESTAS;
                }
            }
        }

        // APUESTAS

        else if (pantalla == APUESTAS) {
            TextoCentrado("REALIZAR APUESTAS", 125, 32, ORO);

            DrawText(
                "Elegi que apuestas queres incluir y agrega fichas.",
                300,
                180,
                20,
                RAYWHITE
            );

            const char *nombres[] = {
                "BLACKJACK",
                "PARES PERFECTOS",
                "21 + 3"
            };

            int *vals[] = {
                &j.apuesta,
                &j.apuestaPares,
                &j.apuesta21
            };

            for (int i = 0; i < 3; i++) {
                DrawText(nombres[i], 220, 250 + i * 105, 22, RAYWHITE);

                DrawText(
                    TextFormat("$%d", *vals[i]),
                    500,
                    250 + i * 105,
                    24,
                    ORO
                );

                if (Boton((Rectangle){620,240+i*105,80,48}, "+10", 1)) {
                    AgregarFicha(&j, i, 10);
                }

                if (Boton((Rectangle){710,240+i*105,80,48}, "+50", 1)) {
                    AgregarFicha(&j, i, 50);
                }

                if (Boton((Rectangle){800,240+i*105,80,48}, "+100", 1)) {
                    AgregarFicha(&j, i, 100);
                }

                if (Boton((Rectangle){890,240+i*105,80,48}, "+500", 1)) {
                    AgregarFicha(&j, i, 500);
                }

                if (Boton((Rectangle){980,240+i*105,80,48}, "+1000", 1)) {
                    AgregarFicha(&j, i, 1000);
                }
            }

            DrawText(
                TextFormat(
                    "Total apostado: $%d",
                    j.apuesta + j.apuestaPares + j.apuesta21
                ),
                300,
                590,
                24,
                ORO
            );

            DrawText(j.mensaje, 300, 635, 18, RAYWHITE);

            if (Boton((Rectangle){420,690,180,55}, "CONFIRMAR", 1)) {
                if (ConfirmarApuestas(&j)) {
                    pantalla = j.rondaTerminada ? RESULTADO : JUEGO;
                }
            }

            if (Boton((Rectangle){620,690,160,55}, "VOLVER", 1)) {
                if (!rankingGuardado && j.gananciasTotales > 0) {
                    GuardarRanking(nombre, j.gananciasTotales);
                    rankingGuardado = 1;
                }

                pantalla = MENU;
            }
        }

        // JUEGO Y RESULTADO

        else if (pantalla == JUEGO || pantalla == RESULTADO) {
            TextoCentrado("MESA DE BLACKJACK", 120, 30, ORO);

            MostrarMano(
                "CRUPIER",
                j.crupier,
                j.contCrupier,
                365,
                190,
                !j.mostrarOculta
            );

            if (j.mostrarOculta) {
                DrawText(
                    TextFormat("Puntos: %d", j.puntosCrupier),
                    365,
                    340,
                    24,
                    RAYWHITE
                );
            } else {
                DrawText(
                    TextFormat("Puntos visibles: %d", j.crupier[0].puntos),
                    365,
                    340,
                    24,
                    RAYWHITE
                );
            }

            MostrarMano(
                "JUGADOR",
                j.jugador,
                j.contJugador,
                365,
                475,
                0
            );

            DrawText(
                TextFormat("Puntos: %d", j.puntosJugador),
                365,
                620,
                24,
                RAYWHITE
            );

            DrawText(
                TextFormat("Apuesta Blackjack: $%d", j.apuesta),
                700,
                440,
                20,
                RAYWHITE
            );

            DrawText(
                TextFormat("Apuesta Pares Perfectos: $%d", j.apuestaPares),
                700,
                470,
                20,
                RAYWHITE
            );

            DrawText(
                TextFormat("Apuesta 21+3: $%d", j.apuesta21),
                700,
                500,
                20,
                RAYWHITE
            );

            DrawText(j.mensaje, 300, 650, 22, ORO);

            if (j.mensajePares[0]) {
                DrawText(j.mensajePares, 300, 680, 19, RAYWHITE);
            }

            if (j.mensaje21[0]) {
                DrawText(j.mensaje21, 300, 705, 19, RAYWHITE);
            }

            if (pantalla == JUEGO && !j.rondaTerminada) {
                if (BotonGrande(
                    (Rectangle){390,740,170,45},
                    "PEDIR CARTA",
                    1
                )) {
                    PedirCartaJugador(&j);
                }

                if (BotonGrande(
                    (Rectangle){570,740,170,45},
                    "PLANTARSE",
                    1
                )) {
                    Plantarse(&j);
                }

                if (
                    j.contJugador == 2 &&
                    j.apuesta > 0 &&
                    BotonGrande(
                        (Rectangle){750,740,130,45},
                        "DOBLAR",
                        1
                    )
                ) {
                    DoblarApuesta(&j);
                }

                if (j.rondaTerminada) {
                    pantalla = RESULTADO;
                }
            }

            else if (j.rondaTerminada) {
                if (j.saldo >= 10) {
                    if (BotonGrande(
                        (Rectangle){490,740,220,45},
                        "SIGUIENTE RONDA",
                        1
                    )) {
                        NuevaRonda(&j);
                        pantalla = APUESTAS;
                    }
                } else {
                    if (BotonGrande(
                        (Rectangle){490,740,220,45},
                        "FINALIZAR PARTIDA",
                        1
                    )) {
                        if (!rankingGuardado && j.gananciasTotales > 0) {
                            GuardarRanking(nombre, j.gananciasTotales);
                            rankingGuardado = 1;
                        }

                        pantalla = MENU;
                    }
                }
            }
        }

        // RANKING

        else if (pantalla == RANKING) {
            TextoCentrado("RANKING", 150, 38, ORO);

            char ns[MAX_JUGADORES][31];
            int gs[MAX_JUGADORES];

            int n = LeerRanking(ns, gs, MAX_JUGADORES);

            if (n == 0) {
                TextoCentrado(
                    "Todavia no hay jugadores registrados",
                    260,
                    22,
                    RAYWHITE
                );
            }

            for (int i = 0; i < n; i++) {
                DrawText(
                    TextFormat("%2d. %-20s  $%d", i + 1, ns[i], gs[i]),
                    350,
                    220 + i * 30,
                    20,
                    RAYWHITE
                );
            }

            if (Boton((Rectangle){440,700,320,55}, "VOLVER", 1)) {
                pantalla = MENU;
            }
        }

        // REGLAS

        else if (pantalla == REGLAS) {
            TextoCentrado("COMO SE JUEGA", 140, 36, ORO);

            const char *lineas[] = {
                "Acercate lo mas posible a 21 sin pasarte.",
                "Las cartas 2-10 valen su numero; J, Q y K valen 10.",
                "El As vale 1 u 11 segun convenga.",
                "El crupier pide con 16 o menos y se planta con 17 o mas.",
                "Pares Perfectos: mismo valor (6x, 12x o 25x).",
                "21+3: escalera de color 40x, trio 30x, escalera 10x, color 5x, par 1x.",
                "La apuesta principal paga 1:1; Blackjack natural paga 3:2.",
                "En caso de empate, recuperas tu apuesta."
            };

            for (int i = 0; i < 8; i++) {
                DrawText(
                    lineas[i],
                    170,
                    220 + i * 45,
                    19,
                    RAYWHITE
                );
            }

            if (Boton((Rectangle){440,650,320,55}, "VOLVER", 1)) {
                pantalla = MENU;
            }
        }

        EndDrawing();
    }

    CloseWindow();
}