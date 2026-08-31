#ifndef RESULTADOEVALUACION_H
#define RESULTADOEVALUACION_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"


class ResultadoEvaluacion
{
public:
    ResultadoEvaluacion();

    bool Aceptada;
    bool SimbolosValidos;
    QString SimboloInvalido;
    LinkedList<QString> Traza; // secuencia de estados
};

#endif // RESULTADOEVALUACION_H
