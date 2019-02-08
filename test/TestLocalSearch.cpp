#include "tools/localsearch.h"
#include "tools/vector2D.h"

#include <iostream>
using namespace std;


// (𝑥 − 2)^2  ==> 𝑥* = 2
double testfunc(Vector2D x, Vector2D* grad = NULL)
{
    double y = pow(x.x() -2, 2);
    cout << "f(" << x.x() << ") = " << y << endl;
    if(grad)
    {
        double g = 2 * pow((x.x()-2), 1);
        cout << "grad(" << x.x() << ") = " << g << endl;
        grad->set(g, 0);
    }
    return y;
}

double f(Vector2D x)
{
    return testfunc(x, NULL);
}

int main(int argc, char *argv[])
{
    Vector2D x0(0, 0);
    Vector2D g;

    int N_ITR = 5;
    for (int i=0; i<N_ITR; i++) {
        testfunc(x0, &g);
        double alfa = LocalSearch::backtr(x0, -g, f, 10, 1e-4, 0.5);
        x0 = x0 - alfa * g;
    }
    cout << "********** Result ***************\n" ;
    f(x0);
}
