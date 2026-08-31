#include "TablaTransicionesWidget.h"
#include <QVBoxLayout>
#include <QHeaderView>

TablaTransicionesWidget::TablaTransicionesWidget(QWidget* parent)
    : QWidget(parent)
{
    tabla = new QTableWidget(0, 0, this);
    tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla->setSelectionMode(QAbstractItemView::NoSelection);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(tabla);
    setLayout(layout);
}

void TablaTransicionesWidget::AgregarEstado(const QString& nombreEstado)
{
    int fila = tabla->rowCount();
    tabla->insertRow(fila);
    tabla->setVerticalHeaderItem(fila, new QTableWidgetItem(nombreEstado));

    for (int columna = 0; columna < tabla->columnCount(); columna++)
    {
        tabla->setItem(fila, columna, new QTableWidgetItem(""));
    }

    tabla->resizeRowsToContents();
    emit EstructuraModificada();
}

void TablaTransicionesWidget::AgregarSimbolo(const QString& simbolo)
{
    int columna = tabla->columnCount();
    tabla->insertColumn(columna);
    tabla->setHorizontalHeaderItem(columna, new QTableWidgetItem(simbolo));

    for (int fila = 0; fila < tabla->rowCount(); fila++)
    {
        tabla->setItem(fila, columna, new QTableWidgetItem(""));
    }

    tabla->horizontalHeader()->resizeSections(QHeaderView::Stretch);
    emit EstructuraModificada();
}

bool TablaTransicionesWidget::EliminarUltimoEstado()
{
    if (tabla->rowCount() == 0)
    {
        return false;
    }
    tabla->removeRow(tabla->rowCount() - 1);
    tabla->resizeRowsToContents();
    emit EstructuraModificada();
    return true;
}

bool TablaTransicionesWidget::EliminarUltimoSimbolo()
{
    if (tabla->columnCount() == 0)
    {
        return false;
    }
    tabla->removeColumn(tabla->columnCount() - 1);
    // Qt no siempre recalcula el ancho de las columnas restantes al hacer
    // removeColumn con modo Stretch -- forzamos el recalculo explicitamente,
    // si no la columna eliminada deja un espacio vacio "fantasma".
    tabla->horizontalHeader()->resizeSections(QHeaderView::Stretch);
    emit EstructuraModificada();
    return true;
}

int TablaTransicionesWidget::CantidadEstados() const
{
    return tabla->rowCount();
}

int TablaTransicionesWidget::CantidadSimbolos() const
{
    return tabla->columnCount();
}

LinkedList<QString> TablaTransicionesWidget::ObtenerEstados() const
{
    LinkedList<QString> estados;
    for (int fila = 0; fila < tabla->rowCount(); fila++)
    {
        QTableWidgetItem* item = tabla->verticalHeaderItem(fila);
        estados.Add(item != nullptr ? item->text() : QString(""));
    }
    return estados;
}

LinkedList<QString> TablaTransicionesWidget::ObtenerAlfabeto() const
{
    LinkedList<QString> alfabeto;
    for (int columna = 0; columna < tabla->columnCount(); columna++)
    {
        QTableWidgetItem* item = tabla->horizontalHeaderItem(columna);
        alfabeto.Add(item != nullptr ? item->text() : QString(""));
    }
    return alfabeto;
}

QString TablaTransicionesWidget::ObtenerDestino(int fila, int columna) const
{
    QTableWidgetItem* item = tabla->item(fila, columna);
    return item != nullptr ? item->text() : QString("");
}
