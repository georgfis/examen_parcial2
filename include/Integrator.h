#ifndef INTEGRATOR_H
#define INTEGRATOR_H

#include "MotorCargoSystem.h"

/**
 * @brief Integrador Velocity-Verlet para dinámica molecular
 * 
 * Algoritmo:
 * 1. x(t + dt) = x(t) + v(t)*dt + 0.5*a(t)*dt²
 * 2. Calcular a(t + dt) usando x(t + dt)
 * 3. v(t + dt) = v(t) + 0.5*[a(t) + a(t + dt)]*dt
 * 
 * Este esquema es simpléctico y conserva el volumen en espacio de fase
 */
class VelocityVerlet {
private:
    double dt;  // Paso de tiempo
    
public:
    /**
     * @brief Constructor
     * @param timestep Paso de tiempo dt
     */
    VelocityVerlet(double timestep);
    
    /**
     * @brief Realiza un paso de integración
     * @param system Sistema motor-cargo a integrar
     * @param time Tiempo actual de la simulación
     */
    void step(MotorCargoSystem& system, double time);
    
    // Getter
    double getTimestep() const { return dt; }
};

#endif // INTEGRATOR_H