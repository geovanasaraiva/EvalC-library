# EvalC-library

**EvalC** is a library developed in the C programming language for evaluating machine learning models, initially focusing on classification problems.

The project aims to provide simple and reusable functions for calculating evaluation metrics and analyzing internal aspects of model behavior, making it easier to integrate these analyses into C applications.

## Features

### 1. Classification Metrics

The library provides functions for calculating metrics based on a confusion matrix:

- **Accuracy:** the proportion of correct predictions out of the total number of examples.
- **Precision:** the proportion of correctly predicted positive cases among all positive predictions.
- **Recall:** the proportion of actual positive cases correctly identified by the model.
- **F1-score:** the harmonic mean of precision and recall.

### 2. Confusion Matrix

EvalC allows users to construct and display a confusion matrix, considering:

- True Positive (TP);
- True Negative (TN);
- False Positive (FP);
- False Negative (FN).

The confusion matrix provides an overview of the model's correct and incorrect predictions during classification.

### 3. Internal Analysis

In addition to traditional evaluation metrics, the project also provides functions for analyzing internal aspects of model behavior:

- **Activation Statistics:** calculation of the mean, minimum, maximum, and standard deviation of activation values.
- **Activation Frequency:** proportion of activation values that exceed a given threshold.
- **Weight Contributions:** calculation of the individual contribution of each weight in relation to its corresponding input.
- **Decision Margin:** distance between the model's output score and the classification threshold.

Complete documentation: https://geovanasaraiva.github.io/EvalC-library/
