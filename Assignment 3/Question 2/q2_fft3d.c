
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


void fft1D(float *real, float *imag, int N) {
    double PI = acos(-1.0);
    float *outR = (float *)malloc(N * sizeof(float));
    float *outI = (float *)malloc(N * sizeof(float));
    for (int k = 0; k < N; k++) {
        outR[k] = 0;
        outI[k] = 0;
        for (int n = 0; n < N; n++) {
            double angle = -2.0 * PI * k * n / N;
            outR[k] += real[n] * cos(angle) - imag[n] * sin(angle);
            outI[k] += real[n] * sin(angle) + imag[n] * cos(angle);
        }
    }
    for (int k = 0; k < N; k++) {   // copy result back (in place)
        real[k] = outR[k];
        imag[k] = outI[k];
    }
    free(outR);
    free(outI);
}

//2D FFT on an N x N sheet using the mapped row pointers 
void fft2D(float **real_sheet, float **imag_sheet, int N) {
    // 1D-FFT along all rows
    for (int i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }
    // 1D-FFT along all columns using temporary arrays 
    float *colR = (float *)malloc(N * sizeof(float));
    float *colI = (float *)malloc(N * sizeof(float));
    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {      // copy column out
            colR[i] = real_sheet[i][j];
            colI[i] = imag_sheet[i][j];
        }
        fft1D(colR, colI, N);
        for (int i = 0; i < N; i++) {      // copy column back
            real_sheet[i][j] = colR[i];
            imag_sheet[i][j] = colI[i];
        }
    }
    free(colR);
    free(colI);
}

// ---------- Pointer mapping helpers ----------

float ***mapVolume(float *block, int N) {
    float ***vol = (float ***)malloc(N * sizeof(float **));   //N sheet pointers
    for (int k = 0; k < N; k++) {
        vol[k] = (float **)malloc(N * sizeof(float *));       //N row pointers per sheet 
        for (int i = 0; i < N; i++) {
            vol[k][i] = &block[(k * N + i) * N];
        }
    }
    return vol;
}

// Free the pointer arrays (not the 1D block) 
void freeMap(float ***vol, int N) {
    for (int k = 0; k < N; k++) {
        free(vol[k]);
    }
    free(vol);
}

int main() {
    // Read N from the file 
    FILE *fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open grid3d.txt\n");
        return 1;
    }
    int N;
    fscanf(fp, "%d", &N);

    // Allocate the 1D blocks (calloc sets imaginary parts to 0) and map them 
    float *realBlock = (float *)calloc((size_t)N * N * N, sizeof(float));
    float *imagBlock = (float *)calloc((size_t)N * N * N, sizeof(float));
    float ***real = mapVolume(realBlock, N);
    float ***imag = mapVolume(imagBlock, N);

    // Read the N^3 values (real part only) 
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                fscanf(fp, "%f", &real[k][i][j]);
    fclose(fp);

    // 2. Stage 1: 2D-FFT on every sheet (XY planes) 
    for (int k = 0; k < N; k++) {
        fft2D(real[k], imag[k], N);
    }

     
    float *tRealBlock = (float *)calloc((size_t)N * N * N, sizeof(float));
    float *tImagBlock = (float *)calloc((size_t)N * N * N, sizeof(float));
    float ***tReal = mapVolume(tRealBlock, N);
    float ***tImag = mapVolume(tImagBlock, N);
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            for (int z = 0; z < N; z++) {
                tReal[z][y][x] = real[x][y][z];   //Transposed[z][y][x] = Original[x][y][z] 
                tImag[z][y][x] = imag[x][y][z];
            }
        }
    }

    
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            fft1D(tReal[z][y], tImag[z][y], N);
        }
    }

    // Print the magnitude of the slice z = 0
    printf("Magnitude of 3D-FFT at z = 0:\n");
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            float mag = sqrt(tReal[0][y][x] * tReal[0][y][x] + tImag[0][y][x] * tImag[0][y][x]);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

    // 6. Free everything 
    freeMap(real, N);
    freeMap(imag, N);
    freeMap(tReal, N);
    freeMap(tImag, N);
    free(realBlock);
    free(imagBlock);
    free(tRealBlock);
    free(tImagBlock);
    return 0;
}
