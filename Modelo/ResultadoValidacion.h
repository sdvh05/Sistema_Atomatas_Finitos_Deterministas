#ifndef RESULTADOVALIDACION_H
#define RESULTADOVALIDACION_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"

// Reporte de validacion: acumula mensajes de error especificos
// (ej. "El estado 'q2' carece de transicion para el simbolo 'b'").
// Un automata es valido si y solo si esta lista queda vacia.
class ResultadoValidacion
{
public:
    ResultadoValidacion();

    void AgregarError(const QString& mensaje);
    bool EsValido() const;
    const LinkedList<QString>& ObtenerErrores() const;

private:
    LinkedList<QString> errores;
};

#endif // RESULTADOVALIDACION_H
