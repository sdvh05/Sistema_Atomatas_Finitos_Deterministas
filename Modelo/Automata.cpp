#include "Automata.h"

Automata::Automata()
    : estadoInicial(""), tieneEstadoInicial(false), transiciones(64)
{
}

void Automata::AgregarEstado(const QString& nombreEstado)
{
    estados.Add(nombreEstado);
}

void Automata::AgregarSimbolo(const QString& simbolo)
{
    alfabeto.Add(simbolo);
}

void Automata::EstablecerEstadoInicial(const QString& nombreEstado)
{
    estadoInicial = nombreEstado;
    tieneEstadoInicial = true;
}

void Automata::AgregarEstadoFinal(const QString& nombreEstado)
{
    estadosFinales.Add(nombreEstado);
}

void Automata::AgregarTransicion(const QString& estadoOrigen, const QString& simbolo, const QString& estadoDestino)
{
    QString clave = ClaveTransicion(estadoOrigen, simbolo);

    QString destinoExistente;
    bool yaExiste = transiciones.Get(clave, destinoExistente);

    if (yaExiste && destinoExistente != estadoDestino)
    {
        // Conflicto: la misma (estado, simbolo) ya apuntaba a otro destino.
        // No sobrescribimos -- dejamos el primero y marcamos el conflicto
        // para que ValidadorDFA lo reporte como no-determinismo.
        if (!conflictosTransicion.Contains(clave))
        {
            conflictosTransicion.Add(clave);
        }
        return;
    }

    transiciones.Set(clave, estadoDestino);
}

bool Automata::ExisteEstado(const QString& nombreEstado) const
{
    return estados.Contains(nombreEstado);
}

bool Automata::ExisteSimbolo(const QString& simbolo) const
{
    return alfabeto.Contains(simbolo);
}

bool Automata::EsFinal(const QString& nombreEstado) const
{
    return estadosFinales.Contains(nombreEstado);
}

bool Automata::TieneEstadoInicial() const
{
    return tieneEstadoInicial;
}

bool Automata::ObtenerDestino(const QString& estadoOrigen, const QString& simbolo, QString& outDestino) const
{
    QString clave = ClaveTransicion(estadoOrigen, simbolo);
    return transiciones.Get(clave, outDestino);
}

const LinkedList<QString>& Automata::ObtenerEstados() const
{
    return estados;
}

const LinkedList<QString>& Automata::ObtenerAlfabeto() const
{
    return alfabeto;
}

const LinkedList<QString>& Automata::ObtenerEstadosFinales() const
{
    return estadosFinales;
}

const LinkedList<QString>& Automata::ObtenerClavesConConflicto() const
{
    return conflictosTransicion;
}

QString Automata::ObtenerEstadoInicial() const
{
    return estadoInicial;
}

const HashTable<QString>& Automata::ObtenerTransiciones() const
{
    return transiciones;
}

QString Automata::ClaveTransicion(const QString& estado, const QString& simbolo)
{
    return estado + "|" + simbolo;
}
