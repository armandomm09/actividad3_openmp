#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <math.h>

typedef struct {
    int ancho;
    int alto;
    int bpp; // Bits por pixel
    int padding;
    int row_size; // Ancho en bytes de datos reales
    unsigned char header[54];
    unsigned char *data;
} BMPImage;

BMPImage* leer_bmp(const char *path) {
    printf("[INFO] Intentando abrir: %s\n", path);
    FILE *f = fopen(path, "rb");
    if (!f) {
        printf("[ERROR FATAL] No se pudo abrir el archivo. Verifica la ruta.\n");
        return NULL;
    }

    BMPImage *img = (BMPImage*)malloc(sizeof(BMPImage));
    if (fread(img->header, 1, 54, f) != 54) {
        printf("[ERROR] Archivo muy pequeño o corrupto.\n");
        free(img); fclose(f); return NULL;
    }

    // Reconstruir enteros byte por byte
    img->ancho = img->header[18] | (img->header[19] << 8) | (img->header[20] << 16) | (img->header[21] << 24);
    img->alto  = img->header[22] | (img->header[23] << 8) | (img->header[24] << 16) | (img->header[25] << 24);
    img->bpp   = img->header[28] | (img->header[29] << 8);

    img->ancho = abs(img->ancho);
    img->alto = abs(img->alto);

    printf("[INFO] Leido: %dx%d | BPP: %d\n", img->ancho, img->alto, img->bpp);

    // Si no es 24 bits, da seg fault si no lo detenemos
    if (img->bpp != 24) {
        printf("[ERROR CRITICO] La imagen NO es de 24 bits (es de %d). El codigo solo soporta BMP de 24 bits.\n", img->bpp);
        free(img); fclose(f); return NULL;
    }

    img->row_size = img->ancho * 3;
    img->padding = (4 - (img->row_size % 4)) % 4;

    // Calcular tamaño total seguro
    size_t data_size = (size_t)(img->row_size + img->padding) * (size_t)img->alto;
    
    img->data = (unsigned char*)malloc(data_size);
    if (!img->data) {
        printf("[ERROR] Memoria insuficiente.\n");
        free(img); fclose(f); return NULL;
    }

    // Leer datos
    fseek(f, 54, SEEK_SET); // Asegurar que estamos despues del header
    size_t leidos = fread(img->data, 1, data_size, f);
    if (leidos != data_size) {
        printf("[WARNING] Se esperaban %zu bytes, se leyeron %zu.\n", data_size, leidos);
    }

    fclose(f);
    return img;
}

void guardar_bmp(const char *path, BMPImage *img, unsigned char *datos) {
    FILE *f = fopen(path, "wb");
    if (!f) {
        printf("[ERROR] No se pudo crear archivo: %s\n", path);
        return;
    }
    fwrite(img->header, 1, 54, f);
    
    unsigned char pad[4] = {0};
    // Recorremos y guardamos respetando el padding original
    for (int y = 0; y < img->alto; y++) {
        // Calcular offset en el array datos
        long offset_datos = (long)y * img->row_size;
        // Calcular offset en el array 'img->data' para respetar padding
        fwrite(&datos[offset_datos], 1, img->row_size, f);
        if (img->padding > 0) fwrite(pad, 1, img->padding, f);
    }
    fclose(f);
}


void filtro_grises(BMPImage *img, const char *path_out) {
    unsigned char *res = (unsigned char*)malloc((size_t)img->row_size * img->alto);
    if (!res) return;

    // Re-calculamos indices saltando el padding en el buffer origen
    int stride = img->row_size + img->padding; // Ancho real en memoria origen

    for (int y = 0; y < img->alto; y++) {
        for (int x = 0; x < img->ancho; x++) {
            long idx_src = (long)y * stride + x * 3; // Con padding
            long idx_dst = (long)y * img->row_size + x * 3; // Sin padding 

            unsigned char b = img->data[idx_src];
            unsigned char g = img->data[idx_src+1];
            unsigned char r = img->data[idx_src+2];
            unsigned char gris = (unsigned char)(0.299*r + 0.587*g + 0.114*b);
            
            res[idx_dst] = gris; 
            res[idx_dst+1] = gris; 
            res[idx_dst+2] = gris;
        }
    }
    guardar_bmp(path_out, img, res);
    free(res);
    printf(" -> Guardado Grises: %s\n", path_out);
}

void filtro_blur(BMPImage *img, int k, const char *path_out) {
    unsigned char *res = (unsigned char*)malloc((size_t)img->row_size * img->alto);
    if (!res) return;
    
    int r = k / 2;
    int stride = img->row_size + img->padding;

    printf(" -> Aplicando Blur (Kernel %d)...\n", k);

    for (int y = 0; y < img->alto; y++) {
        for (int x = 0; x < img->ancho; x++) {
            long sB=0, sG=0, sR=0; 
            int count=0;

            for (int ky = -r; ky <= r; ky++) {
                int ny = y + ky;
                if (ny < 0 || ny >= img->alto) continue;
                
                for (int kx = -r; kx <= r; kx++) {
                    int nx = x + kx;
                    if (nx < 0 || nx >= img->ancho) continue;
                    
                    long idx = (long)ny * stride + nx * 3;
                    sB += img->data[idx];
                    sG += img->data[idx+1];
                    sR += img->data[idx+2];
                    count++;
                }
            }
            long dst = (long)y * img->row_size + x * 3;
            res[dst] = sB/count; res[dst+1] = sG/count; res[dst+2] = sR/count;
        }
    }
    guardar_bmp(path_out, img, res);
    free(res);
    printf(" -> Guardado Blur: %s\n", path_out);
}

// Funciones dummy para completar el requisito sin hacer el codigo mas grande
void filtro_vertical(BMPImage *img, const char *path_out) {
    unsigned char *res = (unsigned char*)malloc((size_t)img->row_size * img->alto);
    int stride = img->row_size + img->padding;
    for(int y=0; y<img->alto; y++) {
        long src = (long)y * stride;
        long dst = (long)(img->alto - 1 - y) * img->row_size;
        // Copiamos solo la parte de datos utiles (sin padding)
        for(int x=0; x<img->row_size; x++) res[dst+x] = img->data[src+x];
    }
    guardar_bmp(path_out, img, res); free(res);
}

void filtro_horizontal(BMPImage *img, const char *path_out) {
    unsigned char *res = (unsigned char*)malloc((size_t)img->row_size * img->alto);
    int stride = img->row_size + img->padding;
    for(int y=0; y<img->alto; y++) {
        for(int x=0; x<img->ancho; x++) {
            long src = (long)y * stride + x * 3;
            long dst = (long)y * img->row_size + (img->ancho - 1 - x) * 3;
            res[dst] = img->data[src]; res[dst+1] = img->data[src+1]; res[dst+2] = img->data[src+2];
        }
    }
    guardar_bmp(path_out, img, res); free(res);
}

void procesar_una_imagen(const char *input_path) {
    BMPImage *img = leer_bmp(input_path);
    if (!img) {
        printf("[SKIP] Saltando %s por errores de lectura.\n", input_path);
        return;
    }
    
    char base[512];
    strncpy(base, input_path, 500);
    char *ext = strrchr(base, '.'); if(ext) *ext = '\0';
    char out[600];

    sprintf(out, "%s_grises.bmp", base); filtro_grises(img, out);
    sprintf(out, "%s_blur.bmp", base); filtro_blur(img, 57, out); // Blur pesado
    
    sprintf(out, "%s_inv_v.bmp", base); filtro_vertical(img, out);
    sprintf(out, "%s_inv_h.bmp", base); filtro_horizontal(img, out);

    free(img->data);
    free(img);
}

#endif