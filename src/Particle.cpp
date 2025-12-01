#include "Particle.h"

Particle::Particle(double m, double x0, double v0, double g)
    : mass(m), x(x0), v(v0), a(0.0), gamma(g) {
    // Inicialización completa en lista de inicialización
}

double Particle::kineticEnergy() const {
    return 0.5 * mass * v * v;
}

void Particle::updateAcceleration(double force) {
    // a = F/m (segunda ley de Newton)
    a = force / mass;
}