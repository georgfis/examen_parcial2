#include "Simulator.h"
#include <iostream>
#include <iomanip>
#include <cmath>

Simulator::Simulator(MotorCargoSystem* sys, VelocityVerlet* integ)
    : system(sys), integrator(integ), currentTime(0.0), stepCount(0) {
}

Simulator::~Simulator() {
    if (outputFile.is_open()) {
        outputFile.close();
    }
}

void Simulator::openOutputFile(const std::string& filename) {
    outputFile.open(filename);
    if (!outputFile.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << filename << std::endl;
        exit(1);
    }
    std::cout << "Archivo de salida abierto: " << filename << std::endl;
}

void Simulator::writeHeader() {
    outputFile << "# Motor-Cargo Simulation Data" << std::endl;
    outputFile << "# Columns: t, x_motor, v_motor, x_cargo, v_cargo, E_total, work" << std::endl;
    outputFile << std::scientific << std::setprecision(10);
}

void Simulator::writeState() {
    const Particle& motor = system->getMotor();
    const Particle& cargo = system->getCargo();
    
    double energy = system->totalEnergy();
    double work = system->workDone();
    
    outputFile << currentTime << " "
               << motor.getX() << " "
               << motor.getV() << " "
               << cargo.getX() << " "
               << cargo.getV() << " "
               << energy << " "
               << work << std::endl;
}

bool checkForNaN(double val, const std::string& name) {
    if (std::isnan(val) || std::isinf(val)) {
        std::cerr << "ERROR: " << name << " = " << val << " (NaN o Inf detectado)" << std::endl;
        return true;
    }
    return false;
}

void Simulator::run(double totalTime, int outputInterval) {
    double dt = integrator->getTimestep();
    int totalSteps = static_cast<int>(totalTime / dt);
    
    std::cout << "Iniciando simulación..." << std::endl;
    std::cout << "Tiempo total: " << totalTime << " s" << std::endl;
    std::cout << "Paso de tiempo: " << dt << " s" << std::endl;
    std::cout << "Pasos totales: " << totalSteps << std::endl;
    
    writeState();
    
    double F_m, F_c;
    system->computeForces(F_m, F_c, 0.0);
    system->getMotor().updateAcceleration(F_m);
    system->getCargo().updateAcceleration(F_c);
    
    for (int i = 0; i < totalSteps; ++i) {
        integrator->step(*system, currentTime);
        currentTime += dt;
        stepCount++;
        
        // Verificar NaN
        if (checkForNaN(system->getMotor().getX(), "x_motor") ||
            checkForNaN(system->getMotor().getV(), "v_motor") ||
            checkForNaN(system->getCargo().getX(), "x_cargo") ||
            checkForNaN(system->getCargo().getV(), "v_cargo")) {
            std::cerr << "Simulación abortada en paso " << stepCount << std::endl;
            std::cerr << "Tiempo: " << currentTime << std::endl;
            break;
        }
        
        if (stepCount % outputInterval == 0) {
            writeState();
        }
        
        if (stepCount % (totalSteps / 10) == 0) {
            std::cout << "Progreso: " << (100.0 * stepCount / totalSteps) << "%" << std::endl;
        }
    }
    
    std::cout << "Simulación completada." << std::endl;
}

void Simulator::closeOutputFile() {
    if (outputFile.is_open()) {
        outputFile.close();
        std::cout << "Archivo de salida cerrado." << std::endl;
    }
}
