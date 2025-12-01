#!/usr/bin/env python3
"""
Script de visualización para simulación Motor-Cargo
"""

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.gridspec import GridSpec

# Configuración de estilo
plt.style.use('seaborn-v0_8-darkgrid')
plt.rcParams['figure.figsize'] = (14, 10)
plt.rcParams['font.size'] = 10

def load_data(filename):
    """Carga datos de la simulación"""
    data = np.loadtxt(filename, comments='#')
    return {
        't': data[:, 0],
        'x_motor': data[:, 1],
        'v_motor': data[:, 2],
        'x_cargo': data[:, 3],
        'v_cargo': data[:, 4],
        'E_total': data[:, 5],
        'work': data[:, 6]
    }

def plot_trajectories(data):
    """Gráfica 1: Trayectorias del Motor y Cargo"""
    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(data['t'], data['x_motor'], 'b-', label='Motor', linewidth=1.5)
    ax.plot(data['t'], data['x_cargo'], 'r-', label='Cargo', linewidth=1.5)
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Posición (u.a.)', fontsize=12)
    ax.set_title('Trayectorias del Motor y Cargo', fontsize=14, fontweight='bold')
    ax.legend(fontsize=11)
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig1_trajectories.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 1 guardada: results/fig1_trajectories.png")
    plt.close()

def plot_velocities(data):
    """Gráfica 2: Velocidades"""
    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(data['t'], data['v_motor'], 'b-', label='Motor', linewidth=1)
    ax.plot(data['t'], data['v_cargo'], 'r-', label='Cargo', linewidth=1)
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Velocidad (u.a.)', fontsize=12)
    ax.set_title('Velocidades del Motor y Cargo', fontsize=14, fontweight='bold')
    ax.legend(fontsize=11)
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig2_velocities.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 2 guardada: results/fig2_velocities.png")
    plt.close()

def plot_energy(data):
    """Gráfica 3: Conservación de Energía"""
    fig, ax = plt.subplots(figsize=(12, 5))
    E0 = data['E_total'][0]
    ax.plot(data['t'], data['E_total'], 'g-', linewidth=1.5)
    ax.axhline(E0, color='k', linestyle='--', alpha=0.5, label=f'E₀ = {E0:.4f}')
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Energía Total (u.a.)', fontsize=12)
    ax.set_title('Conservación de Energía Total', fontsize=14, fontweight='bold')
    ax.legend(fontsize=11)
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig3_energy.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 3 guardada: results/fig3_energy.png")
    plt.close()

def plot_work(data):
    """Gráfica 4: Trabajo Realizado"""
    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(data['t'], data['work'], 'm-', linewidth=1.5)
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Trabajo (u.a.)', fontsize=12)
    ax.set_title('Trabajo Realizado Contra la Carga', fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig4_work.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 4 guardada: results/fig4_work.png")
    plt.close()

def plot_phase_space(data):
    """Gráfica 5: Espacio de Fase del Motor"""
    fig, ax = plt.subplots(figsize=(8, 6))
    ax.plot(data['x_motor'], data['v_motor'], 'b-', alpha=0.6, linewidth=0.5)
    ax.set_xlabel('Posición Motor (u.a.)', fontsize=12)
    ax.set_ylabel('Velocidad Motor (u.a.)', fontsize=12)
    ax.set_title('Espacio de Fase del Motor', fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig5_phase_space.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 5 guardada: results/fig5_phase_space.png")
    plt.close()

def plot_displacement(data):
    """Gráfica 6: Desplazamiento Neto del Cargo"""
    displacement = data['x_cargo'] - data['x_cargo'][0]
    
    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(data['t'], displacement, 'r-', linewidth=2)
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Desplazamiento Neto del Cargo (u.a.)', fontsize=12)
    ax.set_title('Transporte Dirigido del Cargo', fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig6_displacement.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 6 guardada: results/fig6_displacement.png")
    plt.close()

def plot_average_velocity(data):
    """Gráfica 7: Velocidad Promedio del Cargo"""
    if len(data['t']) > 100:
        window = len(data['t']) // 100
        v_avg = np.convolve(data['v_cargo'], np.ones(window)/window, mode='valid')
        t_avg = data['t'][:len(v_avg)]
        
        fig, ax = plt.subplots(figsize=(12, 5))
        ax.plot(t_avg, v_avg, 'b-', linewidth=2)
        ax.axhline(0, color='k', linestyle='--', alpha=0.5, label='v = 0')
        ax.axhline(np.mean(v_avg), color='r', linestyle='--', alpha=0.7, 
                   label=f'⟨v⟩ = {np.mean(v_avg):.4f}')
        ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
        ax.set_ylabel('Velocidad Promedio del Cargo (u.a.)', fontsize=12)
        ax.set_title('Velocidad Promedio del Cargo (Suavizada)', fontsize=14, fontweight='bold')
        ax.legend(fontsize=11)
        ax.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig('results/fig7_avg_velocity.png', dpi=300, bbox_inches='tight')
        print("  ✓ Figura 7 guardada: results/fig7_avg_velocity.png")
        plt.close()

def plot_energy_variation(data):
    """Gráfica 8: Variación Relativa de Energía"""
    E0 = data['E_total'][0]
    E_rel = (data['E_total'] - E0) / np.abs(E0) * 100  # Porcentaje
    
    fig, ax = plt.subplots(figsize=(12, 5))
    ax.plot(data['t'], E_rel, 'purple', linewidth=1.5)
    ax.axhline(0, color='k', linestyle='--', alpha=0.5)
    ax.set_xlabel('Tiempo (u.a.)', fontsize=12)
    ax.set_ylabel('Variación Relativa de Energía (%)', fontsize=12)
    ax.set_title('Error de Conservación de Energía', fontsize=14, fontweight='bold')
    ax.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig('results/fig8_energy_error.png', dpi=300, bbox_inches='tight')
    print("  ✓ Figura 8 guardada: results/fig8_energy_error.png")
    plt.close()

def main():
    print("=== Análisis de Resultados: Motor-Cargo ===\n")
    
    # Cargar datos
    filename = 'results/motor_cargo_trajectory.dat'
    print(f"Cargando datos desde: {filename}")
    data = load_data(filename)
    print(f"  Puntos de datos: {len(data['t'])}")
    print(f"  Tiempo total: {data['t'][-1]:.2f} u.a.\n")
    
    # Estadísticas
    print("Estadísticas del sistema:")
    print(f"  Desplazamiento neto del cargo: {data['x_cargo'][-1] - data['x_cargo'][0]:.4f} u.a.")
    print(f"  Velocidad promedio del cargo: {np.mean(data['v_cargo']):.4f} u.a.")
    print(f"  Trabajo total realizado: {data['work'][-1]:.4f} u.a.")
    
    # Conservación de energía
    E_rel_change = (data['E_total'][-1] - data['E_total'][0]) / data['E_total'][0] * 100
    print(f"  Cambio relativo en energía: {E_rel_change:.4f}%")
    print()
    
    # Generar gráficas individuales
    print("Generando figuras individuales...")
    print()
    
    plot_trajectories(data)
    plot_velocities(data)
    plot_energy(data)
    plot_work(data)
    plot_phase_space(data)
    plot_displacement(data)
    plot_average_velocity(data)
    plot_energy_variation(data)
    
    print()
    print("="*60)
    print("✓ Todas las figuras generadas exitosamente")
    print("="*60)
    print("\nArchivos generados:")
    print("  • fig1_trajectories.png    - Trayectorias motor y cargo")
    print("  • fig2_velocities.png      - Velocidades")
    print("  • fig3_energy.png          - Energía total")
    print("  • fig4_work.png            - Trabajo realizado")
    print("  • fig5_phase_space.png     - Espacio de fase")
    print("  • fig6_displacement.png    - Desplazamiento neto")
    print("  • fig7_avg_velocity.png    - Velocidad promedio")
    print("  • fig8_energy_error.png    - Error de conservación")
    print("\nAnálisis completado.")
    print("="*60)

if __name__ == "__main__":
    main()