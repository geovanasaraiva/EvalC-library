#include<math.h>
#include<stdio.h>

#include "neuron.h"

/*sigmoid function*/
double sigmoid(double x) {
    return 1 / (1 + exp(-x));
}

/*classify function delimited by threshold*/
int classify(double score, double threshold){
    if(score>threshold){
        return 1;
    } else {
        return 0;
    }
}

/*neuron prediction function*/
double neuron_prediction(const struct neuron *n) {
    double sum = n->bias;
    for (unsigned int i = 0; i < n->n; i++) {
    sum += n->weights[i] * n->inputs[i];
}
    return sigmoid(sum);
}
