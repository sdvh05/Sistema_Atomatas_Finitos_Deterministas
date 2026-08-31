#ifndef EVALUADORTRIPLE_H
#define EVALUADORTRIPLE_H

#include "Automata.h"
#include "ResultadoEvaluacionTriple.h"


class EvaluadorTriple
{
public:
    static ResultadoEvaluacionTriple Evaluar(const Automata& automata1, const Automata& automata2,
                                              const Automata& automataUnion, const QString& cadena);
};

#endif // EVALUADORTRIPLE_H
