#include "MotorCargoSystem.h"
#include <cmath>

MotorCargoSystem::MotorCargoSystem(double m_motor, double m_cargo,
                                   double x0_motor, double v0_motor,
                                   double x0_cargo, double v0_cargo,
                                   double gamma_motor, double gamma_cargo,
                                   double k, double F_load, Potential* pot,
                                   double flash_period, double duty_frac)
    : motor(m_motor, x0_motor, v0_motor, gamma_motor),
      cargo(m_cargo, x0_cargo, v0_cargo, gamma_cargo),
      potential(pot),
      springConstant(k),
      loadForce(F_load),
      flashPeriod(flash_period),
      dutyFraction(duty_frac) {
}

double MotorCargoSystem::potentialModulation(double time) const {
    // Si flashPeriod == 0, el potencial está siempre ON
    if (flashPeriod <= 0.0) {
        return 1.0;
    }
    
    // Calcular fase dentro del ciclo
    double phase = std::fmod(time, flashPeriod) / flashPeriod;
    
    // ON si estamos en la primera fracción del ciclo
    return (phase < dutyFraction) ? 1.0 : 0.0;
}

void MotorCargoSystem::computeForces(double& F_motor, double& F_cargo, double time) {
    // Posiciones actuales
    double x_m = motor.getX();
    double x_c = cargo.getX();
    
    // Fuerza del resorte: F_spring = -k * (extensión)
    double springForce = -springConstant * (x_m - x_c);
    
    // Modulación temporal del potencial (flashing ratchet)
    double sigma = potentialModulation(time);
    
    // Fuerza del potencial ratchet sobre el motor (modulada)
    double ratchetForce = sigma * potential->force(x_m);
    
    // Fuerza de fricción
    double frictionMotor = -motor.getGamma() * motor.getV();
    double frictionCargo = -cargo.getGamma() * cargo.getV();
    
    // Fuerza total sobre el motor
    F_motor = ratchetForce + springForce + frictionMotor;
    
    // Fuerza total sobre el cargo
    // El resorte jala al cargo: -springForce (tercera ley de Newton)
    F_cargo = -springForce - loadForce + frictionCargo;
}

void MotorCargoSystem::updateAccelerations() {
    double F_motor, F_cargo;
    computeForces(F_motor, F_cargo, 0.0);
    
    motor.updateAcceleration(F_motor);
    cargo.updateAcceleration(F_cargo);
}

double MotorCargoSystem::totalEnergy() const {
    // Energía cinética
    double K = motor.kineticEnergy() + cargo.kineticEnergy();
    
    // Energía potencial del motor (ratchet)
    double U_motor = potential->evaluate(motor.getX());
    
    // Energía potencial del resorte
    double dx = motor.getX() - cargo.getX();
    double U_spring = 0.5 * springConstant * dx * dx;
    
    // Energía potencial de la carga (trabajo contra F_load)
    double U_load = loadForce * cargo.getX();
    
    return K + U_motor + U_spring + U_load;
}

double MotorCargoSystem::workDone() const {
    // Trabajo realizado contra la fuerza de carga
    return loadForce * cargo.getX();
}