
#include <stdio.h>

#include "evalc.h"
#include "neuron.h"

int main(void) {

    /*input values*/
    double inputs[4][2] = {
        {0, 0},
        {0, 1},
        {1, 0},
        {1, 1}
    };

    /*weights aand bias values*/
    double weights[] = {2.0, 2.0};
    double bias = -3.0;

    /*true values that neuron should predict*/
    int y_true[] = {0, 0, 0, 1};

    /*scores and theshold values*/
    double scores[4];
    double threshold = 0.5;

    /*loop through the input values and make predictions*/
    for (unsigned int i = 0; i < 4; i++) {

        struct neuron n = {
            .weights = weights,
            .inputs = inputs[i],
            .n = 2,
            .bias = bias
        };

        scores[i] = neuron_prediction(&n);

        printf("Example %u | Score: %.4f | Prediction: %d\n",
               i + 1,
               scores[i],
               classify(scores[i], threshold));
    }

    /*Initialize confusion matrix*/
    struct confusion_matrix cm;

    struct confusion_matrix_scores args = {
        .c = &cm,
        .y_true = y_true,
        .scores = scores,
        .n = 4,
        .threshold = threshold
    };

    if (!confusion_matrix_scores(&args)) {
        printf("Error calculating confusion matrix.\n");
        return 1;
    }

    /*print results*/
    print_confusion_matrix(cm);

    printf("\nClassification Metrics\n");

    printf("Accuracy:  %.2f%%\n", accuracy(cm) * 100.0);
    printf("Precision: %.2f%%\n", precision(cm) * 100.0);
    printf("Recall:    %.2f%%\n", recall(cm) * 100.0);
    printf("F1-score:  %.2f%%\n", f1_score(cm) * 100.0);

    return 0;
}
