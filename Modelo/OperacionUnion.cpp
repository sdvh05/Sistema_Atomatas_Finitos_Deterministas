#include "OperacionUnion.h"

QString OperacionUnion::NombreEstadoCompuesto(const QString& estadoA, const QString& estadoB)
{
    return "(" + estadoA + "," + estadoB + ")";
}

// Recorre manualmente ambos alfabetos en las dos direcciones para reportar,
// especificamente, que simbolos de uno no aparecen en el otro (y viceversa).
bool OperacionUnion::AlfabetosCoinciden(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado)
{
    const LinkedList<QString>& alfabeto1 = automata1.ObtenerAlfabeto();
    const LinkedList<QString>& alfabeto2 = automata2.ObtenerAlfabeto();

    bool coinciden = true;

    for (int i = 0; i < alfabeto1.Count(); i++)
    {
        QString simbolo = alfabeto1.Get(i);
        if (!automata2.ExisteSimbolo(simbolo))
        {
            resultado.AgregarError("El simbolo '" + simbolo + "' esta en el Automata 1 pero no en el Automata 2.");
            coinciden = false;
        }
    }

    for (int i = 0; i < alfabeto2.Count(); i++)
    {
        QString simbolo = alfabeto2.Get(i);
        if (!automata1.ExisteSimbolo(simbolo))
        {
            resultado.AgregarError("El simbolo '" + simbolo + "' esta en el Automata 2 pero no en el Automata 1.");
            coinciden = false;
        }
    }

    if (alfabeto1.Count() != alfabeto2.Count() && coinciden)
    {
        // Mismos simbolos presentes en ambos lados pero cantidades distintas
        // solo puede pasar si alguno tiene duplicados -- ya lo detectaria
        // ValidadorDFA antes, pero lo cubrimos aqui tambien por seguridad.
        resultado.AgregarError("Los alfabetos no tienen la misma cantidad de simbolos.");
        coinciden = false;
    }

    return coinciden;
}

Automata OperacionUnion::Unir(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado)
{
    Automata resultadoAutomata;

    if (!AlfabetosCoinciden(automata1, automata2, resultado))
    {
        return resultadoAutomata; // vacio; el llamador debe revisar 'resultado' antes de usarlo
    }

    const LinkedList<QString>& alfabeto = automata1.ObtenerAlfabeto();
    const LinkedList<QString>& estados1 = automata1.ObtenerEstados();
    const LinkedList<QString>& estados2 = automata2.ObtenerEstados();

    // Alfabeto del automata union: el mismo (ya verificamos que coinciden).
    for (int i = 0; i < alfabeto.Count(); i++)
    {
        resultadoAutomata.AgregarSimbolo(alfabeto.Get(i));
    }

    // Mapeo de Estados Combos: producto cartesiano completo estados1 x estados2.
    for (int i = 0; i < estados1.Count(); i++)
    {
        QString estadoA = estados1.Get(i);
        for (int j = 0; j < estados2.Count(); j++)
        {
            QString estadoB = estados2.Get(j);
            QString compuesto = NombreEstadoCompuesto(estadoA, estadoB);

            resultadoAutomata.AgregarEstado(compuesto);

            // Criterio de Aceptacion por Disyuncion (OR).
            if (automata1.EsFinal(estadoA) || automata2.EsFinal(estadoB))
            {
                resultadoAutomata.AgregarEstadoFinal(compuesto);
            }

            // Calculo de Transiciones Combinadas: para cada simbolo, se
            // evalua simultaneamente hacia donde se mueve cada automata
            // original (busqueda en sus estructuras de transiciones).
            for (int k = 0; k < alfabeto.Count(); k++)
            {
                QString simbolo = alfabeto.Get(k);

                QString destinoA;
                QString destinoB;
                bool existeDestinoA = automata1.ObtenerDestino(estadoA, simbolo, destinoA);
                bool existeDestinoB = automata2.ObtenerDestino(estadoB, simbolo, destinoB);

                if (existeDestinoA && existeDestinoB)
                {
                    QString destinoCompuesto = NombreEstadoCompuesto(destinoA, destinoB);
                    resultadoAutomata.AgregarTransicion(compuesto, simbolo, destinoCompuesto);
                }
                else
                {
                    // No deberia pasar si ambos automatas ya fueron validados
                    // (delta total) por ValidadorDFA antes de llegar aqui.
                    resultado.AgregarError("Transicion incompleta detectada al unir: (" + estadoA +
                                            "," + estadoB + ") con simbolo '" + simbolo +
                                            "'. Verifica que ambos automatas hayan sido validados primero.");
                }
            }
        }
    }

    // Estado inicial del automata union: el par de los estados iniciales.
    resultadoAutomata.EstablecerEstadoInicial(
        NombreEstadoCompuesto(automata1.ObtenerEstadoInicial(), automata2.ObtenerEstadoInicial()));

    return resultadoAutomata;
}
