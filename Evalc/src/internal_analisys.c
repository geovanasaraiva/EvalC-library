
#include <stddef.h>
#include <math.h>

#include "evalc_internal.h"

/*Analyze neuron activations with Welford algorithm*/
int analyze_activations(struct activation *act) {

    if (act == NULL || act->activations == NULL ||
        act->stats == NULL || act->n == 0 ||
        !isfinite(act->threshold)) {
        return 0;
    }

    double mean = 0.0;
    double m2 = 0.0;

    double min = act->activations[0];
    double max = act->activations[0];

    unsigned int active_count = 0;

    for (unsigned int i = 0; i < act->n; i++) {

        double value = act->activations[i];

        if (!isfinite(value)) {
            return 0;
        }

        if (value < min) {
            min = value;
        }

        if (value > max) {
            max = value;
        }

        if (value > act->threshold) {
            active_count++;
        }

        double delta = value - mean;
        mean += delta / (double)(i + 1);

        double delta2 = value - mean;
        m2 += delta * delta2;

        if (!isfinite(mean) || !isfinite(m2)) {
            return 0;
        }
    }

    double variance = m2 / act->n;

    if (!isfinite(variance) || variance < 0.0) {
        return 0;
    }

    double stddev = sqrt(variance);

    if (!isfinite(stddev)) {
        return 0;
    }

    act->stats->mean = mean;
    act->stats->min = min;
    act->stats->max = max;
    act->stats->stddev = stddev;
    act->stats->active_count = active_count;
    act->stats->activation_frequency =
        (double)active_count / act->n;

    return 1;
}

/*Calculate weight contributions*/
int calculate_weight_contributions(struct weights *w) {

    if (w == NULL || w->inputs == NULL ||
        w->weights == NULL || w->contributions == NULL ||
        w->n == 0) {
        return 0;
    }

    for (unsigned int i = 0; i < w->n; i++) {

        if (!isfinite(w->inputs[i]) ||
            !isfinite(w->weights[i])) {
            return 0;
        }

        double contribution = w->inputs[i] * w->weights[i];

        if (!isfinite(contribution)) {
            return 0;
        }
    }

    for (unsigned int i = 0; i < w->n; i++) {
        w->contributions[i] = w->inputs[i] * w->weights[i];
    }

    return 1;
}

/*Calculate decision margin*/
double decision_margin(double score, double threshold) {
    return fabs(score - threshold);
}

