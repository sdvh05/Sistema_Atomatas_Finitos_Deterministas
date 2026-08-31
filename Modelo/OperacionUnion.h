#ifndef OPERACIONUNION_H
#define OPERACIONUNION_H

#include "Automata.h"
#include "ResultadoValidacion.h"


class OperacionUnion
{
public:

    static Automata Unir(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado);

    // Nombre del estado compuesto("q0","q1") -> "(q0,q1)"
    static QString NombreEstadoCompuesto(const QString& estadoA, const QString& estadoB);

private:
    static bool AlfabetosCoinciden(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado);
};

#endif // OPERACIONUNION_H
