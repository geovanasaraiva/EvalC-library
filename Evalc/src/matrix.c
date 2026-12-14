
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "evalc.h"

/*Comparing true and predicted labels to fill the confusion matrix*/
int construct_confusion_matrix(struct construct_matrix *args) {

    if (args == NULL || args->c == NULL ||
        args->y_true == NULL || args->y_pred == NULL ||
        args->n == 0) {
        return 0;
    }

    for (unsigned int i = 0; i < args->n; i++) {
        if ((args->y_true[i] != 0 && args->y_true[i] != 1) ||
            (args->y_pred[i] != 0 && args->y_pred[i] != 1)) {
            return 0;
        }
    }

    args->c->tp = 0;
    args->c->tn = 0;
    args->c->fp = 0;
    args->c->fn = 0;

    for (unsigned int i = 0; i < args->n; i++) {

        if (args->y_true[i] == 1 && args->y_pred[i] == 1) {
            args->c->tp++;
        }
        else if (args->y_true[i] == 0 && args->y_pred[i] == 1) {
            args->c->fp++;
        }
        else if (args->y_true[i] == 1 && args->y_pred[i] == 0) {
            args->c->fn++;
        }
        else {
            args->c->tn++;
        }
    }

    return 1;
}

/*construct a confusion matrix from the scores*/
int confusion_matrix_scores(struct confusion_matrix_scores *args) {

    if (args == NULL || args->c == NULL ||
        args->scores == NULL || args->y_true == NULL ||
        args->n == 0) {
        return 0;
    }

    if (!isfinite(args->threshold) ||
        args->threshold < 0.0 || args->threshold > 1.0) {
        return 0;
    }

    int *y_pred = malloc(args->n * sizeof(int));

    if (y_pred == NULL) {
        return 0;
    }

    for (unsigned int i = 0; i < args->n; i++) {

        if (!isfinite(args->scores[i])) {
            free(y_pred);
            return 0;
        }

        if (args->scores[i] >= args->threshold) {
            y_pred[i] = 1;
        }
        else {
            y_pred[i] = 0;
        }
    }

    struct construct_matrix matrix_args = {
        .c = args->c,
        .y_true = args->y_true,
        .y_pred = y_pred,
        .n = args->n
    };

    int result = construct_confusion_matrix(&matrix_args);

    free(y_pred);

    return result;
}

/*Print confusion matrix*/
void print_confusion_matrix(struct confusion_matrix c) {
    printf("\n");
    printf("             CONFUSION MATRIX\n\n");

    printf("                  Predicted\n");
    printf("               Positive  Negative\n");

    printf("Actual Positive  %8u  %8u\n", c.tp, c.fn);
    printf("       Negative  %8u  %8u\n", c.fp, c.tn);

    printf("\n");
}

