#include <stdlib.h>
#include <time.h>
#include "../include/integracion.h"

/*
 * Implementacion de los metodos de integracion numerica
 */

double calcular_volumen(LimitesIntegracion limites) {
    /*
     * Calcula el volumen de la region rectangular
     * V = (xmax - xmin) * (ymax - ymin) * (zmax - zmin)
     */
    double dx = limites.xmax - limites.xmin;
    double dy = limites.ymax - limites.ymin;
    double dz = limites.zmax - limites.zmin;
    return dx * dy * dz;
}

void inicializar_semilla(void) {
    /*
     * Inicializa el generador de numeros aleatorios con el tiempo actual
     * Esto asegura secuencias diferentes en cada ejecucion
     */
    srand((unsigned int)time(NULL));
}

static double numero_aleatorio(double min, double max) {
    /*
     * Genera un numero aleatorio uniforme en el intervalo [min, max]
     * Usa rand() de stdlib.h normalizado al rango deseado
     */
    double normalizado = (double)rand() / (double)RAND_MAX;
    return min + normalizado * (max - min);
}

double integral_riemann(FuncionDensidad func, LimitesIntegracion limites,
                        int Nx, int Ny, int Nz) {
    /*
     * Implementacion del metodo de Riemann tridimensional
     * Se divide la region en subceldas y se evalua en el centro de cada una
     */

    double dx = (limites.xmax - limites.xmin) / Nx;
    double dy = (limites.ymax - limites.ymin) / Ny;
    double dz = (limites.zmax - limites.zmin) / Nz;
    double dV = dx * dy * dz;

    double suma = 0.0;
    int i, j, k;
    double x, y, z;

    for (i = 0; i < Nx; i++) {
        /* Centro de la subcelda en x */
        x = limites.xmin + (i + 0.5) * dx;

        for (j = 0; j < Ny; j++) {
            /* Centro de la subcelda en y */
            y = limites.ymin + (j + 0.5) * dy;

            for (k = 0; k < Nz; k++) {
                /* Centro de la subcelda en z */
                z = limites.zmin + (k + 0.5) * dz;

                suma += func(x, y, z);
            }
        }
    }

    return suma * dV;
}

double integral_montecarlo(FuncionDensidad func, LimitesIntegracion limites, int N) {
    /*
     * Implementacion del metodo de Monte Carlo
     * Genera N puntos aleatorios y calcula el promedio de f
     * La integral se aproxima como V * (1/N) * sum(f(xi, yi, zi))
     */

    double volumen = calcular_volumen(limites);
    double suma = 0.0;
    int i;
    double x, y, z;

    for (i = 0; i < N; i++) {
        /* Generar punto aleatorio dentro de la region */
        x = numero_aleatorio(limites.xmin, limites.xmax);
        y = numero_aleatorio(limites.ymin, limites.ymax);
        z = numero_aleatorio(limites.zmin, limites.zmax);

        suma += func(x, y, z);
    }

    return volumen * suma / N;
}

ResultadoCentroMasa calcular_centro_masa_riemann(FuncionDensidad func,
                                                  LimitesIntegracion limites,
                                                  int Nx, int Ny, int Nz) {
    /*
     * Calcula la masa y el centro de masa usando sumas de Riemann
     * Se calculan cuatro integrales: M, Mx, My, Mz
     */

    clock_t inicio = clock();
    ResultadoCentroMasa resultado;

    double dx = (limites.xmax - limites.xmin) / Nx;
    double dy = (limites.ymax - limites.ymin) / Ny;
    double dz = (limites.zmax - limites.zmin) / Nz;
    double dV = dx * dy * dz;

    double suma_masa = 0.0;
    double suma_x = 0.0;
    double suma_y = 0.0;
    double suma_z = 0.0;

    int i, j, k;
    double x, y, z, rho;

    for (i = 0; i < Nx; i++) {
        x = limites.xmin + (i + 0.5) * dx;

        for (j = 0; j < Ny; j++) {
            y = limites.ymin + (j + 0.5) * dy;

            for (k = 0; k < Nz; k++) {
                z = limites.zmin + (k + 0.5) * dz;

                rho = func(x, y, z);
                suma_masa += rho;
                suma_x += x * rho;
                suma_y += y * rho;
                suma_z += z * rho;
            }
        }
    }

    resultado.masa = suma_masa * dV;

    /* Evitar division por cero */
    if (resultado.masa > 0.0) {
        resultado.x_bar = (suma_x * dV) / resultado.masa;
        resultado.y_bar = (suma_y * dV) / resultado.masa;
        resultado.z_bar = (suma_z * dV) / resultado.masa;
    } else {
        resultado.x_bar = 0.0;
        resultado.y_bar = 0.0;
        resultado.z_bar = 0.0;
    }

    clock_t fin = clock();
    resultado.tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;

    return resultado;
}

ResultadoCentroMasa calcular_centro_masa_montecarlo(FuncionDensidad func,
                                                     LimitesIntegracion limites,
                                                     int N) {
    /*
     * Calcula la masa y el centro de masa usando Monte Carlo
     * Se evaluan las cuatro integrales simultaneamente en cada punto
     */

    clock_t inicio = clock();
    ResultadoCentroMasa resultado;

    double volumen = calcular_volumen(limites);

    double suma_masa = 0.0;
    double suma_x = 0.0;
    double suma_y = 0.0;
    double suma_z = 0.0;

    int i;
    double x, y, z, rho;

    for (i = 0; i < N; i++) {
        x = numero_aleatorio(limites.xmin, limites.xmax);
        y = numero_aleatorio(limites.ymin, limites.ymax);
        z = numero_aleatorio(limites.zmin, limites.zmax);

        rho = func(x, y, z);
        suma_masa += rho;
        suma_x += x * rho;
        suma_y += y * rho;
        suma_z += z * rho;
    }

    resultado.masa = volumen * suma_masa / N;

    /* Evitar division por cero */
    if (suma_masa > 0.0) {
        resultado.x_bar = suma_x / suma_masa;
        resultado.y_bar = suma_y / suma_masa;
        resultado.z_bar = suma_z / suma_masa;
    } else {
        resultado.x_bar = 0.0;
        resultado.y_bar = 0.0;
        resultado.z_bar = 0.0;
    }

    clock_t fin = clock();
    resultado.tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;

    return resultado;
}
