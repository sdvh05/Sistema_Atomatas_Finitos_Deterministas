#ifndef PANELENTRADAAUTOMATA_H
#define PANELENTRADAAUTOMATA_H

#include <QWidget>
#include <QComboBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QListWidget>
#include <QCheckBox>
#include <QLabel>
#include "TablaTransicionesWidget.h"
#include "../Modelo/Automata.h"
#include "../Modelo/ResultadoValidacion.h"


class PanelEntradaAutomata : public QWidget
{
    Q_OBJECT

public:
    explicit PanelEntradaAutomata(const QString& titulo, QWidget* parent = nullptr);

    bool TieneAutomataValido() const;
    const Automata& ObtenerAutomataValido() const;

signals:
    void AutomataValidoCreado();

private slots:
    void OnAgregarEstadoClicked();
    void OnAgregarSimboloClicked();
    void OnQuitarEstadoClicked();
    void OnQuitarSimboloClicked();
    void OnCrearAutomataClicked();
    void OnEstructuraModificada();
    void OnVerDiagramaClicked();

private:
    TablaTransicionesWidget* tabla;
    QComboBox* comboEstadoInicial;
    QGroupBox* grupoFinales;
    QVBoxLayout* layoutFinales;
    QListWidget* listaResultado;
    class QPushButton* botonVerDiagrama;

    Automata automataActual;
    bool hayAutomataValido;

    void ActualizarComboInicial();
    void ActualizarCheckboxesFinales();
    void MostrarResultadoValidacion(const ResultadoValidacion& resultado);


    LinkedList<QString> ObtenerEstadosFinalesMarcados() const;
};

#endif // PANELENTRADAAUTOMATA_H
