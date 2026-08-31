#include "EvaluadorCadena.h"

ResultadoEvaluacion EvaluadorCadena::Evaluar(const Automata& automata, const QString& cadena)
{
    ResultadoEvaluacion resultado;

    QString estadoActual = automata.ObtenerEstadoInicial();
    resultado.Traza.Add(estadoActual);

    for (int i = 0; i < cadena.length(); i++)
    {
        QString simbolo = QString(cadena.at(i));

        if (!automata.ExisteSimbolo(simbolo))
        {
            resultado.SimbolosValidos = false;
            resultado.SimboloInvalido = simbolo;
            resultado.Aceptada = false;
            return resultado;
        }

        QString destino;
        bool existeTransicion = automata.ObtenerDestino(estadoActual, simbolo, destino);

        if (!existeTransicion)
        {
            resultado.Aceptada = false;
            return resultado;
        }

        estadoActual = destino;
        resultado.Traza.Add(estadoActual);
    }

    resultado.Aceptada = automata.EsFinal(estadoActual);
    return resultado;
}
