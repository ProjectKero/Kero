#include <math.h>

/**
 * @note Match: 100%
 */
double fmod(double x, double y) {
    return __ieee754_fmod(x, y);
}
