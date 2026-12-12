#include "Sensor.h"

Sensor::Sensor(
    const std::string &nombre,
    const std::string &unidadDeMedida,
    double minimo,
    double maximo){

    this->nombre = nombre;
    this->unidadDeMedida = unidadDeMedida;
    this->minimo = minimo;
    this->maximo = maximo;
    this->valor = minimo;
    this->ciclosSinActualizar = 0;
}

std::string Sensor::getNombre() const{
    return nombre;
}

std::string Sensor::getUnidadDeMedida() const{
    return unidadDeMedida;
}

double Sensor::getValor() const{
    return valor;
}

double Sensor::getMinimo() const{
    return minimo;
}

double Sensor::getMaximo() const{
    return maximo;
}

void Sensor::actualizar(double nuevoValor) {
    valor = nuevoValor;
    ciclosSinActualizar = 0;
    valido = (valor >= minimo && valor <= maximo);
}

bool Sensor::esRangoValido() const{
    return valido && valor >= minimo && valor <= maximo;
}

void Sensor::registrarCicloSinActualizar() {
    ciclosSinActualizar++;

    if (ciclosSinActualizar > LIMITE_CICLOS_SIN_ACTUALIZAR) {
        valido = false;
    }
}