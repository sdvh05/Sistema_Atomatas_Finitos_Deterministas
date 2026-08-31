#ifndef VALIDADORDFA_H
#define VALIDADORDFA_H

#include "Automata.h"
#include "ResultadoValidacion.h"

class ValidadorDFA
{
public:
    static ResultadoValidacion Validar(const Automata& automata);

private:

    static void ValidarAlfabetoYEstados(const Automata& automata, ResultadoValidacion& resultado);


    static void ValidarEstadoInicialYFinales(const Automata& automata, ResultadoValidacion& resultado);


    static void ValidarTransicionTotalYDeterminista(const Automata& automata, ResultadoValidacion& resultado);

    static bool ExisteDuplicado(const LinkedList<QString>& lista, QString& outValorDuplicado);
    static bool EsSimboloReservado(const QString& simbolo);
};

#endif // VALIDADORDFA_H
