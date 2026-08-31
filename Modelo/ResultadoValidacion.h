#ifndef RESULTADOVALIDACION_H
#define RESULTADOVALIDACION_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"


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
