# Produtor x Consumidor (pthreads)

Aluna: Alicia Benedetto Lima

P produtores e C consumidores dividem um buffer circular de tamanho T. A sincronização usa os semáforos `vazias` e `cheias` e um mutex que protege o buffer.

## Como rodar

```sh
gcc -O2 -pthread -o prodcons prodcons.c
./prodcons P C T        # ex: ./prodcons 10 10 16
./experimentos.sh       # compila e roda os 6 casos
```

## Como funciona

- Cada produtor gera 10.000 itens com valor único (`id * ITENS + i`). Os dados saem do próprio programa, sem arquivo de entrada.
- Quando os produtores terminam, o `main` coloca um `-1` no buffer para cada consumidor parar.
- No final, o programa confere se cada item foi consumido exatamente uma vez (`OK`/`ERRO`) e mostra o tempo.

## Resultados

| T  | P  | C  | itens   | tempo (ms) |
|----|----|----|---------|------------|
| 1  | 10 | 10 | 100.000 | 836        |
| 1  | 20 | 10 | 200.000 | 1533       |
| 1  | 10 | 20 | 100.000 | 1033       |
| 16 | 10 | 10 | 100.000 | 209        |
| 16 | 20 | 10 | 200.000 | 501        |
| 16 | 10 | 20 | 100.000 | 255        |

Todos os casos deram `OK`. Com T = 16 tudo fica de 3 a 4 vezes mais rápido que com T = 1, porque com uma posição só as threads têm que se revezar a cada item. Colocar mais consumidores (C = 2P) não ajudou.

## Fontes

- Tanenbaum, *Sistemas Operacionais Modernos*, seção 2.3
- Downey, *The Little Book of Semaphores*
- man pages do pthreads
