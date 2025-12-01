#ifndef MOTORCARGOSYSTEM_H
#define MOTORCARGOSYSTEM_H

#include "Particle.h"
#include "Potential.h"

class MotorCargoSystem {
private:
    Particle motor;
    Particle cargo;
    Potential* potential;
    double springConstant;
    double loadForce;
    double flashPeriod;
    double dutyFraction;
    
    double potentialModulation(double time) const;
    
public:
    MotorCargoSystem(double m_motor, double m_cargo,
                     double x0_motor, double v0_motor,
                     double x0_cargo, double v0_cargo,
                     double gamma_motor, double gamma_cargo,
                     double k, double F_load, Potential* pot,
                     double flash_period = 0.0, double duty_frac = 0.5);
    
    void computeForces(double& F_motor, double& F_cargo, double time = 0.0);
    void updateAccelerations();
    double totalEnergy() const;
    double workDone() const;
    
    Particle& getMotor() { return motor; }
    Particle& getCargo() { return cargo; }
    const Particle& getMotor() const { return motor; }
    const Particle& getCargo() const { return cargo; }
    
    double getSpringConstant() const { return springConstant; }
    double getLoadForce() const { return loadForce; }
};

#endif
