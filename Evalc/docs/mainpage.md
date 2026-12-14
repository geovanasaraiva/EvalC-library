# EvalC {#mainpage}

Biblioteca em C para avaliar modelos de classificação binária e analisar ativações e pesos.

## Estrutura

| Caminho | Conteúdo |
|---|---|
| `include/evalc.h` | Matriz de confusão e métricas |
| `include/evalc_internal.h` | Análise interna |
| `include/neuron.h` | Neurônio de exemplo |
| `src/` | Núcleo da biblioteca |
| `examples/` | Programa de exemplo e neurônio |

## Compilação

Execute dentro da pasta `Evalc/`:

~~~sh
gcc -Wall -Wextra -Iinclude src/*.c examples/*.c -lm -o exemplo
./exemplo
~~~

Para gerar uma biblioteca estática:

~~~sh
gcc -Iinclude -c src/*.c
ar rcs libevalc.a matrix.o metrics.o internal_analisys.o
gcc -Iinclude meu_programa.c libevalc.a -lm -o meu_programa
~~~

## Uso: métricas

~~~c
int y_true[] = {1, 0, 1, 0};
double scores[] = {0.9, 0.2, 0.4, 0.7};
struct confusion_matrix cm;
struct confusion_matrix_scores args = {
    .c = &cm, .y_true = y_true, .scores = scores, .n = 4, .threshold = 0.5
};

if (confusion_matrix_scores(&args)) {
    print_confusion_matrix(cm);          /* TP=1 TN=1 FP=1 FN=1 */
    printf("F1: %.2f\n", f1_score(cm));  /* F1: 0.50 */
}
~~~

## Uso: análise de ativações

~~~c
double values[] = {1, 2, 3, 4};
struct activation_stats stats;
struct activation act = {
    .activations = values, .stats = &stats, .n = 4, .threshold = 2
};

if (analyze_activations(&act)) {
    /* mean = 2.5, stddev = 1.118..., activation_frequency = 0.5 */
}
~~~

## Convenções e limitações

- Funções que retornam `int` e constroem resultados usam 1 para sucesso e 0 para falha.
- As métricas retornam 0.0 quando o denominador é zero, o que não se distingue de um desempenho realmente nulo.
- Com score igual ao limiar, confusion_matrix_scores() prediz 1 e classify() retorna 0.
- confusion_matrix_scores() só aceita limiares em [0, 1], portanto não serve para scores fora dessa escala (como logits com limiar negativo).
