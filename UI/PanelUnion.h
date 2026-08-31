#ifndef PANELUNION_H
#define PANELUNION_H

#include <QWidget>
#include <QTableWidget>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include "PanelEntradaAutomata.h"
#include "../Modelo/Automata.h"
#include "../EstructurasDeDatos/LinkedList.h"


class PanelUnion : public QWidget
{
    Q_OBJECT

public:
    explicit PanelUnion(QWidget* parent = nullptr);

    bool TieneUnionValida() const;
    const Automata& ObtenerAutomata1() const;
    const Automata& ObtenerAutomata2() const;
    const Automata& ObtenerAutomataUnion() const;

signals:
    void UnionValidaCreada();

    void Automata1Actualizado(const Automata& automata);
    void Automata2Actualizado(const Automata& automata);

private slots:
    void OnCalcularUnionClicked();
    void OnVerDiagramaClicked();

private:
    PanelEntradaAutomata* panelA1;
    PanelEntradaAutomata* panelA2;
    QPushButton* botonCalcularUnion;
    QPushButton* botonVerDiagramaUnion;
    QListWidget* listaErrores;
    QLabel* etiquetaResumen;
    QTableWidget* tablaResultado;

    Automata automataUnionActual;
    bool hayUnionValida;

    void MostrarTablaResultado(const Automata& automata);
    void MostrarResumen(const Automata& automata);
    QString ConstruirTextoListaEstados(const LinkedList<QString>& lista) const;
};

#endif // PANELUNION_H
