#ifndef PARTICLE_H
#define PARTICLE_H

/**
 * @brief Representa una partícula con masa, posición, velocidad y fuerza
 */
class Particle {
private:
    double mass;      // Masa de la partícula
    double x;         // Posición
    double v;         // Velocidad
    double a;         // Aceleración
    double gamma;     // Coeficiente de fricción

public:
    /**
     * @brief Constructor
     * @param m Masa
     * @param x0 Posición inicial
     * @param v0 Velocidad inicial
     * @param g Coeficiente de fricción
     */
    Particle(double m, double x0, double v0, double g);
    
    // Getters
    double getMass() const { return mass; }
    double getX() const { return x; }
    double getV() const { return v; }
    double getA() const { return a; }
    double getGamma() const { return gamma; }
    
    // Setters
    void setX(double new_x) { x = new_x; }
    void setV(double new_v) { v = new_v; }
    void setA(double new_a) { a = new_a; }
    
    /**
     * @brief Calcula energía cinética
     * @return 0.5 * m * v^2
     */
    double kineticEnergy() const;
    
    /**
     * @brief Actualiza aceleración a partir de fuerza total
     * @param force Fuerza total actuando sobre la partícula
     */
    void updateAcceleration(double force);
};

#endif // PARTICLE_H