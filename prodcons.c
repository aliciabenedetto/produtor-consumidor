/*
 * Produtor x Consumidor com pthreads
 * Aluna: Alicia Benedetto Lima
 *
 * Fontes de consulta/inspiração:
 *  - Tanenbaum, Sistemas Operacionais Modernos, seção 2.3
 *  - Downey, The Little Book of Semaphores
 *  - man pages do pthreads (pthread_create, sem_init, pthread_mutex_lock...)
 *
 * Dados de teste: gerados pelo próprio programa (cada produtor gera
 * ITENS números únicos), sem arquivo de entrada.
 *
 * Uso: ./prodcons P C T
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <stdint.h>

#define ITENS 10000 // itens que cada produtor gera

int *buf, T, in, out, *contagem;
sem_t vazias, cheias;
pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

void poe(int x) {
    sem_wait(&vazias);
    pthread_mutex_lock(&mtx);
    buf[in] = x; in = (in + 1) % T;
    pthread_mutex_unlock(&mtx);
    sem_post(&cheias);
}

void *produtor(void *arg) {
    intptr_t id = (intptr_t)arg;
    for (int i = 0; i < ITENS; i++)
        poe(id * ITENS + i); // cada item tem um valor único
    return NULL;
}

void *consumidor(void *arg) {
    for (;;) {
        sem_wait(&cheias);
        pthread_mutex_lock(&mtx);
        int x = buf[out]; out = (out + 1) % T;
        if (x >= 0) contagem[x]++; // marca que esse item foi consumido
        pthread_mutex_unlock(&mtx);
        sem_post(&vazias);
        if (x < 0) return NULL; // -1 = acabou
    }
}

int main(int argc, char **argv) {
    if (argc != 4) { printf("uso: %s P C T\n", argv[0]); return 1; }
    int P = atoi(argv[1]), C = atoi(argv[2]);
    T = atoi(argv[3]);
    buf = malloc(T * sizeof(int));
    contagem = calloc((size_t)P * ITENS, sizeof(int));
    pthread_t th[P + C];
    sem_init(&vazias, 0, T);
    sem_init(&cheias, 0, 0);

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (intptr_t i = 0; i < P; i++) pthread_create(&th[i], NULL, produtor, (void *)i);
    for (int i = 0; i < C; i++) pthread_create(&th[P + i], NULL, consumidor, NULL);
    for (int i = 0; i < P; i++) pthread_join(th[i], NULL);
    for (int i = 0; i < C; i++) poe(-1); // um -1 pra cada consumidor parar
    for (int i = 0; i < C; i++) pthread_join(th[P + i], NULL);
    clock_gettime(CLOCK_MONOTONIC, &t1);

    // confere se cada item foi consumido exatamente uma vez
    int erros = 0;
    for (int i = 0; i < P * ITENS; i++) erros += contagem[i] != 1;
    double ms = (t1.tv_sec - t0.tv_sec) * 1e3 + (t1.tv_nsec - t0.tv_nsec) / 1e6;
    printf("P=%2d C=%2d T=%2d | itens=%d | %s | tempo=%.2f ms\n", P, C, T,
           P * ITENS, erros ? "ERRO" : "OK", ms);
    return erros != 0;
}
