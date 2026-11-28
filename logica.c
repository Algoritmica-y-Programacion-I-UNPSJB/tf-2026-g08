#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "logica.h"

#define ARCHIVO_RANKING "ranking.txt"

static int ValorCarta(enum posCartas carta) {
    if (carta == J || carta == Q || carta == K) {
        return 10;
    }

    if (carta == A) {
        return 11;
    }

    return carta;
}

const char *NombreCarta(int valor) {
    static const char *nombres[] = {
        "", "", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K", "A"
    };

    if (valor < 2 || valor > 14) {
        return "?";
    }

    return nombres[valor];
}

const char *NombrePalo(int palo) {
    static const char *nombres[] = {
        "CORAZONES",
        "PICAS",
        "TREBOL",
        "DIAMANTES"
    };

    if (palo < 0 || palo > 3) {
        return "?";
    }

    return nombres[palo];
}

int CalcularPuntos(const struct cartas mano[], int cantidad) {
    int puntos = 0;
    int ases = 0;

    for (int i = 0; i < cantidad; i++) {
        puntos += ValorCarta(mano[i].posCarta);

        if (mano[i].posCarta == A) {
            ases++;
        }
    }

    while (puntos > 21 && ases > 0) {
        puntos -= 10;
        ases--;
    }

    return puntos;
}

static int EsBlackjackNatural(const struct cartas mano[], int cantidad) {
    if (cantidad != 2) {
        return 0;
    }

    int tieneAs = 0;
    int tieneDiez = 0;

    for (int i = 0; i < cantidad; i++) {
        if (mano[i].posCarta == A) {
            tieneAs = 1;
        }

        if (ValorCarta(mano[i].posCarta) == 10) {
            tieneDiez = 1;
        }
    }

    return tieneAs && tieneDiez;
}

void InicializarJuego(Juego *j) {
    memset(j, 0, sizeof(Juego));

    j->saldo = 10000;
    j->cantidadMazos = 4;

    strcpy(j->mensaje, "Seleccione sus apuestas.");
    strcpy(j->mensajePares, "");
    strcpy(j->mensaje21, "");

    srand((unsigned int)time(NULL));

    PrepararMazo(j, j->cantidadMazos);
}

void PrepararMazo(Juego *j, int cantidadMazos) {
    if (cantidadMazos < 3) {
        cantidadMazos = 3;
    }

    if (cantidadMazos > 6) {
        cantidadMazos = 6;
    }

    j->cantidadMazos = cantidadMazos;
    j->totalCartas = cantidadMazos * 52;
    j->indiceMazo = 0;

    int contador = 0;

    for (int mazo = 0; mazo < cantidadMazos; mazo++) {
        for (int palo = 0; palo < 4; palo++) {
            for (int carta = DOS; carta <= A; carta++) {
                j->mazo[contador].palo = palo;
                j->mazo[contador].posCarta = carta;
                j->mazo[contador].puntos = ValorCarta(carta);

                contador++;
            }
        }
    }

    for (int i = j->totalCartas - 1; i > 0; i--) {
        int aleatorio = rand() % (i + 1);

        struct cartas auxiliar = j->mazo[i];
        j->mazo[i] = j->mazo[aleatorio];
        j->mazo[aleatorio] = auxiliar;
    }
}

static struct cartas SacarCarta(Juego *j) {
    if (j->indiceMazo >= j->totalCartas) {
        PrepararMazo(j, j->cantidadMazos);
    }

    return j->mazo[j->indiceMazo++];
}

void RepartirInicio(Juego *j) {
    j->contJugador = 0;
    j->contCrupier = 0;

    j->puntosJugador = 0;
    j->puntosCrupier = 0;

    j->turnoTerminado = 0;
    j->rondaTerminada = 0;
    j->mostrarOculta = 0;

    strcpy(j->mensaje, "Tu turno: pedir carta o plantarse.");
    strcpy(j->mensajePares, "");
    strcpy(j->mensaje21, "");

    /* Repartir las dos cartas del jugador y las dos del crupier. */
    j->jugador[j->contJugador++] = SacarCarta(j);
    j->crupier[j->contCrupier++] = SacarCarta(j);

    j->jugador[j->contJugador++] = SacarCarta(j);
    j->crupier[j->contCrupier++] = SacarCarta(j);

    j->puntosJugador = CalcularPuntos(j->jugador, j->contJugador);
    j->puntosCrupier = CalcularPuntos(j->crupier, 1);

    /* Resolver las apuestas laterales. */
    ResolverApuestasLaterales(j);

    /* Si no apostó al Blackjack, la ronda termina aquí. */
    if (j->apuesta == 0) {
        j->turnoTerminado = 1;
        j->rondaTerminada = 1;
        j->mostrarOculta = 1;

        strcpy(j->mensaje, "Ronda finalizada. Se resolvieron las apuestas laterales.");

        return;
    }

    /* Si tiene Blackjack natural, termina automáticamente su turno. */
    if (EsBlackjackNatural(j->jugador, j->contJugador)) {
        Plantarse(j);
    }
}

void PedirCartaJugador(Juego *j) {
    if (j->turnoTerminado || j->rondaTerminada) {
        return;
    }

    if (j->contJugador >= MAX_MANO) {
        return;
    }

    j->jugador[j->contJugador++] = SacarCarta(j);

    j->puntosJugador = CalcularPuntos(j->jugador, j->contJugador);

    if (j->puntosJugador > 21) {
        j->turnoTerminado = 1;
        j->mostrarOculta = 1;

        strcpy(j->mensaje, "Te pasaste de 21. Perdiste.");

        ResolverRonda(j);
    } else if (j->puntosJugador == 21) {
        Plantarse(j);
    }
}

void Plantarse(Juego *j) {
    if (j->turnoTerminado || j->rondaTerminada) {
        return;
    }

    j->turnoTerminado = 1;
    j->mostrarOculta = 1;

    while (j->puntosCrupier < 17 && j->contCrupier < MAX_MANO) {
        j->crupier[j->contCrupier++] = SacarCarta(j);
        j->puntosCrupier = CalcularPuntos(j->crupier, j->contCrupier);
    }

    ResolverRonda(j);
}

void DoblarApuesta(Juego *j) {
    if (j->turnoTerminado || j->rondaTerminada) {
        return;
    }

    if (j->contJugador != 2 || j->apuesta <= 0) {
        return;
    }

    if (j->saldo < j->apuesta) {
        strcpy(j->mensaje, "No tienes saldo suficiente para doblar.");
        return;
    }

    j->saldo -= j->apuesta;

    /* La apuesta adicional no es una perdida hasta resolver la ronda. */
    j->apuesta *= 2;

    PedirCartaJugador(j);

    if (!j->rondaTerminada) {
        Plantarse(j);
    }
}

static int EsColorIgual(int palo1, int palo2) {
    int rojo1 = (palo1 == CORAZONES || palo1 == DIAMANTES);
    int rojo2 = (palo2 == CORAZONES || palo2 == DIAMANTES);

    return rojo1 == rojo2;
}

void ResolverApuestasLaterales(Juego *j) {
    strcpy(j->mensajePares, "");
    strcpy(j->mensaje21, "");

    /* PARES PERFECTOS */

    if (j->apuestaPares > 0 && j->contJugador >= 2) {
        struct cartas c1 = j->jugador[0];
        struct cartas c2 = j->jugador[1];

        int multiplicador = 0;

        if (c1.posCarta == c2.posCarta) {
            if (c1.palo == c2.palo) {
                multiplicador = 25;
            } else if (EsColorIgual(c1.palo, c2.palo)) {
                multiplicador = 12;
            } else {
                multiplicador = 6;
            }
        }

        if (multiplicador > 0) {
            int premio = j->apuestaPares * multiplicador;

            j->saldo += premio;

            /* Se resta la apuesta inicial para calcular la ganancia neta. */
            j->gananciasTotales += premio - j->apuestaPares;

            sprintf(j->mensajePares,
                    "Pares Perfectos: ganaste x%d.",
                    multiplicador);
        } else {
            j->gananciasTotales -= j->apuestaPares;

            strcpy(j->mensajePares,
                   "Pares Perfectos: sin premio.");
        }
    }

    /* 21+3 */

    if (j->apuesta21 > 0 && j->contJugador >= 2 && j->contCrupier >= 1) {
        struct cartas cartas[3];

        cartas[0] = j->jugador[0];
        cartas[1] = j->jugador[1];
        cartas[2] = j->crupier[0];

        int valores[3];
        int palosIguales = 1;
        int mismoValor = 1;

        for (int i = 0; i < 3; i++) {
            valores[i] = cartas[i].posCarta;

            if (cartas[i].palo != cartas[0].palo) {
                palosIguales = 0;
            }

            if (cartas[i].posCarta != cartas[0].posCarta) {
                mismoValor = 0;
            }
        }

        int ordenados[3] = {
            valores[0],
            valores[1],
            valores[2]
        };

        for (int i = 0; i < 2; i++) {
            for (int k = i + 1; k < 3; k++) {
                if (ordenados[i] > ordenados[k]) {
                    int auxiliar = ordenados[i];
                    ordenados[i] = ordenados[k];
                    ordenados[k] = auxiliar;
                }
            }
        }

        int escalera =
            ordenados[1] == ordenados[0] + 1 &&
            ordenados[2] == ordenados[1] + 1;

        int multiplicador = 0;

        if (palosIguales && escalera) {
            multiplicador = 40;
        } else if (mismoValor) {
            multiplicador = 30;
        } else if (escalera) {
            multiplicador = 10;
        } else if (palosIguales) {
            multiplicador = 5;
        } else {
            int pares = 0;

            if (valores[0] == valores[1]) pares++;
            if (valores[0] == valores[2]) pares++;
            if (valores[1] == valores[2]) pares++;

            if (pares > 0) {
                multiplicador = 1;
            }
        }

        if (multiplicador > 0) {
            int premio = j->apuesta21 * multiplicador;

            j->saldo += premio;

            /* Se resta la apuesta inicial para calcular la ganancia neta. */
            j->gananciasTotales += premio - j->apuesta21;

            sprintf(j->mensaje21,
                    "21+3: ganaste x%d.",
                    multiplicador);
        } else {
            j->gananciasTotales -= j->apuesta21;

            strcpy(j->mensaje21, "21+3: sin premio.");
        }
    }
}

void ResolverRonda(Juego *j) {
    if (j->rondaTerminada) {
        return;
    }

    j->mostrarOculta = 1;

    if (j->contCrupier == 2) {
        j->puntosCrupier = CalcularPuntos(j->crupier, j->contCrupier);
    }

    int blackjackJugador =
        EsBlackjackNatural(j->jugador, j->contJugador);

    int blackjackCrupier =
        EsBlackjackNatural(j->crupier, j->contCrupier);

    if (j->puntosJugador > 21) {
        strcpy(j->mensaje, "Perdiste: superaste los 21 puntos.");
        j->gananciasTotales -= j->apuesta;
    } else if (blackjackJugador && blackjackCrupier) {
        strcpy(j->mensaje, "Ambos tienen Blackjack. Empate.");

        j->saldo += j->apuesta;
    } else if (blackjackJugador) {
        strcpy(j->mensaje, "¡BLACKJACK! Ganaste 3:2.");

        int premio = (j->apuesta * 3) / 2;

        j->saldo += j->apuesta + premio;
        j->gananciasTotales += premio;
    } else if (blackjackCrupier) {
        strcpy(j->mensaje, "El crupier tiene Blackjack.");

        j->gananciasTotales -= j->apuesta;
    } else if (j->puntosCrupier > 21) {
        strcpy(j->mensaje, "¡El crupier se pasó! Ganaste.");

        j->saldo += j->apuesta * 2;
        j->gananciasTotales += j->apuesta;
    } else if (j->puntosJugador > j->puntosCrupier) {
        strcpy(j->mensaje, "¡Ganaste la ronda!");

        j->saldo += j->apuesta * 2;
        j->gananciasTotales += j->apuesta;
    } else if (j->puntosJugador == j->puntosCrupier) {
        strcpy(j->mensaje, "Empate. Recuperas tu apuesta.");

        j->saldo += j->apuesta;
    } else {
        strcpy(j->mensaje, "El crupier gano la ronda.");

        j->gananciasTotales -= j->apuesta;
    }

    j->rondaTerminada = 1;
}

void NuevaRonda(Juego *j) {
    j->contJugador = 0;
    j->contCrupier = 0;

    j->puntosJugador = 0;
    j->puntosCrupier = 0;

    j->apuesta = 0;
    j->apuestaPares = 0;
    j->apuesta21 = 0;

    j->turnoTerminado = 0;
    j->rondaTerminada = 0;
    j->mostrarOculta = 0;

    strcpy(j->mensaje, "Seleccione sus apuestas.");
    strcpy(j->mensajePares, "");
    strcpy(j->mensaje21, "");
}

int AgregarFicha(Juego *j, int tipoApuesta, int valor) {
    if (j->rondaTerminada || j->turnoTerminado) {
        return 0;
    }

    if (valor <= 0 || j->saldo < valor) {
        return 0;
    }

    int *apuesta = NULL;

    switch (tipoApuesta) {
        case 0:
            /* Blackjack: sin límite fijo. */
            apuesta = &j->apuesta;
            break;

        case 1:
            /* Pares Perfectos: máximo 1000. */
            apuesta = &j->apuestaPares;

            if (*apuesta + valor > 1000) {
                return 0;
            }
            break;

        case 2:
            /* 21+3: máximo 1000. */
            apuesta = &j->apuesta21;

            if (*apuesta + valor > 1000) {
                return 0;
            }
            break;

        default:
            return 0;
    }

    *apuesta += valor;
    j->saldo -= valor;

    return 1;
}

int ConfirmarApuestas(Juego *j) {
    if (j->apuesta == 0 &&
        j->apuestaPares == 0 &&
        j->apuesta21 == 0) {
        strcpy(j->mensaje, "Debes realizar al menos una apuesta.");
        return 0;
    }

    RepartirInicio(j);

    return 1;
}

void GuardarRanking(const char *nombre, int ganancia) {
    if (ganancia <= 0 || nombre == NULL || nombre[0] == '\0') {
        return;
    }

    char nombres[MAX_JUGADORES][31];
    int ganancias[MAX_JUGADORES];

    int cantidad = LeerRanking(nombres, ganancias, MAX_JUGADORES);
    int encontrado = -1;

    for (int i = 0; i < cantidad; i++) {
        if (strcmp(nombres[i], nombre) == 0) {
            encontrado = i;
            break;
        }
    }

    if (encontrado >= 0) {
        if (ganancia > ganancias[encontrado]) {
            ganancias[encontrado] = ganancia;
        }
    } else if (cantidad < MAX_JUGADORES) {
        strncpy(nombres[cantidad], nombre, 30);
        nombres[cantidad][30] = '\0';

        ganancias[cantidad] = ganancia;
        cantidad++;
    } else {
        int menor = 0;

        for (int i = 1; i < cantidad; i++) {
            if (ganancias[i] < ganancias[menor]) {
                menor = i;
            }
        }

        if (ganancia > ganancias[menor]) {
            strncpy(nombres[menor], nombre, 30);
            nombres[menor][30] = '\0';

            ganancias[menor] = ganancia;
        }
    }

    for (int i = 0; i < cantidad - 1; i++) {
        for (int k = i + 1; k < cantidad; k++) {
            if (ganancias[k] > ganancias[i]) {
                int auxGanancia = ganancias[i];
                ganancias[i] = ganancias[k];
                ganancias[k] = auxGanancia;

                char auxNombre[31];

                strcpy(auxNombre, nombres[i]);
                strcpy(nombres[i], nombres[k]);
                strcpy(nombres[k], auxNombre);
            }
        }
    }

    FILE *archivo = fopen(ARCHIVO_RANKING, "w");

    if (archivo == NULL) {
        return;
    }

    for (int i = 0; i < cantidad; i++) {
        fprintf(archivo, "%s %d\n", nombres[i], ganancias[i]);
    }

    fclose(archivo);
}

int LeerRanking(char nombres[][31], int ganancias[], int maximo) {
    FILE *archivo = fopen(ARCHIVO_RANKING, "r");

    if (archivo == NULL) {
        return 0;
    }

    int cantidad = 0;

    while (cantidad < maximo &&
           fscanf(archivo, "%30s %d",
                  nombres[cantidad],
                  &ganancias[cantidad]) == 2) {
        cantidad++;
    }

    fclose(archivo);

    return cantidad;
}