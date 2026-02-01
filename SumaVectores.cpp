//
// Created by Orlando Andrade on 30/01/26.
//

#ifdef _WIN32
#include "pch.h" // Solo si usas Visual Studio con encabezados precompilados
#endif

#include <iostream>
#include <vector>
#include <cstdlib> // Para rand() y srand()
#include <ctime>   // Para time()

// Incluimos OpenMP solo si el compilador lo soporta
#ifdef _OPENMP
    #include <omp.h>
#else
    #define omp_get_thread_num() 0
    #define omp_get_num_threads() 1
#endif

#define N 1000 // Cantidad de elementos
#define CHUNK 100 // Tamaño del pedazo para cada hilo (opcional)
#define MOSTRAR 10 // Cuantos elementos imprimir al final

int main()
{
    std::cout << "Sumando Arreglos en Paralelo!\n";

    // 1. Crear los arreglos
    // Usamos std::vector para manejo de memoria más seguro en C++,
    // pero funciona igual que un arreglo tradicional int a[N]
    std::vector<int> a(N);
    std::vector<int> b(N);
    std::vector<int> r(N); // Arreglo Resultado

    // 2. Llenar arreglos con valores aleatorios
    // Esto se hace secuencial (usualmente es rápido) o también se podría paralelizar
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        a[i] = rand() % 100; // Números entre 0 y 99
        b[i] = rand() % 100;
    }

    std::cout << "Iniciando suma paralela de " << N << " elementos..." << std::endl;

    // 3. El ciclo FOR paralelo (El corazón del programa)
    // #pragma omp parallel for: Divide las iteraciones del bucle entre los hilos disponibles.
    // shared(a, b, r): Los arreglos son compartidos por todos.
    // private(i): La variable 'i' es propia de cada hilo (automático en for loops).
    // schedule(static): Reparte bloques equitativos (como en tu imagen: mitad y mitad si son 2 hilos).

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++)
    {
        // Esta es la operación: R = A + B
        r[i] = a[i] + b[i];

        // DESCOMENTAR LA SIGUIENTE LINEA SOLO PARA DEPURAR (hará el proceso más lento)
        // Para ver qué hilo hace qué suma (como en tu imagen):
        /*
        if (i < 10) {
            printf("Hilo %d calculando indice %d\n", omp_get_thread_num(), i);
        }
        */
    }

    std::cout << "Calculo terminado.\n\n";

    // 4. Imprimir una muestra de los resultados para verificar
    std::cout << "Imprimiendo los primeros " << MOSTRAR << " resultados:\n";
    std::cout << "Indice\tA\t+\tB\t=\tR\n";
    std::cout << "----------------------------------------\n";

    for (int i = 0; i < MOSTRAR; i++) {
        std::cout << i << "\t" << a[i] << "\t+\t" << b[i] << "\t=\t" << r[i] << std::endl;
    }

    return 0;
}