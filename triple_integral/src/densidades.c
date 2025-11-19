#include <math.h>
#include "../include/densidades.h"

/*
 * Implementacion de las funciones de densidad
 */

double densidad_constante(double x, double y, double z) {
    /*
     * Retorna 1 para cualquier punto del espacio
     * La masa total sera igual al volumen de la region
     */
    (void)x;
    (void)y;
    (void)z;
    return 1.0;
}

double densidad_lineal(double x, double y, double z, double a, double b, double c) {
    /*
     * Calcula la densidad como combinacion lineal de las coordenadas
     * rho = ax + by + cz
     */
    return a * x + b * y + c * z;
}

double densidad_gaussiana(double x, double y, double z) {
    /*
     * Calcula la densidad gaussiana centrada en el origen
     * rho = exp(-(x^2 + y^2 + z^2))
     * La funcion exp se obtiene de math.h
     */
    double r_cuadrado = x * x + y * y + z * z;
    return exp(-r_cuadrado);
}
