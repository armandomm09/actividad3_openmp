#include <stdio.h>
#include "header.h"
#include <omp.h>
#include <time.h>

// Numero de hilos a usar
#define NUM_THREADS 30

int main(){
    double t1, t2, tiempo;
    
    // Configurar numero de hilos concurrentes
    omp_set_num_threads(NUM_THREADS);
    
    printf("========================================\n");
    printf(" INICIANDO PROCESAMIENTO MASIVO (30 IMAGENES)\n");
    printf(" Hilos concurrentes: %d\n", NUM_THREADS);
    printf("========================================\n");
    
    t1 = omp_get_wtime();
    
    #pragma omp parallel
    {
        // Imprimir solo una vez la info de OpenMP
        #pragma omp single
        printf("[INFO] OpenMP activo con %d hilos de trabajo.\n\n", omp_get_num_threads());

        #pragma omp sections
        {
            #pragma omp section
            procesar_una_imagen("images/imagen_1/imagen_1.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_2/imagen_2.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_3/imagen_3.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_4/imagen_4.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_5/imagen_5.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_6/imagen_6.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_7/imagen_7.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_8/imagen_8.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_9/imagen_9.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_10/imagen_10.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_11/imagen_11.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_12/imagen_12.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_13/imagen_13.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_14/imagen_14.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_15/imagen_15.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_16/imagen_16.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_17/imagen_17.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_18/imagen_18.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_19/imagen_19.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_20/imagen_20.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_21/imagen_21.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_22/imagen_22.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_23/imagen_23.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_24/imagen_24.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_25/imagen_25.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_26/imagen_26.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_27/imagen_27.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_28/imagen_28.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_29/imagen_29.bmp");
            
            #pragma omp section
            procesar_una_imagen("images/imagen_30/imagen_30.bmp");
        }
    }
    
    t2 = omp_get_wtime();
    tiempo = t2 - t1;
    
    printf("\n========================================\n");
    printf(" PROCESO COMPLETADO EXITOSAMENTE\n");
    printf(" Tiempo total de ejecución: %lf segundos\n", tiempo);
    printf("========================================\n");
    
    return 0;
}