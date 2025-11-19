# Calculo de Masa y Centro de Masa mediante Integracion Triple

## Descripcion

Programa en C que calcula la masa total y el centro de masa de un cuerpo tridimensional con densidad variable, utilizando metodos de integracion numerica.

## Estructura del Proyecto

```
triple_integral/
├── src/
│   ├── main.c          # Programa principal
│   ├── integracion.c   # Metodos de integracion
│   └── densidades.c    # Funciones de densidad
├── include/
│   ├── integracion.h   # Declaraciones de integracion
│   └── densidades.h    # Declaraciones de densidades
├── Makefile            # Reglas de compilacion
└── README.md           # Este archivo
```

## Compilacion

Para compilar el proyecto:

```bash
make
```

Para limpiar los archivos generados:

```bash
make clean
```

Para compilar y ejecutar:

```bash
make run
```

## Uso

El programa solicita al usuario:

1. Limites de integracion (xmin, xmax, ymin, ymax, zmin, zmax)
2. Metodo de integracion:
   - Sumas de Riemann
   - Monte Carlo
3. Tipo de densidad:
   - Constante: rho = 1
   - Lineal: rho = ax + by + cz
   - Gaussiana: rho = exp(-(x^2 + y^2 + z^2))
4. Parametros del metodo (subdivisiones o muestras)

## Salida

Los resultados se muestran en pantalla y se guardan en `resultados.csv` con el formato:

```
Metodo, Densidad, Nx, Ny, Nz, M, x_bar, y_bar, z_bar, Tiempo
```

## Fundamento Teorico

La masa total se calcula como:

M = ∫∫∫ ρ(x, y, z) dV

El centro de masa:

x̄ = (1/M) ∫∫∫ x·ρ(x, y, z) dV
ȳ = (1/M) ∫∫∫ y·ρ(x, y, z) dV
z̄ = (1/M) ∫∫∫ z·ρ(x, y, z) dV

## Metodos Numericos

### Sumas de Riemann

Divide la region en Nx × Ny × Nz subceldas y evalua la funcion en el centro de cada una:

I ≈ Σ f(xi, yj, zk) · ΔV

### Monte Carlo

Genera N puntos aleatorios y estima la integral como:

I ≈ V · (1/N) · Σ f(xi, yi, zi)

## Verificacion

Para verificar el funcionamiento, use el caso de densidad constante sobre un cubo unitario [0,1]³:

- Masa esperada: M = 1
- Centro de masa esperado: (0.5, 0.5, 0.5)

## Requisitos

- Compilador GCC
- Biblioteca estandar de C (stdlib.h, stdio.h, math.h, time.h)

## Autor

Universidad Nacional de Colombia
Curso de Calculo Vectorial
