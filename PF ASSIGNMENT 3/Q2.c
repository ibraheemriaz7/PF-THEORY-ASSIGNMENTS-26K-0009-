/*ASSIGNMENT 3 QUESTION 2
 * Name:    Ibraheem Riaz
 * Roll No: 26K-0009
 * Class:   BAI 1A */



#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    float *data;      /* one long block of n*n*n values */
    float ***sheet;   /* sheet[z][y] points to row y of sheet z inside data */
} Volume;

void die(const char *msg) {
    printf("%s\n", msg);
    exit(1);
}

Volume makeVolume(int n) {
    Volume v;
    v.data = (float *)calloc((size_t)n * n * n, sizeof(float));
    v.sheet = (float ***)malloc(n * sizeof(float **));
    if (v.data == NULL || v.sheet == NULL)
        die("Not enough memory");

    for (int z = 0; z < n; z++) {
        v.sheet[z] = (float **)malloc(n * sizeof(float *));
        if (v.sheet[z] == NULL)
            die("Not enough memory");
        for (int y = 0; y < n; y++)
            v.sheet[z][y] = &v.data[((size_t)z * n + y) * n];
    }
    return v;
}

void freeVolume(Volume v, int n) {
    for (int z = 0; z < n; z++)
        free(v.sheet[z]);
    free(v.sheet);
    free(v.data);
}

void fft1D(float *real, float *imag, int n) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j) {
            float t = real[i]; real[i] = real[j]; real[j] = t;
            t = imag[i]; imag[i] = imag[j]; imag[j] = t;
        }
    }

    for (int len = 2; len <= n; len <<= 1) {
        double angle = -2.0 * PI / len;
        for (int start = 0; start < n; start += len) {
            for (int k = 0; k < len / 2; k++) {
                double wr = cos(angle * k);
                double wi = sin(angle * k);
                int a = start + k;
                int b = start + k + len / 2;

                double tr = real[b] * wr - imag[b] * wi;
                double ti = real[b] * wi + imag[b] * wr;

                real[b] = (float)(real[a] - tr);
                imag[b] = (float)(imag[a] - ti);
                real[a] = (float)(real[a] + tr);
                imag[a] = (float)(imag[a] + ti);
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int n) {
    for (int i = 0; i < n; i++)
        fft1D(real_sheet[i], imag_sheet[i], n);

    float *colRe = (float *)malloc(n * sizeof(float));
    float *colIm = (float *)malloc(n * sizeof(float));
    if (colRe == NULL || colIm == NULL)
        die("Not enough memory");

    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            colRe[y] = real_sheet[y][x];
            colIm[y] = imag_sheet[y][x];
        }
        fft1D(colRe, colIm, n);
        for (int y = 0; y < n; y++) {
            real_sheet[y][x] = colRe[y];
            imag_sheet[y][x] = colIm[y];
        }
    }

    free(colRe);
    free(colIm);
}

int main(int argc, char *argv[]) {
    const char *fileName = (argc > 1) ? argv[1] : "grid.txt";

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Error: could not open %s\n", fileName);
        return 1;
    }

    int n;
    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        printf("Error: invalid N in file\n");
        fclose(fp);
        return 1;
    }
    if ((n & (n - 1)) != 0) {
        printf("Error: N must be a power of 2 for this FFT\n");
        fclose(fp);
        return 1;
    }

    Volume re = makeVolume(n);
    Volume im = makeVolume(n);

    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                if (fscanf(fp, "%f", &re.sheet[z][y][x]) != 1) {
                    printf("Error: not enough values in file\n");
                    fclose(fp);
                    return 1;
                }
            }
        }
    }
    fclose(fp);

    for (int z = 0; z < n; z++)
        fft2D(re.sheet[z], im.sheet[z], n);

    Volume tRe = makeVolume(n);
    Volume tIm = makeVolume(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                tRe.sheet[i][j][k] = re.sheet[k][j][i];
                tIm.sheet[i][j][k] = im.sheet[k][j][i];
            }
        }
    }

    /* z is now the last index, so each z line is one row. Only a 1D FFT is
       needed here; a second fft2D would transform the y axis twice. */
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fft1D(tRe.sheet[i][j], tIm.sheet[i][j], n);

    printf("Magnitude of the spectrum at z = 0 (rows = y, columns = x):\n");
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float a = tRe.sheet[x][y][0];
            float b = tIm.sheet[x][y][0];
            printf("%9.3f ", sqrtf(a * a + b * b));
        }
        printf("\n");
    }

    freeVolume(re, n);
    freeVolume(im, n);
    freeVolume(tRe, n);
    freeVolume(tIm, n);
    return 0;
}
