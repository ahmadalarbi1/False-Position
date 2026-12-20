#include <stdio.h>
#include <math.h>
#include "tinyexpr.h"

int main(){
    double a;
    double fa;
    double b;
    double fb;
    double c;
    double fc;
    double c_old;
    int no_root = 0;

    printf("please enter initial points smaller then larger: \nPoint 1: ");
    scanf("%lf", &a);
    printf("Point 2: ");
    scanf("%lf", &b);
    /*for clearing to use fgets properly*/
    int t;
    while ((t = getchar()) != '\n' && t != EOF);

    /*error variable 0 no error, 4 error occured*/
    int err;
    char func[50];
    /*taking the function from the user*/
    printf("enter a function of x: ");
    fgets(func,sizeof(func), stdin);

    /*stopping condition*/
    int sc;
    int sc_iterations;
    double sc_error_percentage;
    double sc_abs_error;
    int sc_error = 1;
    while (sc_error==1){
    printf("Stopping condition:\nNumber of iterations: 1\nError percentage: 2\nAbsolute Error: 3\nPlease choose one: ");
    scanf("%d", &sc);
    if(sc == 1 || sc == 2 || sc == 3){
        sc_error = 0;
    }
    }
    if (sc==1){
        printf("Enter number of iterations: ");
        scanf("%d", &sc_iterations);
    }
    else if (sc==2){
        printf("Enter error percentage (without %%): ");
        scanf("%lf", &sc_error_percentage);
    }
    else if(sc==3){
        printf("Enter absolute error : ");
        scanf("%lf", &sc_abs_error);
    }

    int sc_achieved = 0;
    int no_iterations = 0;
    double x;
    te_variable vars[] = {{"x", &x}};
    te_expr *expr = te_compile(func, vars, 1, &err);

    /*main program loop*/
    while (sc_achieved==0){
    //evaluating f(a)
    
    x = a;
    fa = te_eval(expr);
    //evaluating f(b)

    x = b;
    fb = te_eval(expr);

    if(fa == 0){
        printf("root found at x  =%lf with f(x) = %lf after %d iterations",a,fa,1);
        no_root = 1;
        break;
    }

    if(fb == 0){
        printf("root found at x  =%lf with f(x) = %lf after %d iterations",b,fb,1);
        no_root = 1;
        break;
    }

    if(fa * fb> 0){
    printf("error function doesn't have root in interval");
    no_root = 1;
    break;
    }

    //evaluating c and fc
    c = b - ((fb*(b-a)) / (fb-fa));
    x = c;
    fc = te_eval(expr);

    if(fc*fb<0){
        a=c;
        fa = fc;
    }
    else{
        b=c;
        fb = fc;
    }
    no_iterations += 1;
    if (sc==1){
        if (no_iterations>= sc_iterations){
            sc_achieved = 1;
        }
    }
    else if(sc==2 && no_iterations>1){
        if(sc_error_percentage>=(fabs((c-c_old)/c))*100)
        sc_achieved = 1;
    }
    else if(sc==3 && no_iterations>1){
        if(sc_abs_error>=fabs(c-c_old))
        sc_achieved = 1;
    }
    c_old = c;
    }

    if (no_root==0){
    printf("root found at x  =%lf with f(x) = %lf after %d iterations", c, fc, no_iterations);
    }
    te_free(expr);
    return 0;

}