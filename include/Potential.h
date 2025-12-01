#ifndef POTENTIAL_H
#define POTENTIAL_H

#include <cmath>

/**
 * @brief Clase base para potenciales
 */
class Potential {
public:
    virtual ~Potential() {}
    
    /**
     * @brief Calcula el valor del potencial en x
     * @param x Posición
     * @return U(x)
     */
    virtual double evaluate(double x) const = 0;
    
    /**
     * @brief Calcula la fuerza F = -dU/dx
     * @param x Posición
     * @return -dU/dx
     */
    virtual double force(double x) const = 0;
};

/**
 * @brief Potencial Ratchet Asimétrico (Diente de Sierra)
 * 
 * U(x) = A * sin(2πx/L) + B * sin(4πx/L + φ)
 * 
 * La asimetría se controla mediante B/A y la fase φ
 */
class AsymmetricRatchet : public Potential {
private:
    double A;      // Amplitud del primer armónico
    double B;      // Amplitud del segundo armónico
    double L;      // Período espacial
    double phi;    // Fase del segundo armónico
    
    static constexpr double TWO_PI = 6.283185307179586;
    
public:
    /**
     * @brief Constructor del Ratchet Asimétrico
     * @param amplitude1 Amplitud A del primer armónico
     * @param amplitude2 Amplitud B del segundo armónico
     * @param period Período espacial L
     * @param phase Fase φ del segundo armónico
     */
    AsymmetricRatchet(double amplitude1, double amplitude2, 
                      double period, double phase);
    
    double evaluate(double x) const override;
    double force(double x) const override;
    
    // Getters
    double getPeriod() const { return L; }
};

#endif // POTENTIAL_H