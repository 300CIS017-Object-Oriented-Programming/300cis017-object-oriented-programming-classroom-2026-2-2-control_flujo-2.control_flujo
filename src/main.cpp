// src/main.cpp
#include "reproductor.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<Cancion> catalogo = {
        {"La Gota Fria", "Carlos Vives", "Vallenato", 245, 1250000, 4.6},
        {"La Rebelion", "Joe Arroyo", "Salsa", 260, 82000, 4.2},
        {"Rio", "Bomba Estereo", "Electronica", 210, 15300, 3.8},
    };

    bool ejecutando = true;
    while (ejecutando) {
        std::cout << "\n=== Sonora ===\n";
        std::cout << "1. Mostrar catalogo\n";
        std::cout << "2. Registrar una reproduccion\n";
        std::cout << "3. Clasificar una cancion por reproducciones\n";
        std::cout << "4. Ver si una cancion es recomendable\n";
        std::cout << "5. Interpretar una calificacion (1 a 5)\n";
        std::cout << "6. Salir\n";
        std::cout << "Elige una opcion: ";

        int opcion = 0;
        std::cin >> opcion;

        switch (opcion) {
            case 1:
                for (Cancion& cancion : catalogo) {
                    mostrar_cancion(cancion);
                }
                break;
            // case 2:
            //     // Se descomenta en la seccion 4 (paso de parametros)
            //     std::cout << "Antes: " << catalogo[0].reproducciones << "\n";
            //     registrar_reproduccion(catalogo[0]);
            //     std::cout << "Despues: " << catalogo[0].reproducciones << "\n";
            //     break;
            // case 3:
            //     // Se descomenta en la seccion 5 (condicionales)
            //     for (Cancion& cancion : catalogo) {
            //         std::cout << cancion.titulo << ": "
            //                    << clasificar_por_reproducciones(cancion.reproducciones)
            //                    << "\n";
            //     }
            //     break;
            // case 4:
            //     // Se descomenta en la seccion 6 (operadores booleanos)
            //     for (Cancion& cancion : catalogo) {
            //         bool recomendable = es_recomendable(cancion.reproducciones, cancion.calificacion);
            //         std::cout << cancion.titulo << ": "
            //                    << (recomendable ? "Recomendable" : "No recomendable")
            //                    << "\n";
            //     }
            //     break;
            // case 5: {
            //     // Se descomenta en la seccion 7 (switch)
            //     std::cout << "Ingresa una calificacion entera de 1 a 5: ";
            //     int calificacion_ingresada = 0;
            //     std::cin >> calificacion_ingresada;
            //     std::cout << interpretar_calificacion(calificacion_ingresada) << "\n";
            //     break;
            // }
            case 6:
                ejecutando = false;
                break;
            default:
                std::cout << "Opcion invalida.\n";
                break;
        }
    }

    std::cout << "Hasta pronto.\n";
    return 0;
}
