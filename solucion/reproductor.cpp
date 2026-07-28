// solucion/reproductor.cpp
#include "reproductor.h"

#include <iostream>


void mostrar_cancion(Cancion& cancion) {
    std::cout << cancion.titulo << " - " << cancion.artista
               << " (" << cancion.genero << ", "
               << cancion.reproducciones << " reproducciones)" << std::endl;
}


void registrar_reproduccion(Cancion& cancion) {
    cancion.reproducciones = cancion.reproducciones + 1;
}


std::string clasificar_por_reproducciones(int reproducciones) {
    if (reproducciones >= 1000000) {
        return "Viral";
    } else if (reproducciones >= 100000) {
        return "Popular";
    } else if (reproducciones >= 10000) {
        return "Emergente";
    } else {
        return "Nueva";
    }
}


bool es_recomendable(int reproducciones, double calificacion) {
    return reproducciones > 50000 && calificacion > 4.0;
}


std::string interpretar_calificacion(int calificacion_redondeada) {
    switch (calificacion_redondeada) {
        case 5:
            return "Excelente";
        case 4:
            return "Buena";
        case 3:
            return "Regular";
        case 2:
            return "Baja";
        case 1:
            return "Muy baja";
        default:
            return "Calificacion invalida";
    }
}
