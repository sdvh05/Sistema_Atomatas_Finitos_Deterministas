#include "ValidadorDFA.h"

ResultadoValidacion ValidadorDFA::Validar(const Automata& automata)
{
    ResultadoValidacion resultado;

    ValidarAlfabetoYEstados(automata, resultado);
    ValidarEstadoInicialYFinales(automata, resultado);
    ValidarTransicionTotalYDeterminista(automata, resultado);

    return resultado;
}

// Busca manualmente (O(n^2), recorrido con indices) el primer valor
// repetido dentro de una lista. No usa std::sort ni std::unique.
bool ValidadorDFA::ExisteDuplicado(const LinkedList<QString>& lista, QString& outValorDuplicado)
{
    for (int i = 0; i < lista.Count(); i++)
    {
        for (int j = i + 1; j < lista.Count(); j++)
        {
            if (lista.Get(i) == lista.Get(j))
            {
                outValorDuplicado = lista.Get(i);
                return true;
            }
        }
    }
    return false;
}

// Simbolos reservados: epsilon, lambda, guion, cadena vacia o que
// contenga unicamente/incluya espacios en blanco.
bool ValidadorDFA::EsSimboloReservado(const QString& simbolo)
{
    if (simbolo.length() == 0)
    {
        return true;
    }

    const QChar epsilon(0x03B5); // ε
    const QChar lambda(0x03BB);  // λ

    if (simbolo.length() == 1)
    {
        QChar c = simbolo.at(0);
        if (c == epsilon || c == lambda || c == QChar('-'))
        {
            return true;
        }
    }

    // Revisa caracter por caracter si hay algun espacio en blanco.
    for (int i = 0; i < simbolo.length(); i++)
    {
        if (simbolo.at(i).isSpace())
        {
            return true;
        }
    }

    return false;
}

void ValidadorDFA::ValidarAlfabetoYEstados(const Automata& automata, ResultadoValidacion& resultado)
{
    const LinkedList<QString>& estados = automata.ObtenerEstados();
    const LinkedList<QString>& alfabeto = automata.ObtenerAlfabeto();

    if (estados.IsEmpty())
    {
        resultado.AgregarError("El automata no tiene ningun estado definido.");
    }

    if (alfabeto.IsEmpty())
    {
        resultado.AgregarError("El automata no tiene ningun simbolo definido en el alfabeto.");
    }

    QString duplicado;
    if (ExisteDuplicado(estados, duplicado))
    {
        resultado.AgregarError("El nombre de estado '" + duplicado + "' esta duplicado.");
    }

    if (ExisteDuplicado(alfabeto, duplicado))
    {
        resultado.AgregarError("El simbolo '" + duplicado + "' esta duplicado en el alfabeto.");
    }

    for (int i = 0; i < alfabeto.Count(); i++)
    {
        QString simbolo = alfabeto.Get(i);
        if (EsSimboloReservado(simbolo))
        {
            resultado.AgregarError("El simbolo '" + simbolo + "' no es valido (reservado, vacio o con espacios).");
        }
    }
}

void ValidadorDFA::ValidarEstadoInicialYFinales(const Automata& automata, ResultadoValidacion& resultado)
{
    if (!automata.TieneEstadoInicial())
    {
        resultado.AgregarError("No se definio un estado inicial.");
    }
    else if (!automata.ExisteEstado(automata.ObtenerEstadoInicial()))
    {
        resultado.AgregarError("El estado inicial '" + automata.ObtenerEstadoInicial() +
                                "' no pertenece al conjunto de estados.");
    }

    const LinkedList<QString>& finales = automata.ObtenerEstadosFinales();
    for (int i = 0; i < finales.Count(); i++)
    {
        QString estadoFinal = finales.Get(i);
        if (!automata.ExisteEstado(estadoFinal))
        {
            resultado.AgregarError("El estado de aceptacion '" + estadoFinal +
                                    "' no pertenece al conjunto de estados.");
        }
    }
    // Nota: una lista de finales vacia es valida segun la especificacion,
    // por eso aqui no se reporta error si 'finales' esta vacia.
}

void ValidadorDFA::ValidarTransicionTotalYDeterminista(const Automata& automata, ResultadoValidacion& resultado)
{
    const LinkedList<QString>& estados = automata.ObtenerEstados();
    const LinkedList<QString>& alfabeto = automata.ObtenerAlfabeto();

    // No-determinismo: pares (estado, simbolo) que recibieron mas de un
    // destino distinto durante la carga (ver Automata::AgregarTransicion).
    const LinkedList<QString>& conflictos = automata.ObtenerClavesConConflicto();
    for (int i = 0; i < conflictos.Count(); i++)
    {
        resultado.AgregarError("La transicion para la clave '" + conflictos.Get(i) +
                                "' (estado|simbolo) apunta a mas de un estado destino.");
    }

    // Completitud: cada (estado, simbolo) debe tener EXACTAMENTE una transicion.
    for (int i = 0; i < estados.Count(); i++)
    {
        QString estado = estados.Get(i);
        for (int j = 0; j < alfabeto.Count(); j++)
        {
            QString simbolo = alfabeto.Get(j);
            QString destino;

            if (!automata.ObtenerDestino(estado, simbolo, destino))
            {
                resultado.AgregarError("El estado '" + estado + "' carece de transicion para el simbolo '" +
                                        simbolo + "'.");
            }
        }
    }

    // Integridad de destino: todo destino registrado debe existir como estado.
    LinkedList<KeyValuePair<QString>> entradas = automata.ObtenerTransiciones().GetAllEntries();
    Node<KeyValuePair<QString>>* actual = entradas.GetFirstNode();
    while (actual != nullptr)
    {
        QString destino = actual->Value.Value;
        if (!automata.ExisteEstado(destino))
        {
            resultado.AgregarError("El estado de destino '" + destino +
                                    "' no esta registrado en el conjunto de estados (transicion '" +
                                    actual->Value.Key + "').");
        }
        actual = actual->Next;
    }
}
