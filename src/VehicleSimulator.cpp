#include "VehicleSimulator.h"

#include <algorithm>

VehicleSimulator::VehicleSimulator(unsigned int semilla)
:
generador(semilla),
ruido(0.0, 1.0),
velocidad(0.0),
rpm(800.0),
temperatura(25.0),
voltajeBateria(12.6),
presionAceite(1.5),
acelerador(0.0)
{
}

void VehicleSimulator::actualizar()
{

    ++ciclo;

    std::uniform_real_distribution<double> cambioAcelerador(-8.0, 8.0);

    acelerador += cambioAcelerador(generador);

    acelerador = std::clamp(acelerador, 0.0, 100.0);

    // Velocidad (Acelerador -> Velocidad)

    double velocidadObjetivo = acelerador * 1.8;

    velocidad += (velocidadObjetivo - velocidad) * 0.05;    // respuesta gradual

    velocidad += ruido(generador) * 0.3;

    velocidad = std::clamp(velocidad, 0.0, 220.0);

    // RPM (Acelerador + Velocidad -> RPM)

    rpm = 800.0 + velocidad * 22.0 + acelerador * 18.0 + ruido(generador) * 50.0;

    rpm = std::clamp(rpm, 700.0, 7000.0);

    // Temperatura

    double temperaturaObjetivo = 85.0 + acelerador * 0.08;

    temperatura += (temperaturaObjetivo - temperatura) * 0.01;

    temperatura += ruido(generador) * 0.05;

    // Voltaje

    voltajeBateria = 13.8 + ruido(generador) * 0.08;

    // Presion Aceite

    presionAceite = 1.0 + rpm / 2000.0 + ruido(generador) * 0.05;

    presionAceite = std::max(0.0, presionAceite);
}

double VehicleSimulator::obtenerVelocidad() const
{
    return velocidad;
}

double VehicleSimulator::obtenerRPM() const
{
    return rpm;
}

std::optional<double> VehicleSimulator::obtenerTemperatura() const
{
    int fase = ciclo % 100;
    if (fase >= 40 && fase < 55) return std::nullopt;   // deja de llegar
    return temperatura;
}

double VehicleSimulator::obtenerVoltajeBateria() const
{
    int fase = ciclo % 100;
    return (fase >= 20 && fase < 30) ? 10.5 : voltajeBateria;
}

double VehicleSimulator::obtenerPresionAceite() const
{
    int fase = ciclo % 100;
    return (fase >= 70 && fase < 80) ? 0.4 : presionAceite;
}

double VehicleSimulator::obtenerAcelerador() const
{
    return acelerador;
}