#include "Potential.h"

AsymmetricRatchet::AsymmetricRatchet(double amplitude1, double amplitude2,
                                      double period, double phase)
    : A(amplitude1), B(amplitude2), L(period), phi(phase) {
}

double AsymmetricRatchet::evaluate(double x) const {
    // U(x) = A * sin(2πx/L) + B * sin(4πx/L + φ)
    double k1 = TWO_PI / L;
    double k2 = 2.0 * k1;
    
    return A * std::sin(k1 * x) + B * std::sin(k2 * x + phi);
}

double AsymmetricRatchet::force(double x) const {
    // F(x) = -dU/dx = -A * (2π/L) * cos(2πx/L) 
    //                 -B * (4π/L) * cos(4πx/L + φ)
    double k1 = TWO_PI / L;
    double k2 = 2.0 * k1;
    
    return -A * k1 * std::cos(k1 * x) - B * k2 * std::cos(k2 * x + phi);
}