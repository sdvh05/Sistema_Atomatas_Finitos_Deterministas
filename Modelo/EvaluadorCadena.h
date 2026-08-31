#ifndef EVALUADORCADENA_H
#define EVALUADORCADENA_H

#include "Automata.h"
#include "ResultadoEvaluacion.h"

// Corre una cadena de entrada sobre un automata, recorriendo delta un
// simbolo a la vez, y devuelve tanto el veredicto (aceptada/rechazada)
// como la traza completa de estados visitados.
class EvaluadorCadena
{
public:
    static ResultadoEvaluacion Evaluar(const Automata& automata, const QString& cadena);
};

#endif // EVALUADORCADENA_H
