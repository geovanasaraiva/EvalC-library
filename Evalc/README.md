# EvalC-library

EvalC é uma biblioteca desenvolvida em linguagem C para avaliação de modelos de aprendizado de máquina, com foco inicial em problemas de classificação.

O projeto busca disponibilizar funções simples e reutilizáveis para calcular métricas de avaliação e analisar aspectos internos do funcionamento de modelos, facilitando a integração dessas análises em aplicações desenvolvidas em C.

Funcionalidades

#1. Métricas de classificação

A biblioteca disponibiliza funções para calcular métricas a partir de uma matriz de confusão:

Accuracy (Acurácia): proporção de previsões corretas em relação ao total de exemplos.

Precision (Precisão): proporção de previsões positivas corretas entre todas as previsões positivas.

Recall (Revocação): proporção de exemplos positivos corretamente identificados.

F1-score: média harmônica entre precisão e revocação.

#2. Matriz de confusão

A EvalC permite construir e visualizar uma matriz de confusão, considerando:

True Positive (TP);

True Negative (TN);

False Positive (FP);

False Negative (FN).

A matriz permite observar os acertos e erros do modelo durante a classificação.

#3. Análise interna

Além das métricas tradicionais, o projeto também contempla funções para analisar aspectos internos do modelo:

Estatísticas de ativação: cálculo de média, mínimo, máximo e desvio-padrão das ativações.

Frequência de ativação: proporção de valores que ultrapassam determinado limiar.

Contribuição dos pesos: cálculo da contribuição individual de cada peso em relação à entrada.

Margem de decisão: distância entre o valor de saída do modelo e o limiar de classificação.
