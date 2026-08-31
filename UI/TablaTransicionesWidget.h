#ifndef TABLATRANSICIONESWIDGET_H
#define TABLATRANSICIONESWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include "../EstructurasDeDatos/LinkedList.h"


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


    QString ObtenerDestino(int fila, int columna) const;

signals:
    void EstructuraModificada();

private:
    QTableWidget* tabla;
};

#endif // TABLATRANSICIONESWIDGET_H
