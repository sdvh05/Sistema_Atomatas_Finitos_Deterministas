#include "EvaluadorTriple.h"
#include "EvaluadorCadena.h"

ResultadoEvaluacionTriple EvaluadorTriple::Evaluar(const Automata& automata1, const Automata& automata2,
                                                    const Automata& automataUnion, const QString& cadena)
{
    ResultadoEvaluacionTriple resultado;

    ResultadoEvaluacion r1 = EvaluadorCadena::Evaluar(automata1, cadena);
    ResultadoEvaluacion r2 = EvaluadorCadena::Evaluar(automata2, cadena);
    ResultadoEvaluacion rUnion = EvaluadorCadena::Evaluar(automataUnion, cadena);


    if (!rUnion.SimbolosValidos)
    {
        resultado.SimbolosValidos = false;
        resultado.SimboloInvalido = rUnion.SimboloInvalido;
        return resultado;
    }

    resultado.AceptadaAutomata1 = r1.Aceptada;
    resultado.AceptadaAutomata2 = r2.Aceptada;
    resultado.AceptadaUnion = rUnion.Aceptada;
    resultado.TrazaUnion = rUnion.Traza;

    return resultado;
}
