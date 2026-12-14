#ifndef EVALC_H
#define EVALC_H

/* Structure of confusion matrix */
struct confusion_matrix {
    unsigned int tp;
    unsigned int tn;
    unsigned int fp;
    unsigned int fn;
};

struct construct_matrix {
    struct confusion_matrix *c;
    const int *y_true;
    const int *y_pred;
    unsigned int n;
};

struct confusion_matrix_scores {
    struct confusion_matrix *c;
    const int *y_true;
    const double *scores;
    unsigned int n;
    double threshold;
};

/* Calculate metrics from confusion matrix */
double accuracy(struct confusion_matrix c);
double precision(struct confusion_matrix c);

double recall(struct confusion_matrix c);
double f1_score(struct confusion_matrix c);

/* Construct and print confusion matrix */  
int construct_confusion_matrix(struct construct_matrix *args);
int confusion_matrix_scores(struct confusion_matrix_scores *args);
void print_confusion_matrix(struct confusion_matrix c);

#endif