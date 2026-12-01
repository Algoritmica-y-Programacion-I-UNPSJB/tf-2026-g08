#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "estructuras.h"

void limpiarPantalla();
int verificarEntrada(int *numero);
int mostrarMenu(int *opcion);
void comoJugar();
void MostrarFichas(int saldo, int apuestaGeneral, int apuestasAcumuladas);
int RealizarApuestaBlackjack(int *saldo, int *apuesta, int *apuesta2, int *apuesta3);
int RealizarApuestaPares(int *saldo, int *apuesta, int *apuesta2, int *apuesta3);
int RealizarApuesta21(int *saldo, int *apuesta, int *apuesta2, int *apuesta3);
void reiniciarApuestas(int *apuesta, int *apuesta2, int *apuesta3, int *aux1, int *aux2, int *aux3);
void mezclarMazo(struct cartas mazo[], int totalCartas);
void repartirCartasInicio(struct cartas manoJugador[], struct cartas manoCrupier[], struct cartas mazo[], int *puntosJugador, int *puntosCrupier, int *contJugador, int *contCrupier, int *indiceMazo);
void MostrarTotalGanancia(int *gananciasTotales, int *saldo);
void resolverParesPerfectos(struct cartas manoJugador[], int *apuesta2, int *saldo, int *gananciasTotales);
void pedirCarta(struct cartas manoJugador[], struct cartas mazo[], int *puntosJugador, int *contJugador, int *indiceMazo, int *numCartaJugador);
void preguntarCarta(struct cartas manoJugador[], struct cartas mazo[], int *puntosJugador, int *contJugador, int *indiceMazo, int *numCartaJugador, int *apuesta, int *saldo);
void mostrarCartaCrupier(struct cartas manoCrupier[], int *puntosCrupier);
void pedirCartaCrupier(struct cartas manoCrupier[], struct cartas mazo[], int *puntosCrupier, int *contCrupier, int *indiceMazo, int *puntosJugador, int *numCartaCrupier);
void preguntarCantMazos(int *cantidadMazos, int *totalCartas);
void inicializarMazo(struct cartas mazo[], int cantidadMazos);
void comprobarCantCartas(struct cartas mazo[], int *cantidadMazos, int *totalCartas, int *indiceMazo);
void resolucionRonda(int *puntosJugador, int *puntosCrupier, int *saldo, int *apuesta, int *apuesta2, int *apuesta3, int *opcion, int *gananciasTotales);
void actualizarRanking(char nombre[], int ganancia);
void preguntarApuesta(int *aux1, int *aux2, int *aux3, int *saldo, int *salir, int *opcionMenu, char nombre[], int *gananciasTotales);
int comprobarApuestas(int *saldo, int *apuesta, int *apuesta2, int *apuesta3);
void mostrarRanking();
void DesarrolloApuesta21(struct cartas manoJugador[], struct cartas manoCrupier[], int *saldo, int apuesta3, int *gananciasTotales);
void pedirNombre(char nombre[]);

#endif
