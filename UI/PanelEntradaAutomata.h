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

// Panel completo para cargar UN automata: tabla dinamica de transiciones +
// selector de estado inicial + checkboxes de estados finales + boton
// "Crear Automata" (que arma un Modelo::Automata y lo pasa por ValidadorDFA)
// + lista de resultado (exito o errores especificos).
//
// Se disenio para ser reutilizable: la pestaña de Union va a instanciar
// dos de estos (uno por cada automata de entrada) sin duplicar codigo.
class PanelEntradaAutomata : public QWidget
{
    Q_OBJECT

public:
    explicit PanelEntradaAutomata(const QString& titulo, QWidget* parent = nullptr);

    bool TieneAutomataValido() const;
    const Automata& ObtenerAutomataValido() const;

signals:
    // Emitido cada vez que se crea un automata valido -- util para que
    // otra pestaña (ej. Union) sepa que ya hay datos listos para usar.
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
    QVBoxLayout* layoutFinales; // para reconstruir los checkboxes dinamicamente
    QListWidget* listaResultado;
    class QPushButton* botonVerDiagrama;

    Automata automataActual;
    bool hayAutomataValido;

    void ActualizarComboInicial();
    void ActualizarCheckboxesFinales();
    void MostrarResultadoValidacion(const ResultadoValidacion& resultado);

    // Recolecta los nombres de estado marcados como finales, recorriendo
    // los checkboxes generados dinamicamente (busqueda manual, sin filtros
    // nativos de Qt sobre listas de widgets).
    LinkedList<QString> ObtenerEstadosFinalesMarcados() const;
};

#endif // PANELENTRADAAUTOMATA_H
