#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "MotorCargoSystem.h"
#include "Integrator.h"
#include <string>
#include <fstream>

/**
 * @brief Controlador de la simulación del sistema motor-cargo
 */
class Simulator {
private:
    MotorCargoSystem* system;
    VelocityVerlet* integrator;
    
    double currentTime;
    int stepCount;
    
    std::ofstream outputFile;
    
public:
    /**
     * @brief Constructor
     * @param sys Sistema a simular
     * @param integ Integrador a usar
     */
    Simulator(MotorCargoSystem* sys, VelocityVerlet* integ);
    
    /**
     * @brief Destructor
     */
    ~Simulator();
    
    /**
     * @brief Inicializa archivo de salida
     * @param filename Nombre del archivo
     */
    void openOutputFile(const std::string& filename);
    
    /**
     * @brief Escribe encabezado del archivo
     */
    void writeHeader();
    
    /**
     * @brief Escribe estado actual del sistema
     */
    void writeState();
    
    /**
     * @brief Ejecuta la simulación
     * @param totalTime Tiempo total de simulación
     * @param outputInterval Intervalo de salida (cada cuántos pasos escribir)
     */
    void run(double totalTime, int outputInterval = 1);
    
    /**
     * @brief Cierra archivo de salida
     */
    void closeOutputFile();
    
    // Getters
    double getCurrentTime() const { return currentTime; }
    int getStepCount() const { return stepCount; }
};

#endif // SIMULATOR_H