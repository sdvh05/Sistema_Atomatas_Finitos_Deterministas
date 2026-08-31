#ifndef EVALUADORTRIPLE_H
#define EVALUADORTRIPLE_H

#include "Automata.h"
#include "ResultadoEvaluacionTriple.h"

// Corre la misma cadena sobre Automata 1, Automata 2 y el Automata Union,
// reutilizando EvaluadorCadena para cada uno, y combina los 3 veredictos.
class EvaluadorTriple
{
public:
    static ResultadoEvaluacionTriple Evaluar(const Automata& automata1, const Automata& automata2,
                                              const Automata& automataUnion, const QString& cadena);
};

#endif // EVALUADORTRIPLE_H
