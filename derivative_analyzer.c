#include <stdio.h>
#include <math.h>
//func_ptr is a pointer to a function that takes a double as an argument and returns a double.
typedef double (*func_ptr)(double);

// Function definitions and their derivatives
double fx1(double x) {
    return x * x;
}
double d_fx1(double x) {
    return 2 * x;
}

double fx2(double x) {
    return sin(x);
}
double d_fx2(double x) {
    return cos(x);
}

double fx3(double x) {
    return exp(x);
}
double d_fx3(double x) {
    return exp(x);
}

double fx4(double x) {
    return 1.0 / (1 + x * x);
}
double d_fx4(double x) {
    return -2 * x / pow(1 + x * x, 2);
}

/* Derivative approximation methods
a pointer to a function — meaning it takes a function as its argument!
Specifically, f is a function that takes a double and returns a double*/

double forward_diff(func_ptr f, double x, double h) {
    return (f(x + h) - f(x)) / h;
}
double backward_diff(func_ptr f, double x, double h) {
    return (f(x) - f(x - h)) / h;
}
double central_diff(func_ptr f, double x, double h) {
    return (f(x + h) - f(x - h)) / (2 * h);
}

typedef struct {
    char name[30];
    double approx;
    double error;
} MethodResult;


// Sort by error using selection sort

void selection_sort(MethodResult arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].error < arr[min_index].error) {
                min_index = j;
            }
        }
        if (min_index != i) {
            MethodResult temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}

int main() {
    int choice;
    double x, h;
    func_ptr f, df;


    while (1) {
        // Display menu
        printf("\nChoose the function to take the derivative of :\n");
        printf("1. f(x) = x^2\n");
        printf("2. f(x) = sin(x)\n");
        printf("3. f(x) = e^x\n");
        printf("4. f(x) = 1 / (1 + x^2)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the program.\n");
            break;
        }


    switch (choice) {
        case 1:
            f = fx1;
            df = d_fx1;
            break;
        case 2:
            f = fx2;
            df = d_fx2;
            break;
        case 3:
            f = fx3;
            df = d_fx3;
            break;
        case 4:
            f = fx4;
            df = d_fx4;
            break;
        default:
            printf("Invalid choice!\n");
            return 1;
    }

    // Input for x and h
    printf("Enter the x value: ");
    scanf("%lf", &x);

    // Ensure valid h value
    while (1) {
    printf("Enter a positive h step (recommended: 0.0001 to 0.1): ");
    scanf("%lf", &h);

    if (h <= 0) {
        printf("Error: h must be a positive number.\n");
    }
    else if (h > 1){
        printf("Warning: h is too large, it may reduce approximation accuracy.\n");
        printf("Please enter a smaller value for h.\n");
        continue;
    }
    else {
        break; // h value is valid, exit loop
    }
}



    double exact = df(x);

    MethodResult methods[3] = {
        {"Forward Difference", forward_diff(f, x, h), 0},
        {"Backward Difference", backward_diff(f, x, h), 0},
        {"Central Difference", central_diff(f, x, h), 0}
    };

    // Calculate errors
    for (int i = 0; i < 3; i++) {
        methods[i].error = fabs(methods[i].approx - exact);
    }

    // Sort methods by error
    selection_sort(methods, 3);

    // Display results
    printf("Exact derivative: %.10f\n\n", exact);
    printf("Closest results:\n");
    for (int i = 0; i < 3; i++) {
        printf("%d. %s --> approximately: %.10f | ERROR: %.10f\n",
               i + 1, methods[i].name, methods[i].approx, methods[i].error);
    }
    }
    return 0;
}
