#ifndef NEURON_H
#define NEURON_H

/* Structure of the neuron */
struct neuron {
    const double *weights;
    const double *inputs;
    unsigned int n;
    double bias;
};

/* Basic functions for a neuron operation */
double sigmoid(double x);
int classify(double score, double threshold);
double neuron_prediction(const struct neuron *n);

#endif