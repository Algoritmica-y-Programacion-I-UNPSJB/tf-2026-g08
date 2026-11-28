#ifndef LOGICA_H
#define LOGICA_H

#define MAX_CARTAS 312
#define MAX_MANO 180
#define MAX_JUGADORES 20

enum palos {
    CORAZONES,
    PICAS,
    TREBOL,
    DIAMANTES
};

enum posCartas {
    DOS = 2, TRES, CUATRO, CINCO, SEIS, SIETE,
    OCHO, NUEVE, DIEZ, J, Q, K, A
};

struct cartas {
    enum palos palo;
    enum posCartas posCarta;
    int puntos;
};

typedef struct Juego {
    struct cartas mazo[MAX_CARTAS];
    struct cartas jugador[MAX_MANO];
    struct cartas crupier[MAX_MANO];

    int cantidadMazos;
    int totalCartas;
    int indiceMazo;

    int contJugador;
    int contCrupier;

    int puntosJugador;
    int puntosCrupier;

    int saldo;

    int apuesta;
    int apuestaPares;
    int apuesta21;

    int gananciasTotales;

    int turnoTerminado;
    int rondaTerminada;
    int mostrarOculta;

    char mensaje[180];
    char mensajePares[120];
    char mensaje21[120];

} Juego;

void InicializarJuego(Juego *j);
void PrepararMazo(Juego *j, int cantidadMazos);
void RepartirInicio(Juego *j);

void PedirCartaJugador(Juego *j);
void Plantarse(Juego *j);
void DoblarApuesta(Juego *j);

void ResolverRonda(Juego *j);
void ResolverApuestasLaterales(Juego *j);
void NuevaRonda(Juego *j);

int AgregarFicha(Juego *j, int tipoApuesta, int valor);
int ConfirmarApuestas(Juego *j);

void GuardarRanking(const char *nombre, int ganancia);
int LeerRanking(char nombres[][31], int ganancias[], int maximo);

int CalcularPuntos(const struct cartas mano[], int cantidad);

const char *NombreCarta(int valor);
const char *NombrePalo(int palo);

#endif