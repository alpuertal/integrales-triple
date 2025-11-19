#ifndef DENSIDADES_H
#define DENSIDADES_H

/*
 * Modulo de funciones de densidad para calculo de masa y centro de masa
 * Este archivo contiene las declaraciones de tres modelos de densidad
 * utilizados en el calculo de integrales triples
 */

/*
 * Densidad constante: rho(x, y, z) = 1
 * Modelo utilizado para cuerpos homogeneos donde la masa se distribuye
 * uniformemente en todo el volumen. Aplicable en materiales uniformes
 * como bloques de metal puro o plasticos homogeneos.
 */
double densidad_constante(double x, double y, double z);

/*
 * Densidad lineal: rho(x, y, z) = ax + by + cz
 * Modelo que representa una variacion lineal de la densidad en funcion
 * de la posicion. Util para materiales con gradientes de densidad,
 * como capas sedimentarias o materiales con impurezas distribuidas
 * linealmente.
 * Parametros a, b, c: coeficientes de la combinacion lineal
 */
double densidad_lineal(double x, double y, double z, double a, double b, double c);

/*
 * Densidad gaussiana: rho(x, y, z) = exp(-(x^2 + y^2 + z^2))
 * Modelo que representa una concentracion de masa centrada en el origen
 * que decrece exponencialmente con la distancia. Aplicable en nubes
 * de gas, distribuciones de probabilidad espacial o modelos de
 * particulas subatomicas.
 */
double densidad_gaussiana(double x, double y, double z);

/*
 * Tipo de puntero a funcion de densidad simple (sin parametros adicionales)
 * Utilizado para pasar funciones de densidad a los metodos de integracion
 */
typedef double (*FuncionDensidad)(double, double, double);

#endif
