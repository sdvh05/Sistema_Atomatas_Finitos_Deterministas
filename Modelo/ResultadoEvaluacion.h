#ifndef RESULTADOEVALUACION_H
#define RESULTADOEVALUACION_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"

// Resultado de evaluar una cadena sobre un unico automata: si fue aceptada,
// y la secuencia de estados visitados en orden (desde el inicial hasta el
// ultimo alcanzado), para poder imprimir la trazabilidad paso a paso.
class ResultadoEvaluacion
{
public:
    ResultadoEvaluacion();

    bool Aceptada;
    bool SimbolosValidos;      // false si la cadena tiene un simbolo fuera del alfabeto
    QString SimboloInvalido;   // el primer simbolo invalido encontrado (si aplica)
    LinkedList<QString> Traza; // secuencia de estados, en orden: [inicial, ..., final]
};

#endif // RESULTADOEVALUACION_H
