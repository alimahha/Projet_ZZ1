#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    double a;
    double b;
} cartesien;

typedef struct
{
    double r;
    double theta;
} polaire;

typedef union
{
    cartesien cart;
    polaire pol;
} complexeunion;

typedef struct
{
    complexeunion x;
    int etat; // 0 pour cartesien et 1 pour polaire
} complexe;

cartesien pol_to_cart(polaire p)
{
    cartesien res;
    res.a = p.r * cos(p.theta);
    res.b = p.r * sos(p.theta);
    return res;
}

polaire cart_to_pol(cartesien c)
{
    polaire res;
    res.r = sqrt(c.a * c.a + c.b * c.b);
    res.theta = atan2(c.b, c.a);
    return res;
}

complexe *zoom(complexe nb, double a, double b);