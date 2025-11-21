#include <stdio.h>
#include "header.h"
#include <omp.h>
#include <time.h>

int main(){
    double t1, t2;
    omp_set_num_threads(1); 
    
    t1 = omp_get_wtime();
    
    procesar_una_imagen("images/imagen_1/imagen_1.bmp");
    
    t2 = omp_get_wtime();
    printf("Tiempo para 1 imagen: %lf segundos\n", t2 - t1);
    return 0;
}