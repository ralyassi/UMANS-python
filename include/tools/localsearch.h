#ifndef LOCALSEARCH_H
#define LOCALSEARCH_H

#include "vector2D.h"

class LocalSearch
{
public:
    LocalSearch() {}
    static double backtr(Vector2D& x0, Vector2D grad, double (*F)(Vector2D), double alpha_0=1, double gamma=1e-4, double delta=0.5, double rhok=1e-8);
};

#endif // LOCALSEARCH_H
