#ifndef RESULTADOEVALUACIONTRIPLE_H
#define RESULTADOEVALUACIONTRIPLE_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"

// Reune el "veredicto de aceptacion triple" que pide la especificacion:
// si la cadena fue aceptada por el Automata 1, por el Automata 2, y por
// el Automata Union resultante -- mas la traza paso a paso sobre la union.
class ResultadoEvaluacionTriple
{
public:
    ResultadoEvaluacionTriple();

    bool SimbolosValidos;
    QString SimboloInvalido;

    bool AceptadaAutomata1;
    bool AceptadaAutomata2;
    bool AceptadaUnion;

    LinkedList<QString> TrazaUnion; // secuencia de estados compuestos visitados en la union
};

#endif // RESULTADOEVALUACIONTRIPLE_H
