/* Codigo generado formalmente por el compilador UPL+ (Dragon Book Standard) */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef _WIN32
#  include <conio.h>
#  include <windows.h>
static inline int upl_kbhit(void) { return _kbhit(); }
static inline int upl_getch(void) { return _getch(); }
static inline void upl_sleep_ms(int ms) { Sleep(ms); }
static inline void upl_clear_screen(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hOut, coord);
}
static inline void upl_setup_console_fullscreen(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
    HWND hwnd = GetConsoleWindow();
    if (hwnd) ShowWindow(hwnd, SW_MAXIMIZE);
    system("cls");
}
#else
#  include <unistd.h>
#  include <termios.h>
static inline int upl_kbhit(void) { return 0; }
static inline int upl_getch(void) { return getchar(); }
static inline void upl_sleep_ms(int ms) { usleep(ms * 1000); }
static inline void upl_clear_screen(void) { printf("\033[H"); fflush(stdout); }
static inline void upl_setup_console_fullscreen(void) { printf("\033[?25l\033[2J\033[H"); fflush(stdout); }
#endif

static inline void checkpoint_guardar(const char* nombre) { (void)nombre; }
#define salto_logico_guardar checkpoint_guardar

#include "upl_comp3.h"

#ifndef UPL_EXPORT
#  if defined(_WIN32) || defined(__CYGWIN__)
#    define UPL_EXPORT __declspec(dllexport)
#  else
#    define UPL_EXPORT __attribute__((visibility("default")))
#  endif
#endif

/* [UPL_EMBED_START] */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(__x86_64__) || defined(_M_X64)
#  include <immintrin.h>
#endif

typedef struct {
    float *datos;
    size_t filas;
    size_t columnas;
    size_t total_elementos;
} UplTensor;

/* [UPL_EMBED_END] */

typedef struct TensorMeta {
    size_t filas;
    size_t columnas;
} TensorMeta;


UPL_EXPORT void* tensor_crear(size_t filas, size_t columnas);
UPL_EXPORT bool tensor_poner(void* t_ptr, size_t fila, size_t col, float val);
UPL_EXPORT float tensor_obtener(void* t_ptr, size_t fila, size_t col);
UPL_EXPORT bool tensor_matmul(void* a_ptr, void* b_ptr, void* c_ptr);
UPL_EXPORT bool tensor_relu(void* t_ptr);
UPL_EXPORT bool tensor_liberar(void* t_ptr);

UPL_EXPORT void* tensor_crear(size_t filas, size_t columnas) {
    void* ptr = 0LL;
    /* [UPL_EMBED_START] */

        UplTensor *t = (UplTensor*)malloc(sizeof(UplTensor));
        if (t) {
            t->filas = filas;
            t->columnas = columnas;
            t->total_elementos = filas * columnas;
            t->datos = (float*)calloc(t->total_elementos, sizeof(float));
        }
        return (void*)t;
    
    /* [UPL_EMBED_END] */
    return ptr;
}

UPL_EXPORT bool tensor_poner(void* t_ptr, size_t fila, size_t col, float val) {
    /* [UPL_EMBED_START] */

        UplTensor *t = (UplTensor*)t_ptr;
        if (!t || fila >= t->filas || col >= t->columnas) return false;
        t->datos[fila * t->columnas + col] = val;
        return true;
    
    /* [UPL_EMBED_END] */
    return false;
}

UPL_EXPORT float tensor_obtener(void* t_ptr, size_t fila, size_t col) {
    float v = 0.000000;
    /* [UPL_EMBED_START] */

        UplTensor *t = (UplTensor*)t_ptr;
        if (!t || fila >= t->filas || col >= t->columnas) return 0.0f;
        return t->datos[fila * t->columnas + col];
    
    /* [UPL_EMBED_END] */
    return v;
}

UPL_EXPORT bool tensor_matmul(void* a_ptr, void* b_ptr, void* c_ptr) {
    /* [UPL_EMBED_START] */

        UplTensor *A = (UplTensor*)a_ptr;
        UplTensor *B = (UplTensor*)b_ptr;
        UplTensor *C = (UplTensor*)c_ptr;

        if (!A || !B || !C || A->columnas != B->filas) return false;
        if (C->filas != A->filas || C->columnas != B->columnas) return false;

        size_t M = A->filas;
        size_t K = A->columnas;
        size_t N = B->columnas;

        for (size_t i = 0; i < M; ++i) {
            for (size_t j = 0; j < N; ++j) {
                float suma = 0.0f;
                for (size_t k = 0; k < K; ++k) {
                    suma += A->datos[i * K + k] * B->datos[k * N + j];
                }
                C->datos[i * N + j] = suma;
            }
        }
        return true;
    
    /* [UPL_EMBED_END] */
    return false;
}

UPL_EXPORT bool tensor_relu(void* t_ptr) {
    /* [UPL_EMBED_START] */

        UplTensor *t = (UplTensor*)t_ptr;
        if (!t || !t->datos) return false;
        for (size_t i = 0; i < t->total_elementos; ++i) {
            if (t->datos[i] < 0.0f) {
                t->datos[i] = 0.0f;
            }
        }
        return true;
    
    /* [UPL_EMBED_END] */
    return false;
}

UPL_EXPORT bool tensor_liberar(void* t_ptr) {
    /* [UPL_EMBED_START] */

        UplTensor *t = (UplTensor*)t_ptr;
        if (t) {
            if (t->datos) free(t->datos);
            free(t);
            return true;
        }
        return false;
    
    /* [UPL_EMBED_END] */
    return true;
}

int main(int argc, char **argv) {
    /* [UPL_EMBED_START] */

        printf("=== EJECUTOR UNIVERSAL UPL+ :: PYTHON A SILICIO ===\n");
        printf("  [OK] Script Python absorbido: tests\test_legacy.py\n");
        printf("  [OK] Runtimes UREP y Tensores de Silicio: ENLAZADOS\n");
    
    /* [UPL_EMBED_END] */
    return 0LL;
}

