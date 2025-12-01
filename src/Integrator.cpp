#include "Integrator.h"

VelocityVerlet::VelocityVerlet(double timestep) : dt(timestep) {
}

void VelocityVerlet::step(MotorCargoSystem& system, double time) {
    // Obtener referencias a las partículas
    Particle& motor = system.getMotor();
    Particle& cargo = system.getCargo();
    
    // Guardar aceleraciones actuales
    double a_motor_old = motor.getA();
    double a_cargo_old = cargo.getA();
    
    // Paso 1: Actualizar posiciones
    // x(t + dt) = x(t) + v(t)*dt + 0.5*a(t)*dt²
    double x_motor_new = motor.getX() + motor.getV() * dt + 0.5 * a_motor_old * dt * dt;
    double x_cargo_new = cargo.getX() + cargo.getV() * dt + 0.5 * a_cargo_old * dt * dt;
    
    motor.setX(x_motor_new);
    cargo.setX(x_cargo_new);
    
    // Paso 2: Calcular nuevas aceleraciones con las posiciones actualizadas
    double F_motor, F_cargo;
    system.computeForces(F_motor, F_cargo, time + dt);
    motor.updateAcceleration(F_motor);
    cargo.updateAcceleration(F_cargo);
    
    double a_motor_new = motor.getA();
    double a_cargo_new = cargo.getA();
    
    // Paso 3: Actualizar velocidades
    // v(t + dt) = v(t) + 0.5*[a(t) + a(t + dt)]*dt
    double v_motor_new = motor.getV() + 0.5 * (a_motor_old + a_motor_new) * dt;
    double v_cargo_new = cargo.getV() + 0.5 * (a_cargo_old + a_cargo_new) * dt;
    
    motor.setV(v_motor_new);
    cargo.setV(v_cargo_new);
}