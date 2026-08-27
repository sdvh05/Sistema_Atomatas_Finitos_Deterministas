#include "ResultadoValidacion.h"

ResultadoValidacion::ResultadoValidacion()
{
}

void ResultadoValidacion::AgregarError(const QString& mensaje)
{
    errores.Add(mensaje);
}

bool ResultadoValidacion::EsValido() const
{
    return errores.IsEmpty();
}

const LinkedList<QString>& ResultadoValidacion::ObtenerErrores() const
{
    return errores;
}
