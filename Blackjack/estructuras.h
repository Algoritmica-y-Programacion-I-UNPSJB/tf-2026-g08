#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

struct Fichas {                             //delcaro las fichas
    int f10;
    int f50;
    int f100;
    int f500;
    int f1000; 
};

// DEFINIR LAS CARTAS,LOS VALORES, Y EL MAZO
enum palos {

    CORAZONES,    //0     ROJO
    PICAS,        //1     NEGRO
    TREBOL,       //2     NEGRO
    DIAMANTES     //3     ROJO

};

extern char *nombrePalos[];
extern char *nombreCartas[];

enum posCartas {

    DOS = 2,
    TRES,
    CUATRO,
    CINCO,
    SEIS, // 13 VALORES
    SIETE,
    OCHO,
    NUEVE,
    DIEZ,
    J,
    Q,
    K,
    A

};

struct cartas {

    enum palos palo;
    enum posCartas posCarta;
    int puntos;

};

#endif
