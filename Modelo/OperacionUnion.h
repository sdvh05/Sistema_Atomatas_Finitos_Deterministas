#ifndef OPERACIONUNION_H
#define OPERACIONUNION_H

#include "Automata.h"
#include "ResultadoValidacion.h"

// Modulo 2 de la especificacion: dado dos DFA YA VALIDADOS (responsabilidad
// de quien llama -- ver ValidadorDFA), construye el automata resultante de
// su union mediante producto cartesiano de estados.
class OperacionUnion
{
public:
    // Si los alfabetos no coinciden exactamente, 'resultado' queda con los
    // errores especificos (que simbolos no coinciden) y el Automata devuelto
    // esta vacio -- siempre revisar resultado.EsValido() antes de usarlo.
    static Automata Unir(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado);

    // Nombre del estado compuesto, ej. NombreEstadoCompuesto("q0","q1") -> "(q0,q1)"
    static QString NombreEstadoCompuesto(const QString& estadoA, const QString& estadoB);

private:
    static bool AlfabetosCoinciden(const Automata& automata1, const Automata& automata2, ResultadoValidacion& resultado);
};

#endif // OPERACIONUNION_H
