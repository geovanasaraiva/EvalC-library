#ifndef EVALC_INTERNAL_H
#define EVALC_INTERNAL_H

/* Structures of weights and activation function */
struct weights {
    const double *inputs;
    const double *weights;
    double *contributions;
    unsigned int n;
};

struct activation_stats {
    double mean;
    double min;
    double max;
    double stddev;
    unsigned int active_count;
    double activation_frequency;
};

struct activation {
    const double *activations;
    struct activation_stats *stats;
    unsigned int n;
    double threshold;
};

/* Internal analysis functions */
int analyze_activations(struct activation *act);
int calculate_weight_contributions(struct weights *w);
double decision_margin(double score, double threshold);

#endif