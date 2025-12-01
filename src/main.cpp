#include "Particle.h"
#include "Potential.h"
#include "MotorCargoSystem.h"
#include "Integrator.h"
#include "Simulator.h"
#include <iostream>
#include <cmath>

int main() {
    std::cout << "=== Motor Molecular: Balance Óptimo para Transporte ===" << std::endl;
    std::cout << "Objetivo: Transporte tipo escalera (ratchet browniano)" << std::endl;
    std::cout << std::endl;
    
    // ====== PARÁMETROS "RICITOS DE ORO" ======
    
    // Masas: equilibrio entre inercia y fricción
    double m_motor = 1.0;      // Masa normalizada
    double m_cargo = 1.2;      // Cargo 20% más pesado
    
    // Condiciones iniciales
    double x0_motor = 0.0;
    double v0_motor = 0.0;
    double x0_cargo = -0.05;
    double v0_cargo = 0.0;
    
    // FRICCIÓN MODERADA (punto medio crítico)
    // Régimen: γ/m ≈ 1-2 (transición overdamped/underdamped)
    double gamma_motor = 1.0;  // Fricción suficiente pero no excesiva
    double gamma_cargo = 0.8;  // Cargo con menos fricción
    
    // Acoplamiento: rígido pero no infinito
    double k_spring = 50.0;    // Permite pequeñas oscilaciones
    double F_load = 0.1;       // Carga pequeña pero realista
    
    // ===== POTENCIAL ASIMÉTRICO OPTIMIZADO =====
    // V(x) = A*sin(2πx/L) + B*sin(4πx/L + φ)
    // La derivada máxima es: V'_max ≈ A*(2π/L) + B*(4π/L)
    
    double L = 1.0;            // Período espacial
    double A = 2.0;            // Amplitud base
    double B = 0.8;            // Asimetría fuerte: B/A = 0.4
    double phi = -M_PI / 2;    // Fase invertida (era +π/2, ahora -π/2)
    
    // V'_max ≈ 2.0*(2π) + 0.8*(4π) ≈ 12.6 + 10.1 ≈ 22.7
    
    // ===== FLASHING RATCHET: FUERZA EFECTIVA =====
    // Durante el ciclo ON, la fuerza del potencial puede ser ~20
    // Durante OFF, la partícula difunde libremente
    // La modulación crea la asimetría temporal necesaria
    
    double flash_period = 1.0;  // 1 segundo de ciclo
    double duty_fraction = 0.5; // 50% ON, 50% OFF (simétrico temporal)
    
    // Nota: La asimetría espacial del potencial + modulación temporal
    // = transporte dirigido
    
    // Integración: paso fino para capturar dinámica
    double dt = 0.001;          // 1 ms
    double T_total = 50.0;      // 50 segundos = ~50 ciclos
    int output_interval = 20;   // Escribir cada 20 pasos
    
    // ====== CÁLCULOS TEÓRICOS ======
    
    double V_prime_max = A * (2.0 * M_PI / L) + B * (4.0 * M_PI / L);
    double damping_ratio = gamma_motor / (2.0 * std::sqrt(k_spring * m_motor));
    
    std::cout << "=== Parámetros del Sistema ===" << std::endl;
    std::cout << std::endl;
    
    std::cout << "Dinámica:" << std::endl;
    std::cout << "  Masa motor: m = " << m_motor << std::endl;
    std::cout << "  Fricción: γ = " << gamma_motor << std::endl;
    std::cout << "  Ratio γ/m = " << gamma_motor/m_motor 
              << " (régimen intermedio)" << std::endl;
    std::cout << "  Damping ratio: ζ = " << damping_ratio;
    if (damping_ratio > 1.0) {
        std::cout << " (overdamped)";
    } else if (damping_ratio < 1.0) {
        std::cout << " (underdamped)";
    } else {
        std::cout << " (critically damped)";
    }
    std::cout << std::endl;
    std::cout << std::endl;
    
    std::cout << "Potencial Asimétrico:" << std::endl;
    std::cout << "  A = " << A << ", B = " << B << " (B/A = " << B/A << ")" << std::endl;
    std::cout << "  Período espacial: L = " << L << std::endl;
    std::cout << "  V'_max ≈ " << V_prime_max << std::endl;
    std::cout << "  Asimetría: ";
    if (B/A > 0.3) {
        std::cout << "FUERTE ✓" << std::endl;
    } else {
        std::cout << "débil (aumentar B)" << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "Flashing Ratchet:" << std::endl;
    std::cout << "  Período: T = " << flash_period << " s" << std::endl;
    std::cout << "  Duty cycle: " << (duty_fraction*100) << "% ON" << std::endl;
    std::cout << "  Frecuencia: ω = " << (2.0*M_PI/flash_period) << " rad/s" << std::endl;
    std::cout << std::endl;
    
    std::cout << "Predicción de Transporte:" << std::endl;
    std::cout << "  Barrera energética: ΔV ~ " << (A + B) << std::endl;
    std::cout << "  Energía térmica efectiva: kT_eff ~ γ*v_typical²" << std::endl;
    std::cout << "  Escape esperado: ";
    if (V_prime_max / gamma_motor > 5.0) {
        std::cout << "SÍ (V'/γ = " << V_prime_max/gamma_motor << " > 5)" << std::endl;
    } else {
        std::cout << "DUDOSO (V'/γ = " << V_prime_max/gamma_motor << " < 5)" << std::endl;
    }
    std::cout << std::endl;
    
    // ====== CONSTRUCCIÓN ======
    
    AsymmetricRatchet* ratchet = new AsymmetricRatchet(A, B, L, phi);
    
    MotorCargoSystem* system = new MotorCargoSystem(
        m_motor, m_cargo,
        x0_motor, v0_motor,
        x0_cargo, v0_cargo,
        gamma_motor, gamma_cargo,
        k_spring, F_load,
        ratchet,
        flash_period, duty_fraction
    );
    
    VelocityVerlet* integrator = new VelocityVerlet(dt);
    Simulator* simulator = new Simulator(system, integrator);
    
    // ====== SIMULACIÓN ======
    
    std::cout << "=== Iniciando Simulación ===" << std::endl;
    std::cout << "Buscando patrón de escalera en trayectorias..." << std::endl;
    std::cout << std::endl;
    
    simulator->openOutputFile("results/motor_cargo_trajectory.dat");
    simulator->writeHeader();
    simulator->run(T_total, output_interval);
    simulator->closeOutputFile();
    
    // ====== ANÁLISIS POST-SIMULACIÓN ======
    
    const Particle& motor = system->getMotor();
    const Particle& cargo = system->getCargo();
    
    double x_motor_final = motor.getX();
    double x_cargo_final = cargo.getX();
    double displacement = x_cargo_final - x0_cargo;
    double avg_velocity = displacement / T_total;
    
    // Número de períodos avanzados
    int periods_traveled = static_cast<int>(displacement / L);
    
    std::cout << std::endl;
    std::cout << "=== Resultados Finales ===" << std::endl;
    std::cout << std::endl;
    
    std::cout << "Posiciones finales:" << std::endl;
    std::cout << "  Motor: x_m = " << x_motor_final << " u.l." << std::endl;
    std::cout << "  Cargo: x_c = " << x_cargo_final << " u.l." << std::endl;
    std::cout << std::endl;
    
    std::cout << "Transporte:" << std::endl;
    std::cout << "  Desplazamiento neto: Δx = " << displacement << " u.l." << std::endl;
    std::cout << "  Períodos avanzados: n = " << periods_traveled << std::endl;
    std::cout << "  Velocidad promedio: v = " << avg_velocity << " u.l./u.t." << std::endl;
    std::cout << std::endl;
    
    // Diagnóstico
    std::cout << "=== Diagnóstico ===" << std::endl;
    if (displacement > 3.0) {
        std::cout << "✓✓✓ ÉXITO: Motor transportando activamente" << std::endl;
        std::cout << "    Patrón esperado: escalera en gráfica de trayectorias" << std::endl;
    } else if (displacement > 0.5) {
        std::cout << "~ TRANSPORTE DÉBIL: Motor avanza pero lentamente" << std::endl;
        std::cout << "  Sugerencias de ajuste:" << std::endl;
        std::cout << "  • Reducir γ a 0.5 (menos fricción)" << std::endl;
        std::cout << "  • Aumentar A a 3.0 (potencial más fuerte)" << std::endl;
    } else if (displacement > -0.5) {
        std::cout << "✗ SIN TRANSPORTE: Motor atrapado" << std::endl;
        std::cout << "  Problema: Fricción >> Fuerza impulsora" << std::endl;
        std::cout << "  Soluciones urgentes:" << std::endl;
        std::cout << "  1. Reducir γ de " << gamma_motor << " a 0.3-0.5" << std::endl;
        std::cout << "  2. Aumentar A de " << A << " a 4.0-5.0" << std::endl;
        std::cout << "  3. Aumentar flash_period para dar más tiempo de escape" << std::endl;
    } else {
        std::cout << "✗ TRANSPORTE INVERSO: Revisa asimetría del potencial" << std::endl;
    }
    std::cout << std::endl;
    
    // Liberar memoria
    delete simulator;
    delete integrator;
    delete system;
    delete ratchet;
    
    std::cout << "Visualizar: python3 scripts/plot_results.py" << std::endl;
    std::cout << std::endl;
    
    return 0;
}