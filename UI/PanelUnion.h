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

// Modulo 2 en la UI: dos PanelEntradaAutomata (reutilizados tal cual, sin
// duplicar codigo) para cargar Automata 1 y Automata 2, un boton que llama
// a OperacionUnion::Unir, y el resultado mostrado como tabla de
// transiciones (solo lectura) + resumen de componentes + diagrama.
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
    // Se emite cuando Automata 1 O Automata 2 se crea/actualiza valido,
    // aunque todavia no se calcule la union -- asi "Probar Cadena" puede
    // trabajar en modo simple contra el que sea que ya este listo, sin
    // necesitar una pestaña de "Validar" por separado.
    void AutomataIndividualCreado(const Automata& automata);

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
