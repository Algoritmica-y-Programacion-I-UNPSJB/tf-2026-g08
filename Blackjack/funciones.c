#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "funciones.h"

void limpiarPantalla() {

    system("clear");

}

int verificarEntrada(int *numero) {

    char entrada[50];
    char sobrante;

    fgets(entrada, 50, stdin);

    if(sscanf(entrada, "%d %c", numero, &sobrante) != 1) {

        return 0;   //Entrada no permitida, entonces devuelve 0 para el filtro

    }

    return 1;       //Entrada permitida, entonces devuelve 1 para el filtro
}

int mostrarMenu(int *opcion) {

    printf("               |================BlackJack================|\n");      
    printf(" \n");       
    printf("                   |========Jugar(Presione 1)========|\n");   
    printf("                  |========Ranking(Presione 2)========|\n");      
    printf("                 |========Como jugar(Presione 3)========|\n");            
    printf("                   |========Salir(Presione 4)========|\n");  
    printf("                              Su opcion:");  



    if(verificarEntrada(opcion) == 0) {

            
        limpiarPantalla();    //system clear
            
        printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");
            
        *opcion = 0;
            
        return 0;     //si retorna 0 entonces hay un continue que vuelve a mostrar el menu
            
    }
    else if(*opcion < 1 || *opcion > 4) {

        limpiarPantalla();
        
        printf("Opcion no valida. elija una que este permitida\n\n");
        
        *opcion = 0;
        
        return 0;     //si retorna 0 entonces hay un continue que vuelve a mostrar el menu

    }
    else {

        limpiarPantalla();

        return 1;

    }

}


void comoJugar() {

    int salir;

    printf("\n========== COMO SE JUEGA ==========\n");

    printf("\n1. OBJETIVO DEL JUEGO\n");
    printf("El objetivo del Blackjack es conseguir una puntuacion lo mas cercana posible a 21, sin superarla.\n");
    printf("Deberas competir contra el crupier, intentando obtener una puntuacion superior a la suya.\n");
    printf("Si superas los 21 puntos, perdes automaticamente.\n");


    printf("\n2. VALOR DE LAS CARTAS\n");
    printf("- Las cartas del 2 al 10 valen su valor numerico.\n");
    printf("- Las cartas J, Q y K valen 10 puntos.\n");
    printf("- El As (A) puede valer 1 u 11 puntos, dependiendo de cual sea mas conveniente.\n");

    printf("\n3. PREPARACION DE LA PARTIDA\n");
    printf("Antes de comenzar, el jugador debe elegir la cantidad de mazos que se utilizaran.\n");
    printf("Se puede seleccionar entre 3 y 6 mazos, cada uno compuesto por 52 cartas sin comodines.\n");
    printf("Una vez elegida la cantidad, se mezclan las cartas para comenzar a jugar.\n");


    printf("\n4. DESARROLLO DE UNA RONDA\n");
    printf("1) Realizar una apuesta: el jugador selecciona cuanto dinero desea apostar.\n");
    printf("2) Reparto inicial: el jugador recibe dos cartas y el crupier otras dos, dejando una boca abajo.\n");
    printf("3) Turno del jugador: puede pedir cartas, plantarse o doblar su apuesta.\n");
    printf("4) Turno del crupier: revela su carta oculta y juega siguiendo las reglas establecidas.\n");
    printf("5) Resolucion: se comparan las puntuaciones y se determina el resultado de la ronda.\n");

    printf("\n5. DIFERENTES TIPOS DE APUESTAS\n");

    printf("\n- APUESTA BLACKJACK:\n");
    printf("  Es la apuesta principal del juego. Consiste en apostar a que el jugador le gane al crupier.\n");
    printf("  Si el jugador gana, recibe el doble de lo apostado (su apuesta original mas la ganancia).\n");
    printf("  Si empata, recupera el dinero apostado. Si pierde, pierde la apuesta.\n");

    printf("\n- APUESTA PARES PERFECTOS:\n");
    printf("  Consiste en apostar a que las dos primeras cartas del jugador formen una pares.\n");
    printf("  Existen tres tipos de pares:\n");
    printf("  * Par mixto: dos cartas del mismo valor, pero de distinto color y palo. Paga 6:1.\n");
    printf("  * Par de color: dos cartas del mismo valor y color, pero de distinto palo. Paga 12:1.\n");
    printf("  * Par perfecto: dos cartas del mismo valor y del mismo palo. Paga 25:1.\n");

    printf("\n- APUESTA 21 + 3:\n");
    printf("  Consiste en apostar a que las dos primeras cartas del jugador y la primera carta visible del crupier formen una combinacion ganadora.\n");
    printf("  Las combinaciones y sus pagos son:\n");
    printf("  * Escalera de color: tres cartas consecutivas del mismo palo. Paga 40:1.\n");
    printf("  * Trio: tres cartas del mismo valor. Paga 30:1.\n");
    printf("  * Escalera: tres cartas consecutivas de distinto o cualquier palo. Paga 10:1.\n");
    printf("  * Color: tres cartas del mismo palo. Paga 5:1.\n");
    printf("  * Par: dos cartas del mismo valor. Paga 1:1.\n");
    printf("  Si no se obtiene ninguna de estas combinaciones, se pierde la apuesta.\n");


    printf("\n6. ACCIONES DISPONIBLES\n");
    printf("- PEDIR CARTA: recibir una carta adicional para intentar acercarse a 21 puntos.\n");
    printf("- PLANTARSE: finalizar el turno sin recibir mas cartas.\n");
    printf("- DOBLAR APUESTA: duplicar la apuesta inicial y recibir una unica carta adicional. Luego, el turno termina automaticamente.\n");


    printf("\n7. REGLAS DEL CRUPIER\n");
    printf("- Con 16 puntos o menos, esta obligado a pedir otra carta.\n");
    printf("- Con 17 puntos o mas, debe plantarse.\n");
    printf("- Si supera los 21 puntos, pierde automaticamente.\n");


    printf("\n8. COMO SE DETERMINA EL GANADOR\n");
    printf("- VICTORIA: el jugador obtiene una puntuacion superior a la del crupier, sin superar los 21 puntos.\n");
    printf("- DERROTA: el jugador supera los 21 puntos o el crupier obtiene una puntuacion superior.\n");
    printf("- EMPATE: ambos terminan con la misma puntuacion. Se devuelve la apuesta al jugador.\n");
    printf("- BLACKJACK NATURAL: se obtiene al conseguir 21 puntos con las dos primeras cartas: un As y una carta que valga 10 puntos.\n");
    printf("- Si ambos obtienen Blackjack natural, el resultado es un empate.\n");


    printf("\n9. TABLA DE PAGOS\n");
    printf("- Victoria normal: paga 1:1 (se recibe el doble de la apuesta).\n");
    printf("- Blackjack natural: paga 3:2 (se recibe la apuesta mas una ganancia del 150%%).\n");
    printf("- Empate: se devuelve la apuesta original.\n");
    printf("- Derrota: se pierde la apuesta realizada.\n");

    printf("\nEjemplo con una apuesta de $1000:\n");
    printf("- Victoria normal: se reciben $2000 en total.\n");
    printf("- Blackjack natural: se reciben $2500 en total.\n");
    printf("- Empate: se recuperan los $1000 apostados.\n");
    printf("- Derrota: no se recibe dinero.\n");


    printf("\n===================================\n");
    printf("             BUENA SUERTE\n");
    printf("===================================\n");

    
    while(1) {
        
        printf("Presione 0 para volver al Menu:");

        if(scanf("%d", &salir) != 1) {

            printf("Entrada invalida, ingrese 0\n\n");

            int caracter;
    
            while((caracter = getchar()) != '\n' && caracter != EOF) {}

            continue;
        }

        if(salir != 0) {

            printf("No es el numero pedido\n\n");

            continue;
        }
        else {

            break;

        }
    }
}


//-----------------------CODIGO PARA REALIZAR APUESTA---------------------//

void MostrarFichas(int saldo, int apuestaGeneral, int apuestasAcumuladas) {                      //La apuestaGeneral representa a las 3 apuestas en una, su identidad la determina la apuesta actual en donde se este eligiendo
    
    printf ("Saldo Total: %d\n", saldo);
    printf("Saldo disponible: %d\n", saldo - apuestasAcumuladas - apuestaGeneral);
    printf ("Apuesta actual: %d\n", apuestaGeneral);


    printf("\n               Seleccione una ficha:\n");
    printf("               Presione 1: +10$\n");
    printf("               Presione 2: +50$\n");
    printf("               Presione 3: +100$\n");
    printf("               Presione 4: +500$\n");
    printf("               Presione 5: +1000$\n");
    printf("               Presione 6: Seguir\n\n");
    printf("Su respuesta:");
    
}

int RealizarApuestaBlackjack (int *saldo, int *apuesta, int *apuesta2, int *apuesta3){       //recibe un puntero para poder modificar saldo del main, sin tener q retornarlo 
    
    struct Fichas fichas = {.f10 = 10, .f50 = 50, .f100 = 100, .f500 = 500, .f1000 = 1000};        //declaro los valores de las fichas
    *apuesta = 0;                    //empezas con 0 de apuesta 

    int apuestasAcumuladas = *apuesta2 + *apuesta3;

    if(*saldo - apuestasAcumuladas < 10) {

        limpiarPantalla();

        printf("||=====No tiene saldo suficiente para realizar esta apuesta=====||\n");
        printf("                   ...Se reinicia la ronda...\n\n");
        return 0;

    }

    while (1) {
        
        int opcion = 0;                 //la ficha q va a apostar
        
        printf("||===Se encuentra en la Apuesta normal(Blackjack)===||\n");
        MostrarFichas(*saldo, *apuesta, apuestasAcumuladas);   

        if(verificarEntrada(&opcion) == 0) {

            limpiarPantalla();

            printf("Entrada invalida, ingrese un numero\n\n");
            
            continue;           //No termina el while y lo vuelve a repetir
        
        }
        else if(opcion < 1 || opcion > 6) {

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

            continue;           //No termina el while y lo vuelve a repetir

        }

        if (opcion == 6) {                  //Si quiere empezar la partida

            if (*apuesta == 0) {             //Si no eligio una ficha para apostar

                limpiarPantalla();

                printf ("!!!Tiene que elegir como minimo una ficha para apostar y comenzar la partida!!!\n\n");

            }   
            else {                      //Si quiere empezar la partida y esta todo correcto sale del while con la apuesta guardada

                limpiarPantalla();

                printf ("||=============Apuesta realizada: %d=============||\n", *apuesta);
                printf ("||=============Saldo restante: %d=============||\n\n", *saldo - apuestasAcumuladas - *apuesta);

                return 1;
            
            }
        }
        else {                       //si quiere salir esta el if de arriba
            
            switch (opcion) {                   //guardo en apuesta la suma de la ficha q quiere apostar el usuario


                case 1:
                if (*saldo - apuestasAcumuladas - *apuesta >= 10) {         //si la apuesta q quiere es valida
                       
                    limpiarPantalla();

                    *apuesta += fichas.f10;
                    break;

                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();
                
                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;
                    
                }


                case 2:
                if (*saldo - apuestasAcumuladas - *apuesta >= 50){         //si la apuesta q quiere es valida
                    
                    limpiarPantalla();

                    *apuesta += fichas.f50;
                    break;
        
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }


                case 3: 
                if (*saldo - apuestasAcumuladas - *apuesta >= 100){         //si la apuesta q quiere es valida

                    limpiarPantalla();

                    *apuesta += fichas.f100;
                    
                    break;
        
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();
                    
                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }

   
                case 4:
                    
                if (*saldo - apuestasAcumuladas - *apuesta >= 500) {         //si la apuesta q quiere es valida

                    limpiarPantalla();

                    *apuesta += fichas.f500;
                    break;
            
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }


                case 5:
                if (*saldo - apuestasAcumuladas - *apuesta >= 1000) {         //si la apuesta q quiere es valida

                    limpiarPantalla();

                    *apuesta += fichas.f1000;
                    break;
         
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }

        
                default:                                        //si la opcion que eligio no es valida

                limpiarPantalla();

                printf ("\nOpcion invalida, elige un numero de los anteriormente nombrados\n\n");
                break;  

            }
        }
    }
}



int RealizarApuestaPares(int *saldo, int *apuesta, int *apuesta2, int *apuesta3){       //recibe un puntero para poder modificar saldo del main, sin tener q retornarlo 
    
    struct Fichas fichas = {.f10 = 10, .f50 = 50, .f100 = 100, .f500 = 500, .f1000 = 1000};        //declaro los valores de las fichas
    *apuesta2 = 0;                    //empezas con 0 de apuesta 
    
    int apuestasAcumuladas = *apuesta + *apuesta3;

    if(*saldo - apuestasAcumuladas < 10) {

        limpiarPantalla();

        printf("||=====No tiene saldo suficiente para realizar esta apuesta=====||\n");
        printf("                    ...Se reinicia la ronda...\n\n");
        return 0;

    }

    while (1) {
        
        int opcion = 0;                 //la ficha q va a apostar


        printf("||===Se encuentra en la Apuesta Pares Perfectos===||\n");
        MostrarFichas(*saldo, *apuesta2, apuestasAcumuladas);
        
        if(verificarEntrada(&opcion) == 0) {

            limpiarPantalla();

            printf ("Entrada invalida, ingrese un numero\n\n");
            
            continue;           //No termina el while y lo vuelve a repetir

        }
        else if(opcion < 1 || opcion > 6) {

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

            continue;           //No termina el while y lo vuelve a repetir

        }
        
        if(opcion == 6) {                  //Si quiere empezar la partida

            if (*apuesta2 == 0) {             //Si no eligio una ficha para apostar

                limpiarPantalla();

                printf ("!!!Tiene que elegir como minimo una ficha para apostar y comenzar la partida!!!\n\n");

            }   
            else {                      //Si quiere empezar la partida y esta todo correcto sale del while con la apuesta guardada

                limpiarPantalla();

                printf ("||=============Apuesta realizada: %d=============||\n", *apuesta2);
                printf ("||=============Saldo restante: %d=============||\n\n", *saldo - apuestasAcumuladas - *apuesta2);

                return 1;
            
            }
        }
        else {                       //si quiere salir esta el if de arriba
            
            switch (opcion) {                   //guardo en apuesta la suma de la ficha q quiere apostar el usuario


                case 1:
                if (*saldo - apuestasAcumuladas - *apuesta2 >= 10) {         //si la apuesta q quiere es valida
                     
                    if(*apuesta2 + fichas.f10 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta2 += fichas.f10;
                        break;

                    }

                }
                else {                                  //si la apuesta excede el saldo
                
                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;
                    
                }


                case 2:
                if (*saldo - apuestasAcumuladas - *apuesta2 >= 50){         //si la apuesta q quiere es valida
                     
                    if(*apuesta2 + fichas.f50 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta2 += fichas.f50;
                        break;

                    }
        
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }


                case 3: 
                if (*saldo - apuestasAcumuladas - *apuesta2 >= 100){         //si la apuesta q quiere es valida

                    if(*apuesta2 + fichas.f100 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta2 += fichas.f100;
                        break;

                    }
        
                }
                else {                                  //si la apuesta excede el saldo
                    
                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }

   
                case 4:
                    
                if (*saldo - apuestasAcumuladas - *apuesta2 >= 500) {         //si la apuesta q quiere es valida

                    if(*apuesta2 + fichas.f500 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta2 += fichas.f500;
                        break;

                    }
            
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }


                case 5:
                if (*saldo - apuestasAcumuladas - *apuesta2 >= 1000) {         //si la apuesta q quiere es valida

                    if(*apuesta2 + fichas.f1000 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {
                    
                        limpiarPantalla();

                        *apuesta2 += fichas.f1000;
                        break;

                    }
         
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }

        
                default:                                        //si la opcion que eligio no es valida

                limpiarPantalla();
                printf ("\nOpcion invalida, elige un numero de los anteriormente nombrados\n\n");
                break;  

            }
        }
    }
}

int RealizarApuesta21(int *saldo, int *apuesta, int *apuesta2, int *apuesta3){       //recibe un puntero para poder modificar saldo del main, sin tener q retornarlo 
    
    struct Fichas fichas = {.f10 = 10, .f50 = 50, .f100 = 100, .f500 = 500, .f1000 = 1000};        //declaro los valores de las fichas

    *apuesta3 = 0;                    //empezas con 0 de apuesta 

    int apuestasAcumuladas = *apuesta + *apuesta2;

    if(*saldo - apuestasAcumuladas < 10) {              //Comprueba el saldo para poder reiniciar la ronda sin perder la partida

        limpiarPantalla();

        printf("||=====No tiene saldo suficiente para realizar esta apuesta=====||\n");
        printf("                    ...Se reinicia la ronda...\n\n");
        return 0;

    }
    
    while (1) {
        
        int opcion = 0;                 //la ficha q va a apostar

        printf("||===Se encuentra en la Apuesta 21+3===||\n");
        MostrarFichas(*saldo, *apuesta3, apuestasAcumuladas);     

        if(verificarEntrada(&opcion) == 0) {

            limpiarPantalla();

            printf ("Entrada invalida, ingrese un numero\n\n");
            
            continue;           //No termina el while y lo vuelve a repetir

        }
        else if(opcion < 1 || opcion > 6) {

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

            continue;           //No termina el while y lo vuelve a repetir

        }

        if (opcion == 6) {                  //Si quiere empezar la partida

            if (*apuesta3 == 0) {             //Si no eligio una ficha para apostar

                limpiarPantalla();

                printf ("!!!Tiene que elegir como minimo una ficha para apostar y comenzar la partida!!!\n\n");

            }   
            else {                      //Si quiere empezar la partida y esta todo correcto sale del while con la apuesta guardada

                limpiarPantalla();

                printf ("||=============Apuesta realizada: %d=============||\n", *apuesta3);
                printf ("||=============Saldo restante: %d=============||\n\n", *saldo - apuestasAcumuladas - *apuesta3);

                return 1;
            
            }
        }
        else {                       //si quiere salir esta el if de arriba
            
            switch (opcion) {                   //guardo en apuesta la suma de la ficha q quiere apostar el usuario

                case 1:
                if (*saldo - apuestasAcumuladas - *apuesta3 >= 10) {         //si la apuesta q quiere es valida
                       
                    if(*apuesta3 + fichas.f10 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta3 += fichas.f10;
                        break;

                    }

                }
                else {                                  //si la apuesta excede el saldo
                
                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;
                    
                }


                case 2:
                if (*saldo - apuestasAcumuladas - *apuesta3 >= 50){         //si la apuesta q quiere es valida
                     
                    if(*apuesta3 + fichas.f50 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta3 += fichas.f50;
                        break;

                    }
        
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }


                case 3: 
                if (*saldo - apuestasAcumuladas - *apuesta3 >= 100){         //si la apuesta q quiere es valida

                    if(*apuesta3 + fichas.f100 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta3 += fichas.f100;
                        break;

                    }
        
                }
                else {                                  //si la apuesta excede el saldo
                    
                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }

   
                case 4:
                    
                if (*saldo - apuestasAcumuladas - *apuesta3 >= 500) {         //si la apuesta q quiere es valida

                    if(*apuesta3 + fichas.f500 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta3 += fichas.f500;
                        break;

                    }
            
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;    
                        
                }


                case 5:
                if (*saldo - apuestasAcumuladas - *apuesta3 >= 1000) {         //si la apuesta q quiere es valida

                    if(*apuesta3 + fichas.f1000 > 1000) {

                        limpiarPantalla();

                        printf("La ficha excede el limite permitido(1000)\n\n");
                        break;

                    }
                    else {

                        limpiarPantalla();

                        *apuesta3 += fichas.f1000;
                        break;

                    }
         
                }
                else {                                  //si la apuesta excede el saldo

                    limpiarPantalla();

                    printf ("\n\nLa ficha que quiere apostar excede el saldo disponible\n\n");
                    break;

                }

        
                default:                                        //si la opcion que eligio no es valida

                limpiarPantalla();

                printf ("\nOpcion invalida, elige un numero de los anteriormente nombrados\n\n");
                break;  

            }
        }
    }
}


void reiniciarApuestas(int *apuesta, int *apuesta2, int *apuesta3, int *aux1, int *aux2, int *aux3) {

    *apuesta = 0;
    *apuesta2 = 0;
    *apuesta3 = 0;

    *aux1 = 0;
    *aux2 = 0;
    *aux3 = 0;

}


// DEFINIR LAS CARTAS,LOS VALORES, Y EL MAZO
char *nombrePalos[] = {        //Se usa para mostrar el palo de la carta
    
    "Corazones",  //0
    "Picas    ",  //1
    "Trebol   ",  //2
    "Diamantes"   //3
    
};

char *nombreCartas[] = {
//Desde el 0 al 10 no importa, son relleno XD
    " 0",
    " 1",
    " 2",
    " 3",
    " 4",
    " 5",
    " 6",
    " 7",
    " 8",
    " 9",
    "10",
    " J",
    " Q",
    " K",
    " A"

};
void mezclarMazo(struct cartas mazo[], int totalCartas) {

    srand(time(NULL));
    
    struct cartas auxiliar;
    int posicion;
    
    for(int rango = (totalCartas - 1); rango > 0; rango--) {
        
        posicion = rand() % (rango + 1);

        auxiliar = mazo[rango];
        mazo[rango] = mazo[posicion];
        mazo[posicion] = auxiliar;

    }
}

void repartirCartasInicio(
    //-----------------------Structs para agregar cartas a cada mano---------------------//
    struct cartas manoJugador[],
    struct cartas manoCrupier[],
    struct cartas mazo[],
    //-----------------------Punteros para mantener anotados los datos de las manos---------------------//
    int *puntosJugador,
    int *puntosCrupier,
    int *contJugador,
    int *contCrupier,
    int *indiceMazo
    ) {

    printf("          ||================COMIENZO DE RONDA================||\n\n");

    //--------Recien aca empieza lo que hace la funcion--------//

    //-----------------------Separacion para que se entienda mejor el codigo---------------------//

    //Primera carta para el jugador//
    manoJugador[*contJugador] = mazo[*indiceMazo];

    *puntosJugador += mazo[*indiceMazo].puntos;
    (*contJugador)++;
    (*indiceMazo)++;

    //-----------------------Separacion para que se entienda mejor el codigo---------------------//

    //Primera carta para el crupier//
    manoCrupier[*contCrupier] = mazo[*indiceMazo];

    *puntosCrupier += mazo[*indiceMazo].puntos;
    (*contCrupier)++;
    (*indiceMazo)++;

    //-----------------------Separacion para que se entienda mejor el codigo---------------------//

    //Segunda carta para el jugador//
    manoJugador[*contJugador] = mazo[*indiceMazo];

    *puntosJugador += mazo[*indiceMazo].puntos;

    if (*puntosJugador > 21 ) {                  //unico caso si salen dos A en las primeras dos cartas
        
        manoJugador[*contJugador].puntos = 1;
        *puntosJugador -= 10;

    }

    (*contJugador)++;
    (*indiceMazo)++;

    //-----------------------Separacion para que se entienda mejor el codigo---------------------//

    //Segunda carta para el crupier//

    manoCrupier[*contCrupier] = mazo[*indiceMazo];
    *puntosCrupier += mazo[*indiceMazo].puntos;

    //Unico caso si salen dos A en las primeras dos cartas
    if (*puntosCrupier > 21 ) {
        
        manoCrupier[*contCrupier].puntos = 1;
        *puntosCrupier -= 10;

    }

    (*contCrupier)++;
    (*indiceMazo)++;

    //CODIGO PARA VERIFICAR LAS PRIMERAS 2 CARTAS DE CADA MANO:
    
    //-----------------------Muestra la mano del Jugador---------------------//
    printf("               |JUGADOR|:\n");
    for(int i = 0, carta = 1; i < *contJugador; i++) {
        
        printf("                 -Carta %d: %s de %s  --- puntos:%d\n", //aqui estan las variables a las que llamo para cada dato que quiero saber
        carta++,
        nombreCartas[manoJugador[i].posCarta],
        nombrePalos[manoJugador[i].palo],
        manoJugador[i].puntos);
    }
    printf("               Total de mano del jugador:%d\n", *puntosJugador);

    printf(" \n");

    printf("               |CRUPIER|:\n");
    //-----------------------Muestra la primera carta de la mano del Crupier---------------------//
    for(int i = 0, carta = 1; i < *contCrupier; i++) {

        if(i == 1) {

            printf("                 -Carta 2:  Boca abajo      --- puntos:?\n");
            break;

        }
            
        printf("                 -Carta %d: %s de %s  --- puntos:%d\n", //aqui estan las variables a las que llamo para cada dato que quiero saber
        carta++,
        nombreCartas[manoCrupier[i].posCarta],
        nombrePalos[manoCrupier[i].palo],
        manoCrupier[i].puntos);

    }
    printf("               Total de mano del crupier:%d\n", manoCrupier[0].puntos);
    
    printf(" \n");
}

void MostrarTotalGanancia(int *gananciasTotales, int *saldo) {

    
    if(*gananciasTotales >= 0) {
        
        printf("Ganancia totales:%d\n", *gananciasTotales);
        printf("Volviendo al Menu...\n");
        printf(" \n");
        
    }
    else {
        
        if(*saldo == 0) {
            
            printf("No tiene un monto minimo requerido para apostar\n");

        }

        printf("Perdidas totales:%d\n", *gananciasTotales);
        printf("Volviendo al Menu...\n");
        printf(" \n");

    }

}

void resolverParesPerfectos(struct cartas manoJugador[], int *apuesta2, int *saldo, int *gananciasTotales) {

    if(*apuesta2 > 0) {
        
        printf("\n             ========== APUESTA PARES PERFECTOS ==========\n\n");

        //Filtro para saber si tienen el mismo valor, si es que lo tiene se evalua en base a las demas caracteristicas del par
        if(manoJugador[0].posCarta == manoJugador[1].posCarta) {

            int recompensa;
            /*PAGOS:
                -(25:1) Par Perfecto
                -(12:1) Par de color
                -(6:1)  Par Mixto
            */
            //Caso del par perfecto:
            if (manoJugador[0].palo == manoJugador[1].palo) {
            
                recompensa = *apuesta2 * 25;

                printf("               ||===Felicidades===||\n");
                printf("               Tiene un Par Perfecto!!!    RECOMPENSA DE LA APUESTA: %d\n", recompensa);
                printf("               La ronda de Pares Perfectos ha terminado\n\n");

                //A la recompensa le agrego la apuesta inicial(La devolucion)
                recompensa += *apuesta2;
                *saldo += recompensa;
                *gananciasTotales += (recompensa - *apuesta2);

            }

            //Caso del par mismo valor, mismo color pero diferente palo:
            else if((manoJugador[0].palo == CORAZONES && manoJugador[1].palo == DIAMANTES) ||
                (manoJugador[0].palo == DIAMANTES && manoJugador[1].palo == CORAZONES) ||
                (manoJugador[0].palo == PICAS && manoJugador[1].palo == TREBOL) ||
                (manoJugador[0].palo == TREBOL && manoJugador[1].palo == PICAS)) {

                //A la recompensa le agrego la apuesta inicial(La devolucion)
                recompensa = *apuesta2 * 12;

                printf("               ||===Felicidades===||\n");
                printf("               Tiene un Par de color!!!    RECOMPENSA DE LA APUESTA: %d\n", recompensa);
                printf("               La ronda de Pares Perfectos ha terminado\n\n");

                recompensa += *apuesta2;
                *saldo += recompensa;
                *gananciasTotales += (recompensa - *apuesta2);

            }

            //Caso del mismo valor pero diferente palo y color:
            else {

                //A la recompensa le agrego la apuesta inicial(La devolucion)
                recompensa = *apuesta2 * 6;

                printf("               ||===Felicidades===||\n");
                printf("               Tiene un Par Mixto!!!    RECOMPENSA DE LA APUESTA: %d\n", recompensa);
                printf("               La ronda de Pares Perfectos ha terminado\n\n");

                recompensa += *apuesta2;
                *saldo += recompensa;
                *gananciasTotales += (recompensa - *apuesta2);

            }
        }

        else {

            printf("               ||===No se consiguio un Par===||\n");
            printf("               Pierde la Apuesta de Pared Perfectos: %d\n", *apuesta2);
            printf("               La ronda de Pares Perfectos ha terminado\n\n");


            *gananciasTotales -= *apuesta2;

        }

        printf("             =============================================\n\n");
    }
}



void pedirCarta(

    struct cartas manoJugador[],
    struct cartas mazo[],

    int *puntosJugador,
    int *contJugador,
    int *indiceMazo,
    int *numCartaJugador
    ) {

    manoJugador[*contJugador] = mazo[*indiceMazo];
    *puntosJugador += mazo[*indiceMazo].puntos;

    //------------Filtro para cambiar el valor del A dependiendo de los puntos del Jugador------------//
    if (manoJugador[*contJugador].puntos == 11 && *puntosJugador > 21) {            //si el jugador se pasa con un A
        
        manoJugador[*contJugador].puntos = 1;
        *puntosJugador -= 10;
        
    }
    else if(*puntosJugador > 21) {
        
        for(int i = 0; i < *contJugador; i++) {
            
            if(manoJugador[i].puntos == 11) {
                
                manoJugador[i].puntos = 1;
                *puntosJugador -= 10;
                
            }
        }
    }
    
    printf("               |JUGADOR RECIBE CARTA|:\n");
    printf("                 -Carta %d: %s de %s  --- puntos:%d\n",
    *numCartaJugador,
    nombreCartas[manoJugador[*contJugador].posCarta],
    nombrePalos[manoJugador[*contJugador].palo],
    manoJugador[*contJugador].puntos);


    (*contJugador)++;
    (*indiceMazo)++;

    printf("               Total de mano del jugador:%d\n", *puntosJugador);
    printf(" \n");

    (*numCartaJugador)++;

}

void preguntarCarta(
    struct cartas manoJugador[],
    struct cartas mazo[],

    int *puntosJugador,
    int *contJugador,
    int *indiceMazo,
    int *numCartaJugador,
    int *apuesta,
    int *saldo) {

    while(*puntosJugador < 21) {

        int pedir = 0;

        if(*contJugador == 2 && *saldo >= *apuesta) {

            printf("           ||===Desea pedir carta?===||       ||===Desea Doblar?===||\n");
            printf("           -Si(Presionar 1)                   -Si(Presionar 2)\n");
            printf("           -No(Presionar 0)\n\n");
            printf("-Su respuesta:");

            if(verificarEntrada(&pedir) == 0) {

                printf ("Entrada invalida, ingrese un numero\n\n");
            
                continue;           //No termina el while y lo vuelve a repetir

            }
            else if(pedir < 0 || pedir > 2) {

                printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

                continue;           //No termina el while y lo vuelve a repetir

            }

            printf(" \n");
        
            if(pedir == 1) {

                pedirCarta(
                manoJugador,
                mazo,
                puntosJugador,
                contJugador,
                indiceMazo,
                numCartaJugador);
    
            }  
            else if(pedir == 2) {

                //Doblar
                pedirCarta(
                manoJugador,
                mazo,
                puntosJugador,
                contJugador,
                indiceMazo,
                numCartaJugador);

                *saldo = *saldo - *apuesta;
                *apuesta = *apuesta * 2;

                break;

            }
            else {

                break;

            }
        }
        else {

            printf("                            ||---Desea pedir carta?---||\n");
            printf("                              -Si(Presionar 1)\n");
            printf("                              -No(Presionar 0)\n");
            printf("                              -Su respuesta:");

            if(verificarEntrada(&pedir) == 0) {

                printf ("Entrada invalida, ingrese un numero\n\n");
            
                continue;           //No termina el while y lo vuelve a repetir

            }
            else if(pedir < 0 || pedir > 1) {

                printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

                continue;           //No termina el while y lo vuelve a repetir

            }

            printf(" \n");
        
            if(pedir == 1) {

                pedirCarta(
                manoJugador,
                mazo,
                puntosJugador,
                contJugador,
                indiceMazo,
                numCartaJugador);
    
            }     
            else {

                break;

            }
        }
    }
    printf(" \n");
}

void mostrarCartaCrupier(struct cartas manoCrupier[], int *puntosCrupier) {

    printf("               |CRUPIER MUESTRA CARTA|:\n");
    printf("                 -Carta 2: %s de %s  --- puntos:%d\n",
    nombreCartas[manoCrupier[1].posCarta],
    nombrePalos[manoCrupier[1].palo],
    manoCrupier[1].puntos);
    printf("               Total de mano del crupier:%d\n", *puntosCrupier);

}

void pedirCartaCrupier(
    struct cartas manoCrupier[],
    struct cartas mazo[], 
    int *puntosCrupier, 
    int *contCrupier,
    int *indiceMazo,
    int *puntosJugador,
    int *numCartaCrupier
) {

    if(*puntosJugador <= 21) {

        int recibioCarta = 0;
        
        while(*puntosCrupier < 17) {

            manoCrupier[*contCrupier] = mazo[*indiceMazo];
            *puntosCrupier += mazo[*indiceMazo].puntos;

            //------------Filtro para cambiar el valor del A dependiendo de los puntos del Crupier------------//
            if (manoCrupier[*contCrupier].puntos == 11 && *puntosCrupier > 21) {            //si el crupier se pasa con un A

                manoCrupier[*contCrupier].puntos = 1;
                *puntosCrupier -= 10;
        
            }
            else if(*puntosCrupier > 21) {

                for(int i = 0; i < *contCrupier; i++) {

                    if(manoCrupier[i].puntos == 11) {
                
                        manoCrupier[i].puntos = 1;
                        *puntosCrupier -= 10;

                    }
                }
            }
            
            if(*numCartaCrupier == 3) {
        
                printf("               |CRUPIER RECIBE CARTA|:\n");

            }
    
            printf("                 -Carta %d: %s de %s  --- puntos:%d\n",
            *numCartaCrupier,
            nombreCartas[manoCrupier[*contCrupier].posCarta],
            nombrePalos[manoCrupier[*contCrupier].palo],
            manoCrupier[*contCrupier].puntos);

            recibioCarta = 1;
        
            (*contCrupier)++;
            (*indiceMazo)++;
            (*numCartaCrupier)++;
    
        }

        if(recibioCarta == 1) {

            printf("               Total de mano del crupier:%d\n\n", *puntosCrupier);

        }

    }

}

void preguntarCantMazos(int *cantidadMazos, int *totalCartas) {

    while(*cantidadMazos < 3 || *cantidadMazos > 6) {

        printf("||===Con cuantos mazos desea jugar?===||\n");
        printf("(Rango permitido entre 3 a 6):");

        if(verificarEntrada(cantidadMazos) == 0) {

            limpiarPantalla();

            printf("Entrada invalida, ingrese un numero\n\n");

            *cantidadMazos = 0;         //Limpia lo que hay en la variable

            continue;

        }
        else if(*cantidadMazos < 3 || *cantidadMazos > 6) {

            limpiarPantalla();

            printf("Cantidad de mazos invalida, elija dentro del rango aceptable\n\n");

            *cantidadMazos = 0;

            continue;

        }
        else {

            limpiarPantalla();

            printf("Cantidad de mazos valida...\n\n\n");

            *totalCartas = *cantidadMazos * 52;

        }
    }
}

void inicializarMazo(struct cartas mazo[], int cantidadMazos) {     //Ahora la funcion tambien tiene en cuenta la cantidad de mazos y los crea en base a esa cantidad

    int posicion = 0; // en que lugar del arreglo vamos a guardar la proxima carta

    for(int numMazo = 0; numMazo < cantidadMazos; numMazo++) { //por iteracion crea un mazo de 52 cartas, cuando aumenta pasa a crear el siguiente mazo

        for (int contPalo = 0; contPalo < 4; contPalo++) { // recorre los palos / CORAZON,PICAS,TREBOL,DIAMANTES

            for (int contCarta = 0; contCarta < 13; contCarta++) {    // recorre los 13 posiciones de las cartas de cada palo / 2 A K y AS(A)

                mazo[posicion].palo = contPalo;             // le da la posicion del palo en el que esta contPalo
                mazo[posicion].posCarta = contCarta + 2;      // le da el valor de la carta en el que esta contCarta
       
                if (mazo[posicion].posCarta == J || mazo[posicion].posCarta == Q || mazo[posicion].posCarta == K) {

                    mazo[posicion].puntos = 10;

                }

                else if (mazo[posicion].posCarta == A) {
            
                    mazo[posicion].puntos = 11;
            
                }

                else {

                    mazo[posicion].puntos = mazo[posicion].posCarta;

                }

                posicion++;  //Pasa a la siguinte carta
            }
        }
    }

}

void comprobarCantCartas(struct cartas mazo[], int *cantidadMazos, int *totalCartas, int *indiceMazo) {
       
    int cartasRestantes = *totalCartas - *indiceMazo;     //Mantiene un indice de las cartas que aun estan en el mazo
                
    //printf("\nCartas restantes en el mazo:%d\n", cartasRestantes);            Si se desea saber las cartas se saca los "//"
                
    //Filtro para saber si el mazo debe volver a mezclarse para poder seguir jugando
    if(cartasRestantes < 20) {

        limpiarPantalla();

        printf("No hay suficientes cartas para comenzar otra ronda\n");
        printf("Mezclando nuevamente los mazos...\n");
                    
        inicializarMazo(mazo, *cantidadMazos);
        mezclarMazo(mazo, *totalCartas);

        *indiceMazo = 0;

        printf("Mazo mezclado. Cartas disponibles:%d\n\n", *totalCartas);

    }

}

void resolucionRonda(int *puntosJugador, int *puntosCrupier, int *saldo, int *apuesta, int *apuesta2, int *apuesta3, int *opcion, int *gananciasTotales) {

    printf(" \n");
    printf("          ||----------------RESOLUCION DE RONDA----------------||\n");
    printf(" \n");
    printf("               Total de puntos de el Jugador: %d\n", *puntosJugador);
    printf("               Total de puntos de el Crupier: %d\n", *puntosCrupier);
    printf(" \n");

    int opcionSeguir;

    if(*puntosJugador > *puntosCrupier && *puntosJugador <= 21 || *puntosCrupier > 21 && *puntosJugador <= 21) {

        printf("                            ||---JUGADOR GANA---||\n");

        *gananciasTotales += *apuesta;
        *apuesta = *apuesta * 2;

        printf("               Felicidades gano su apuesta --- Valor: %d\n\n", *apuesta);

        *saldo = *saldo + *apuesta;
        printf("          ||================Saldo actual:%d================||\n\n\n", *saldo);

        while(1) {
            
            printf("Ingrese 1 para continuar:");

            if(verificarEntrada(&opcionSeguir) == 0) {

                limpiarPantalla();

                printf ("Entrada invalida, ingrese un numero\n\n");
            
                continue;           //No termina el while y lo vuelve a repetir

            }
            else if(opcionSeguir < 1 || opcionSeguir > 1) {

                limpiarPantalla();

                printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

                continue;           //No termina el while y lo vuelve a repetir

            }
            else {

                break;

            }
        }
        limpiarPantalla();
    }
    else if(*puntosJugador > 21 || *puntosCrupier > *puntosJugador) {
        
        *gananciasTotales -= *apuesta;

        printf("                            ||---CRUPIER GANA---||\n");
        printf("               Lastima, perdio la apuesta --- Valor: %d\n", *apuesta);
        printf("          ||================Saldo actual:%d================||\n\n\n", *saldo);
        
        while(1) {
            
            printf("Ingrese 1 para continuar:");

            if(verificarEntrada(&opcionSeguir) == 0) {

                limpiarPantalla();

                printf ("Entrada invalida, ingrese un numero\n\n");
            
                continue;           //No termina el while y lo vuelve a repetir

            }
            else if(opcionSeguir < 1 || opcionSeguir > 1) {

                limpiarPantalla();

                printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

                continue;           //No termina el while y lo vuelve a repetir

            }
            else {

                break;
                
            }
        }

        limpiarPantalla();

        if(*saldo == 0) {

            
            MostrarTotalGanancia(gananciasTotales, saldo);

        }

    }
    else {

        printf("                            ||---EMPATE ENTRE AMBAS MANOS---||\n");
        printf("               Se devuelven las apuestas hechas --- Valor: %d\n\n", *apuesta);
        *saldo = *saldo + *apuesta;
        printf("          ||================Saldo actual:%d================||\n\n\n", *saldo);

        while(1) {
            
            printf("Ingrese 1 para continuar.");

            if(verificarEntrada(&opcionSeguir) == 0) {

                limpiarPantalla();

                printf ("Entrada invalida, ingrese un numero\n\n");
            
                continue;           //No termina el while y lo vuelve a repetir

            }
            else if(opcionSeguir < 1 || opcionSeguir > 1) {

                limpiarPantalla();

                printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

                continue;           //No termina el while y lo vuelve a repetir

            }
            else {

                break;
                
            }
        }
        

        limpiarPantalla();
                
    }

    *opcion = 0;                        //Al final de codigo de juego se tiene que mantener la asignacion de la variable
    //Reseteo de apuestas
    *apuesta = 0;
    *apuesta2 = 0;
    *apuesta3 = 0;

    printf(" \n");
    
}

//----------------------- FUNCION PARA ACTUALIZAR EL RANKING ---------------------//

void actualizarRanking(char nombre[], int ganancia) {

    FILE *archivo = fopen("ranking.txt", "r");

    char nombreLeido[31];
    int gananciaLeida;

    char nombres[20][31];
    int ganancias[20];

    int cantidad = 0;
    int posicion = -1;

    int i;
    int j;

    int auxGanancia;
    char auxNombre[31];

    if (archivo == NULL) {

        archivo = fopen("ranking.txt", "w");

        if (archivo == NULL) {

            printf("Error al crear el archivo.\n");
            return;

        }

        fprintf(archivo, "%s %d\n", nombre, ganancia);

        fclose(archivo);
        return;
    }

    // LEEMOS LOS JUGADORES QUE YA EXISTEN

    while (fscanf(archivo, "%30s %d", nombreLeido, &gananciaLeida) == 2) {

        // Evita superar la capacidad de los arreglos
        if (cantidad >= 20) {

            break;

        }

        strcpy(nombres[cantidad], nombreLeido);
        ganancias[cantidad] = gananciaLeida;

        if (strcmp(nombre, nombreLeido) == 0) {

            posicion = cantidad;

        }

        cantidad++;
    }

    fclose(archivo);

    // SI EL JUGADOR YA EXISTE, COMPARO SUS GANANCIAS

    if (posicion != -1) {

        if (ganancia > ganancias[posicion]) {

            ganancias[posicion] = ganancia;

        }
    }

    else {
        // SI NO EXISTE, LO AGREGO

        if (cantidad < 20) {

            strcpy(nombres[cantidad], nombre);
            ganancias[cantidad] = ganancia;

            cantidad++;
        }

        else {

            printf("El ranking esta lleno.\n");
            return;

        }
    }

    //---------- BURBUJEO PARA ACTUALIZAR EL RANKING -----------------//

    for (i = 0; i < cantidad - 1; i++) {

        for (j = 0; j < cantidad - 1 - i; j++) {

            if (ganancias[j] < ganancias[j + 1]) {

                // Intercambio de ganancias

                auxGanancia = ganancias[j];
                ganancias[j] = ganancias[j + 1];
                ganancias[j + 1] = auxGanancia;

                // Intercambio de nombres

                strcpy(auxNombre, nombres[j]);
                strcpy(nombres[j], nombres[j + 1]);
                strcpy(nombres[j + 1], auxNombre);
            }
        }
    }

    //---------- GUARDAMOS EL RANKING ---------------//

    archivo = fopen("ranking.txt", "w");

    if (archivo == NULL) {

        printf("Error al abrir el archivo.\n");
        return;

    }

    for (i = 0; i < cantidad; i++) {

        fprintf(archivo, "%s %d\n", nombres[i], ganancias[i]);

    }

    fclose(archivo);
}

void preguntarApuesta(int *aux1, int *aux2, int *aux3, int *saldo, int *salir, int *opcionMenu, char nombre[], int *gananciasTotales) {

    *aux1 = 0;
    *aux2 = 0;
    *aux3 = 0;

    while(1) {

        int incluir = 0;

        //Los if desde la linea de codigo 1253 hasta la 1271 es simplemente para que cuando elija una apuesta ya no se muestre en la terminal
        printf("            ||===APUESTAS QUE DESEA INCLUIR===||\n\n");
        if(*aux1 == 0) {

            printf("            .Apuesta: BLACKJACK       (PRESIONAR 1)\n");

        }

        if(*aux2 == 0) {

            printf("            .Apuesta: PARES PERFECTOS (PRESIONAR 2)\n");

        }

        if(*aux3 == 0) {

            printf("            .Apuesta: 21+3            (PRESIONAR 3)\n");

        }
        printf(" \n");
        printf("-Comenzar a Apostar  (PRESIONAR 4)\n");
        printf("-Terminar la partida (PRESIONAR 5)\n");
        printf("Su respuesta:");

        if(verificarEntrada(&incluir) == 0) {           //Por si ingresa algo que no es valido

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero\n\n");
    
            incluir = 0;

            continue;           //No termina el while y lo vuelve a repetir

        }
        else if(incluir < 1 || incluir > 5) {

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");
    
            incluir = 0;

            continue;           //No termina el while y lo vuelve a repetir

        }

        printf(" \n");

        if(incluir == 5) {

            if(*gananciasTotales > 0) {

                actualizarRanking(nombre, *gananciasTotales);

            }

            *opcionMenu = 0;
            *salir = 1;
            break;

        }

        //filtro para saber si puede empezar la partida, si algun aux es diferente de 0 entonces es porque eligio alguna apuesta
        if(incluir == 4) {

            if(*aux1 == 0 && *aux2 == 0 && *aux3 == 0) {

                limpiarPantalla();

                printf("No se puede iniciar la partida sin elegir una apuesta\n\n");

            }
            else {

                limpiarPantalla();

                break;  //En caso de si haber elegido alguna apuesta entonces sale de la funcion

            }

        }

        //Elige apostar en el Blackjack
        if(incluir == 1) {

            if(*aux1 == 0) {

                limpiarPantalla();

                *aux1 = 1;

            }
            else {

                limpiarPantalla();
        
                printf("La apuesta ya esta registrada\n\n");
    
            }

        }

        //Elige apostar en Pares perfectos
        if(incluir == 2) {

            if(*aux2 == 0) {

                limpiarPantalla();

                *aux2 = 1;

            }
            else {
        
                limpiarPantalla();

                printf("La apuesta ya esta registrada\n\n");
    
            }

        }

        //Elige apostar en 21+3
        if(incluir == 3) {

            if(*aux3 == 0) {

                limpiarPantalla();

                *aux3 = 1;

            }
            else {
        
                limpiarPantalla();

                printf("La apuesta ya esta registrada\n\n");
    
            }
        }
    }
}

int comprobarApuestas(int *saldo, int *apuesta, int *apuesta2, int *apuesta3) {     //Si el valor total de las apuestas es menos o igual a el saldo, descuenta el saldo y pasa a jugar

    int totalApuestas = *apuesta + *apuesta2 + *apuesta3;

    if(totalApuestas > *saldo) {

        limpiarPantalla();

        printf("Saldo insuficiente para cubrir todas las apuestas\n");
        printf("Debe volver a seleccionar sus apuestas\n\n");
        return 0;

    }
    else {

        *saldo -= totalApuestas;
        return 1;

    }

}

void mostrarRanking() {

    char nombre[31];
    int ganancia;
    int hayJugadores = 0;
    int opcionRanking;

    FILE *archivo = fopen("ranking.txt", "r");

    printf("\n");
    while(1) {

        printf(" |================ RANKING ================|\n\n");

        if (archivo == NULL) {

            printf("Todavia no hay jugadores registrados en el ranking\n");

        }

        else {

            while (fscanf(archivo, "%30s %d", nombre, &ganancia) == 2) {

                printf("Jugador: %s | Ganancias: %d\n", nombre, ganancia);
                hayJugadores = 1;

            }


            if (hayJugadores == 0) {
        
                printf("Todavia no hay jugadores registrados en el ranking\n");

            }
        }

        printf("\n");

        // El usuario permanece en el ranking hasta que presione 0

        printf("Presione 0 para volver al menu principal: ");

        if(verificarEntrada(&opcionRanking) == 0) {

            limpiarPantalla();

            printf("Entrada invalida, ingrese 0 para volver al menu principal\n\n");

            rewind(archivo);
            
            continue;           //No termina el while y lo vuelve a repetir
        
        }
        else if(opcionRanking < 0 || opcionRanking > 0) {

            limpiarPantalla();

            printf("Entrada invalida. Ingrese un numero dentro de las opciones\n\n");

            rewind(archivo);

            continue;           //No termina el while y lo vuelve a repetir

        }
        else {

            if(archivo != NULL) {
        
                fclose(archivo);
    
            }

            limpiarPantalla();

            printf("Volviendo al menu principal...\n\n");

            break;

        }
    }
}

//funcion q resuelve todas las condiciones para q se desarrolle bien la apuesta 21 + 3
void DesarrolloApuesta21 (
    struct cartas manoJugador[], 
    struct cartas manoCrupier[],
    int *saldo, 
    int apuesta3, 
    int *gananciasTotales
    ) {

    if (apuesta3 > 0) {

        struct cartas carta1 = manoJugador[0];
        struct cartas carta2 = manoJugador[1];
        struct cartas carta3 = manoCrupier[0];

        int valor1 = carta1.posCarta;
        int valor2 = carta2.posCarta;
        int valor3 = carta3.posCarta;


        //ordeno los valores de menor a mayor
        int aux;

        if (valor1 > valor2) {

            aux = valor1;
            valor1 = valor2;
            valor2 = aux;

        }

        if (valor1 > valor3) {

            aux = valor1;
            valor1 = valor3;
            valor3 = aux;

        }

        if (valor2 > valor3) {

            aux = valor2;
            valor2 = valor3;
            valor3 = aux;

        }


        int multiplicador = 0;


        //COMPARACIONES DEL 21 + 3

        if ((carta1.palo == carta2.palo && carta2.palo == carta3.palo) && valor2 == valor1 + 1 && valor3 == valor2 + 1) {         //comparo si las tres son del mismo color y si hay escalera de valor
        
            //ESCALERA DE COLOR 40x

            multiplicador = 40;
        }
        else if (carta1.posCarta == carta2.posCarta && carta2.posCarta == carta3.posCarta) {      //comparo si las tres son del mismo valor
    
            //TRIO 30x
    
            multiplicador = 30;
        }
        else if (valor2 == valor1 + 1 && valor3 == valor2 + 1) {       //comparo si hay escalera de valor

            //ESCALERA 10x
        
            multiplicador = 10;
        }
        else if (carta1.palo == carta2.palo && carta2.palo == carta3.palo) {        //comparo si las tres son del mismo color

            //COLOR 5x
    
            multiplicador = 5;
        }
        else if (carta1.posCarta == carta2.posCarta || carta2.posCarta == carta3.posCarta || carta1.posCarta == carta3.posCarta) {      //comparo si algunas de las tres tienen el mismo valor

            //PAR 1x
        
            multiplicador = 1;
        }
    

        //RESUELVO MULTIPLICADORES 
    
        printf("             ============== APUESTA 21 + 3 ===============\n\n");
        printf("               Apuesta realizada: $%d\n", apuesta3);

        if (multiplicador > 0) {

            int ganancia = apuesta3 * multiplicador;

            *saldo += apuesta3 * (multiplicador + 1);
            *gananciasTotales += ganancia;

            printf("               Ganaste la apuesta 21 + 3!!!\n");
            printf("               Ganancia: $%d\n", ganancia);
            printf("               Dinero devuelto (apuesta + ganancia): $%d\n\n", apuesta3 + ganancia);
            printf("             =============================================\n\n");

        }
        else {

            *gananciasTotales -= apuesta3;

            printf("               No se obtuvo ninguna combinacion\n");
            printf("               Perdiste la apuesta de $%d\n\n", apuesta3);
            printf("             =============================================\n\n");
        }

    }

}

void pedirNombre(char nombre[]) {

    printf("Ingrese su nombre de usuario: ");
    
    fgets(nombre, 50, stdin);

    nombre[strcspn(nombre, "\n")] = '\0';

    limpiarPantalla();

    printf("\nBienvenido %s!\n\n", nombre);

}

