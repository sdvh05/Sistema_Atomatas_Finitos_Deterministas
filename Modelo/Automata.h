#ifndef AUTOMATA_H
#define AUTOMATA_H

#include <QString>
#include "../EstructurasDeDatos/LinkedList.h"
#include "../EstructurasDeDatos/HashTable.h"

class Automata
{
public:
    Automata();

    void AgregarEstado(const QString& nombreEstado);
    void AgregarSimbolo(const QString& simbolo);
    void EstablecerEstadoInicial(const QString& nombreEstado);
    void AgregarEstadoFinal(const QString& nombreEstado);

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

    static QString ClaveTransicion(const QString& estado, const QString& simbolo);

private:
    LinkedList<QString> estados; //Q
    LinkedList<QString> alfabeto; //  E
    QString estadoInicial; //qo
    bool tieneEstadoInicial;
    LinkedList<QString> estadosFinales; //F
    HashTable<QString> transiciones;
    LinkedList<QString> conflictosTransicion;
};

#endif // AUTOMATA_H
