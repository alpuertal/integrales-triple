#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/densidades.h"
#include "../include/integracion.h"

/*
 * Programa principal para el calculo de masa y centro de masa
 * Universidad Nacional de Colombia - Calculo Vectorial
 */

/* Variables globales para los coeficientes de densidad lineal */
static double coef_a = 1.0;
static double coef_b = 1.0;
static double coef_c = 1.0;

/*
 * Funcion envoltorio para densidad lineal
 * Necesaria para usar con el puntero a funcion FuncionDensidad
 */
static double densidad_lineal_wrapper(double x, double y, double z) {
    return densidad_lineal(x, y, z, coef_a, coef_b, coef_c);
}

/*
 * Muestra el menu principal del programa
 */
static void mostrar_menu(void) {
    printf("\n========================================\n");
    printf("  CALCULO DE MASA Y CENTRO DE MASA\n");
    printf("  Integracion Triple Numerica\n");
    printf("========================================\n\n");
}

/*
 * Solicita los limites de integracion al usuario
 */
static LimitesIntegracion solicitar_limites(void) {
    LimitesIntegracion lim;

    printf("Ingrese los limites de integracion:\n");
    printf("  x_min: ");
    scanf("%lf", &lim.xmin);
    printf("  x_max: ");
    scanf("%lf", &lim.xmax);
    printf("  y_min: ");
    scanf("%lf", &lim.ymin);
    printf("  y_max: ");
    scanf("%lf", &lim.ymax);
    printf("  z_min: ");
    scanf("%lf", &lim.zmin);
    printf("  z_max: ");
    scanf("%lf", &lim.zmax);

    return lim;
}

/*
 * Solicita el metodo de integracion
 * Retorna 1 para Riemann, 2 para Monte Carlo
 */
static int solicitar_metodo(void) {
    int metodo;

    printf("\nSeleccione el metodo de integracion:\n");
    printf("  1. Sumas de Riemann\n");
    printf("  2. Monte Carlo\n");
    printf("Opcion: ");
    scanf("%d", &metodo);

    return metodo;
}

/*
 * Solicita el tipo de densidad
 * Retorna 1 para constante, 2 para lineal, 3 para gaussiana
 */
static int solicitar_densidad(void) {
    int tipo;

    printf("\nSeleccione el tipo de densidad:\n");
    printf("  1. Constante: rho = 1\n");
    printf("  2. Lineal: rho = ax + by + cz\n");
    printf("  3. Gaussiana: rho = exp(-(x^2 + y^2 + z^2))\n");
    printf("Opcion: ");
    scanf("%d", &tipo);

    if (tipo == 2) {
        printf("\nIngrese los coeficientes de la densidad lineal:\n");
        printf("  a: ");
        scanf("%lf", &coef_a);
        printf("  b: ");
        scanf("%lf", &coef_b);
        printf("  c: ");
        scanf("%lf", &coef_c);
    }

    return tipo;
}

/*
 * Obtiene la funcion de densidad correspondiente al tipo seleccionado
 */
static FuncionDensidad obtener_funcion_densidad(int tipo) {
    switch (tipo) {
        case 1:
            return densidad_constante;
        case 2:
            return densidad_lineal_wrapper;
        case 3:
            return densidad_gaussiana;
        default:
            return densidad_constante;
    }
}

/*
 * Obtiene el nombre del tipo de densidad para el archivo de salida
 */
static const char* nombre_densidad(int tipo) {
    switch (tipo) {
        case 1:
            return "Constante";
        case 2:
            return "Lineal";
        case 3:
            return "Gaussiana";
        default:
            return "Desconocido";
    }
}

/*
 * Guarda los resultados en un archivo CSV
 */
static void guardar_resultados(const char* metodo, const char* densidad,
                                int Nx, int Ny, int Nz,
                                ResultadoCentroMasa resultado) {
    FILE* archivo;
    int existe = 0;

    /* Verificar si el archivo ya existe */
    archivo = fopen("resultados.csv", "r");
    if (archivo != NULL) {
        existe = 1;
        fclose(archivo);
    }

    /* Abrir en modo append */
    archivo = fopen("resultados.csv", "a");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de resultados.\n");
        return;
    }

    /* Escribir encabezado si el archivo es nuevo */
    if (!existe) {
        fprintf(archivo, "Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo\n");
    }

    /* Escribir los resultados */
    fprintf(archivo, "%s,%s,%d,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f\n",
            metodo, densidad, Nx, Ny, Nz,
            resultado.masa, resultado.x_bar, resultado.y_bar, resultado.z_bar,
            resultado.tiempo);

    fclose(archivo);
    printf("\nResultados guardados en 'resultados.csv'\n");
}

/*
 * Muestra los resultados en pantalla
 */
static void mostrar_resultados(ResultadoCentroMasa resultado) {
    printf("\n========================================\n");
    printf("           RESULTADOS\n");
    printf("========================================\n");
    printf("  Masa total (M):     %.6f\n", resultado.masa);
    printf("  Centro de masa:\n");
    printf("    x_bar:            %.6f\n", resultado.x_bar);
    printf("    y_bar:            %.6f\n", resultado.y_bar);
    printf("    z_bar:            %.6f\n", resultado.z_bar);
    printf("  Tiempo de calculo:  %.6f segundos\n", resultado.tiempo);
    printf("========================================\n");
}

int main(void) {
    LimitesIntegracion limites;
    ResultadoCentroMasa resultado;
    FuncionDensidad func_densidad;
    int metodo, tipo_densidad;
    int Nx, Ny, Nz, N;

    /* Inicializar semilla para Monte Carlo */
    inicializar_semilla();

    /* Mostrar menu y solicitar datos */
    mostrar_menu();
    limites = solicitar_limites();
    metodo = solicitar_metodo();
    tipo_densidad = solicitar_densidad();

    /* Obtener la funcion de densidad */
    func_densidad = obtener_funcion_densidad(tipo_densidad);

    /* Realizar el calculo segun el metodo seleccionado */
    if (metodo == 1) {
        /* Metodo de Riemann */
        printf("\nIngrese el numero de subdivisiones:\n");
        printf("  Nx: ");
        scanf("%d", &Nx);
        printf("  Ny: ");
        scanf("%d", &Ny);
        printf("  Nz: ");
        scanf("%d", &Nz);

        resultado = calcular_centro_masa_riemann(func_densidad, limites, Nx, Ny, Nz);

        mostrar_resultados(resultado);
        guardar_resultados("Riemann", nombre_densidad(tipo_densidad),
                          Nx, Ny, Nz, resultado);
    } else if (metodo == 2) {
        /* Metodo de Monte Carlo */
        printf("\nIngrese el numero de muestras (N): ");
        scanf("%d", &N);

        /* Para Monte Carlo usamos N como referencia en las tres dimensiones */
        Nx = N;
        Ny = N;
        Nz = N;

        resultado = calcular_centro_masa_montecarlo(func_densidad, limites, N);

        mostrar_resultados(resultado);
        guardar_resultados("MonteCarlo", nombre_densidad(tipo_densidad),
                          Nx, Ny, Nz, resultado);
    } else {
        printf("Error: Metodo no valido.\n");
        return 1;
    }

    return 0;
}
