#ifndef RESULTADOEVALUACIONTRIPLE_H
#define RESULTADOEVALUACIONTRIPLE_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"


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
