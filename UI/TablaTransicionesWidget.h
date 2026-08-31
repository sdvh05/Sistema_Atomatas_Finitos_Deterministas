#ifndef TABLATRANSICIONESWIDGET_H
#define TABLATRANSICIONESWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include "../EstructurasDeDatos/LinkedList.h"

// Widget reutilizable: SOLO la tabla dinamica de transiciones
// (filas = estados, columnas = simbolos). No sabe nada de estado inicial,
// finales, ni de crear el Automata -- eso vive en PanelEntradaAutomata,
// que compone esta tabla junto con esos otros controles.
//
// Nota de diseno: QTableWidget es el widget nativo de Qt para mostrar una
// tabla en pantalla -- eso es la capa de UI, no una estructura de datos
// del automata (la restriccion del proyecto aplica a como se representan
// estados/alfabeto/transiciones en el modelo, no a los widgets graficos).
// Por eso, al exponer datos hacia afuera (para construir el Automata),
// esta clase devuelve nuestras propias LinkedList<QString>, no QStringList.
class TablaTransicionesWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TablaTransicionesWidget(QWidget* parent = nullptr);

    void AgregarEstado(const QString& nombreEstado);
    void AgregarSimbolo(const QString& simbolo);
    bool EliminarUltimoEstado();
    bool EliminarUltimoSimbolo();

    int CantidadEstados() const;
    int CantidadSimbolos() const;

    LinkedList<QString> ObtenerEstados() const;
    LinkedList<QString> ObtenerAlfabeto() const;

    // Contenido de la celda (fila=estado, columna=simbolo).
    // Cadena vacia si el usuario aun no la ha llenado.
    QString ObtenerDestino(int fila, int columna) const;

signals:
    // Se emite cuando cambia el numero de filas/columnas (para que
    // PanelEntradaAutomata refresque el combo de inicial y los checkboxes
    // de finales, sin que esta clase necesite saber que existen).
    void EstructuraModificada();

private:
    QTableWidget* tabla;
};

#endif // TABLATRANSICIONESWIDGET_H
