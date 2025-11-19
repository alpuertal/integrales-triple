#ifndef INTEGRACION_H
#define INTEGRACION_H

#include "densidades.h"

/*
 * Modulo de integracion numerica para integrales triples
 * Implementa los metodos de Riemann y Monte Carlo para aproximar
 * integrales de la forma I = integral triple de f(x,y,z) dV
 */

/*
 * Estructura para almacenar los limites de integracion
 * Define una region rectangular en el espacio tridimensional
 */
typedef struct {
    double xmin, xmax;
    double ymin, ymax;
    double zmin, zmax;
} LimitesIntegracion;

/*
 * Estructura para almacenar los resultados del calculo
 * Contiene la masa total y las coordenadas del centro de masa
 */
typedef struct {
    double masa;
    double x_bar;
    double y_bar;
    double z_bar;
    double tiempo;
} ResultadoCentroMasa;

/*
 * Metodo de Riemann tridimensional
 * Divide la region en Nx * Ny * Nz subceldas y evalua la funcion
 * en el centro de cada subcelda
 *
 * Parametros:
 *   func: puntero a la funcion a integrar
 *   limites: estructura con los limites de integracion
 *   Nx, Ny, Nz: numero de subdivisiones en cada eje
 *
 * Retorna: valor aproximado de la integral
 */
double integral_riemann(FuncionDensidad func, LimitesIntegracion limites,
                        int Nx, int Ny, int Nz);

/*
 * Metodo de Monte Carlo
 * Genera N puntos aleatorios dentro de la region y estima la integral
 * como el promedio de las evaluaciones multiplicado por el volumen
 *
 * Parametros:
 *   func: puntero a la funcion a integrar
 *   limites: estructura con los limites de integracion
 *   N: numero de muestras aleatorias
 *
 * Retorna: valor aproximado de la integral
 */
double integral_montecarlo(FuncionDensidad func, LimitesIntegracion limites, int N);

/*
 * Calcula la masa total y el centro de masa usando el metodo de Riemann
 *
 * Parametros:
 *   func: funcion de densidad
 *   limites: limites de integracion
 *   Nx, Ny, Nz: subdivisiones en cada eje
 *
 * Retorna: estructura con masa y centro de masa
 */
ResultadoCentroMasa calcular_centro_masa_riemann(FuncionDensidad func,
                                                  LimitesIntegracion limites,
                                                  int Nx, int Ny, int Nz);

/*
 * Calcula la masa total y el centro de masa usando Monte Carlo
 *
 * Parametros:
 *   func: funcion de densidad
 *   limites: limites de integracion
 *   N: numero de muestras
 *
 * Retorna: estructura con masa y centro de masa
 */
ResultadoCentroMasa calcular_centro_masa_montecarlo(FuncionDensidad func,
                                                     LimitesIntegracion limites,
                                                     int N);

/*
 * Calcula el volumen de la region de integracion
 */
double calcular_volumen(LimitesIntegracion limites);

/*
 * Inicializa la semilla del generador de numeros aleatorios
 * Usa el tiempo actual del sistema para obtener diferentes secuencias
 */
void inicializar_semilla(void);

#endif
