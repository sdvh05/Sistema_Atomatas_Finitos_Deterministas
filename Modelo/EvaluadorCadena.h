#ifndef EVALUADORCADENA_H
#define EVALUADORCADENA_H

#include "Automata.h"
#include "ResultadoEvaluacion.h"


class EvaluadorCadena
{
public:
    static ResultadoEvaluacion Evaluar(const Automata& automata, const QString& cadena);
};

#endif // EVALUADORCADENA_H
