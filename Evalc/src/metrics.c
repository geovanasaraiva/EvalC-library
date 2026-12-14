
#include "evalc.h"

double accuracy(struct confusion_matrix c) {

    double total = (double)c.tp + c.tn + c.fp + c.fn;

    if (total == 0.0) {
        return 0.0;
    }

    return ((double)c.tp + c.tn) / total;
}

double precision(struct confusion_matrix c) {

    double total_positive = (double)c.tp + c.fp;

    if (total_positive == 0.0) {
        return 0.0;
    }

    return (double)c.tp / total_positive;
}

double recall(struct confusion_matrix c) {

    double total_real_positive = (double)c.tp + c.fn;

    if (total_real_positive == 0.0) {
        return 0.0;
    }

    return (double)c.tp / total_real_positive;
}

double f1_score(struct confusion_matrix c) {

    double p = precision(c);
    double r = recall(c);

    if (p + r == 0.0) {
        return 0.0;
    }

    return (2.0 * p * r) / (p + r);
}
