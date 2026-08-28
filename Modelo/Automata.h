#ifndef AUTOMATA_H
#define AUTOMATA_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"
#include "../EstructurasDeDatos/HashTable.h"

// Automata es un contenedor de datos "crudo": NO valida nada por su cuenta
// (eso es responsabilidad de ValidadorDFA). Guarda exactamente lo que el
// usuario ingresa -- incluyendo posibles duplicados o inconsistencias --
// para que el validador pueda detectarlos y reportarlos.
class Automata
{
public:
    Automata();

    void AgregarEstado(const QString& nombreEstado);
    void AgregarSimbolo(const QString& simbolo);
    void EstablecerEstadoInicial(const QString& nombreEstado);
    void AgregarEstadoFinal(const QString& nombreEstado);

    // Si la clave (estadoOrigen, simbolo) ya tenia un destino DISTINTO
    // registrado, no lo sobrescribe: guarda la clave en conflictosTransicion
    // para que ValidadorDFA lo reporte como no-determinismo.
    void AgregarTransicion(const QString& estadoOrigen, const QString& simbolo, const QString& estadoDestino);

    bool ExisteEstado(const QString& nombreEstado) const;
    bool ExisteSimbolo(const QString& simbolo) const;
    bool EsFinal(const QString& nombreEstado) const;
    bool TieneEstadoInicial() const;
    bool ObtenerDestino(const QString& estadoOrigen, const QString& simbolo, QString& outDestino) const;

    const LinkedList<QString>& ObtenerEstados() const;
    const LinkedList<QString>& ObtenerAlfabeto() const;
    const LinkedList<QString>& ObtenerEstadosFinales() const;
    const LinkedList<QString>& ObtenerClavesConConflicto() const;
    QString ObtenerEstadoInicial() const;
    const HashTable<QString>& ObtenerTransiciones() const;

    // Clave interna usada por la HashTable de transiciones: "estado|simbolo".
    // Se asume que los nombres de estado/simbolo no contienen el caracter '|'.
    static QString ClaveTransicion(const QString& estado, const QString& simbolo);

private:
    LinkedList<QString> estados;
    LinkedList<QString> alfabeto;
    QString estadoInicial;
    bool tieneEstadoInicial;
    LinkedList<QString> estadosFinales;
    HashTable<QString> transiciones;
    LinkedList<QString> conflictosTransicion; // claves con mas de un destino distinto
};

#endif // AUTOMATA_H
