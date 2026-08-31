#ifndef VALIDADORDFA_H
#define VALIDADORDFA_H

#include "Automata.h"
#include "ResultadoValidacion.h"

// Modulo 1 de la especificacion: validacion estricta de un DFA.
// Todos los recorridos son manuales (indices con Get(i), sin std::find
// ni algoritmos nativos de busqueda/ordenamiento).
class ValidadorDFA
{
public:
    static ResultadoValidacion Validar(const Automata& automata);

private:
    // 1. Unicidad de estados/simbolos + simbologia valida en el alfabeto.
    static void ValidarAlfabetoYEstados(const Automata& automata, ResultadoValidacion& resultado);

    // 2. Existencia y validez del estado inicial + validez de los finales.
    static void ValidarEstadoInicialYFinales(const Automata& automata, ResultadoValidacion& resultado);

    // 3. Completitud (delta total), integridad de destino y no-determinismo.
    static void ValidarTransicionTotalYDeterminista(const Automata& automata, ResultadoValidacion& resultado);

    static bool ExisteDuplicado(const LinkedList<QString>& lista, QString& outValorDuplicado);
    static bool EsSimboloReservado(const QString& simbolo);
};

#endif // VALIDADORDFA_H
