#include <stdio.h>
#include "funciones.h"

int main() {

    limpiarPantalla();

    int opcion = 0;
    // El nombre se solicita una sola vez al iniciar el programa
    char nombre[31];

    pedirNombre(nombre);

    while(opcion == 0) {

        //LLAMADO AL MENU
        if(mostrarMenu(&opcion) == 0) {     //Si el usuario escribe texto devuelve 0 y entra al if

            continue;   //Vuelve al comienzo del while, sin ejecutar el switch

        }


        switch(opcion) {

            case 1: {

            opcion = 0;

            //Estas declaraciones deben estar fuera del while(No deben reiniciarse)
            int saldo = 10000;
            
            int salir = 0;
            int gananciasTotales = 0;      //Esta variable deberia poder usarse para el ranking pero no se si se puede sacar del case 1
            int cantidadMazos = 0;
            int totalCartas = 0;
            int indiceMazo = 0;
            
            int apuesta = 0;
            int aux1 = 0;
            int apuesta2 = 0;
            int aux2 = 0;
            int apuesta3 = 0;
            int aux3 = 0;

            //Estos llamados de funciones deben estar fuera del while(No deben reiniciarse)
            preguntarCantMazos(&cantidadMazos, &totalCartas);   //Asignara la cantidad de mazos a utilizar en la partida y tambien calcula el total de cartas
            
            struct cartas mazo[totalCartas];         //Se debe mantener luego de la funcion PreguntarCantMazos ya que el mazo obtendra un tamanio igual al total de cartas
            
            inicializarMazo(mazo, cantidadMazos);    //Inicializa los mazos teniendo como referencia la cantidad de mazos
            mezclarMazo(mazo, totalCartas);          //mezcla el mazo teniendo como referencia el total de cartas

            int resultadoApuesta;

            while(salir == 0 && saldo > 0) {       //Ciclo que mantiene las rondas funcionando

                preguntarApuesta(&aux1, &aux2, &aux3, &saldo, &salir, &opcion, nombre, &gananciasTotales);

                //DESDE AQUI NECESITO SEGUIR VERIFICANDO ENTRADAS Y LIMPIANDO LA PANTALLA HIJOS DE PUTAAAAAAAAAAA
                
                if(salir == 1) {

                    limpiarPantalla();  //limpia y despues muestra las ganancias

                    MostrarTotalGanancia(&gananciasTotales, &saldo);
                    break;

                }

                if(aux1 > 0) {
    
                    //resultadoApuesta sirve para guardar lo que devolvio la apuesta, si un 1 o 0 
                    resultadoApuesta = RealizarApuestaBlackjack(&saldo, &apuesta, &apuesta2, &apuesta3);
    
                    //filtro para reiniciar las apuestas y reiniciar la ronda
                    if(resultadoApuesta == 0) {    

                        reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3);

                        continue;
    
                    }

                }

                if(aux2 > 0) {

                    //resultadoApuesta sirve para guardar lo que devolvio la apuesta, si un 1 o 0
                    resultadoApuesta = RealizarApuestaPares(&saldo, &apuesta, &apuesta2, &apuesta3);

                    //filtro para reiniciar las apuestas y reiniciar la ronda
                    if(resultadoApuesta == 0) {
        
                        reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3); 

                        continue;
    
                    }

                }

                if(aux3 > 0) {
 
                    //resultadoApuesta sirve para guardar lo que devolvio la apuesta, si un 1 o 0 
                    resultadoApuesta = RealizarApuesta21(&saldo, &apuesta, &apuesta2, &apuesta3);

                    //filtro para reiniciar las apuestas y reiniciar la ronda
                    if(resultadoApuesta == 0) {

                        reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3);

                        continue;

                    }
                }

                //comprueba que las apuestas sean validas para su posterior descuento de saldo
                int apuestasValidas = comprobarApuestas(&saldo, &apuesta, &apuesta2, &apuesta3);

                if(apuestasValidas == 0) {

                    reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3);

                    continue;

                }

                comprobarCantCartas(mazo, &cantidadMazos, &totalCartas, &indiceMazo);   //Antes de jugar una ronda comprueba si hay suficientes cartas restantes en el mazo

                //Estas declaraciones deben mantenerse dentro del while ya que se deben reiniciar cada ronda
                struct cartas manoJugador[180];
                struct cartas manoCrupier[180];

                int puntosJugador = 0;
                int contJugador = 0;
                int numCartaJugador = 3;

                int puntosCrupier = 0;
                int contCrupier = 0;
                int numCartaCrupier = 3;

                repartirCartasInicio(
                    //-----------------------Entran a la funcion los structs---------------------//
                    manoJugador,
                    manoCrupier,
                    mazo,
                    //-----------------------Entran a la funcion las direcciones de memoria de las variables(Anotadores)---------------------//
                    &puntosJugador,
                    &puntosCrupier,
                    &contJugador,
                    &contCrupier,
                    &indiceMazo
                );

                resolverParesPerfectos(manoJugador, &apuesta2, &saldo, &gananciasTotales);

                if(aux1 == 0 && aux3 == 0) {

                    if(saldo == 0) {

                        MostrarTotalGanancia(&gananciasTotales, &saldo);

                    }

                    reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3);

                    continue;

                }

                DesarrolloApuesta21(manoJugador, manoCrupier, &saldo, apuesta3, &gananciasTotales);

                if(aux1 == 0 && aux2 == 0) {

                    if(saldo == 0) {

                        MostrarTotalGanancia(&gananciasTotales, &saldo);

                    }

                    reiniciarApuestas(&apuesta, &apuesta2, &apuesta3, &aux1, &aux2, &aux3);

                    continue;

                }



                //PREGUNTA AL JUGADOR SI QUIERE UNA CARTA
                preguntarCarta(manoJugador, mazo, &puntosJugador, &contJugador, &indiceMazo, &numCartaJugador, &apuesta, &saldo);

                //QUIERO AQUI MOSTRAR LA SEGUNDA CARTA DEL CRUPIE
                mostrarCartaCrupier(manoCrupier, &puntosCrupier);

                //PIDE CARTA EL CRUPIER
                pedirCartaCrupier(manoCrupier, mazo, &puntosCrupier, &contCrupier, &indiceMazo, &puntosJugador, &numCartaCrupier);

                //RESUELVE LA PARTIDA
                resolucionRonda(&puntosJugador, &puntosCrupier, &saldo, &apuesta, &apuesta2, &apuesta3, &opcion, &gananciasTotales);
                
            }

            if (gananciasTotales > 0) {

                actualizarRanking(nombre, gananciasTotales);

            }
        
            break;

            }

            case 2:
            printf(" \n");
            mostrarRanking();
            opcion = 0;
            break;

            case 3:
            printf(" \n");
            comoJugar();
            opcion = 0;
            continue;

            case 4:
            printf("Saliendo del juego...\n");
            return 0;

            default:
            printf("Opcion no valida, elija otra opcion\n");
            opcion = 0;
            break;

        }
    }
}