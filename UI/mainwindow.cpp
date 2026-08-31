#include "MainWindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Sistema de Automatas Finitos Deterministas");
    resize(1150, 850); // mas grande: el panel "Automata" ahora aloja 2 automatas completos + resultado de union

    pestanas = new QTabWidget(this);

    panelUnion = new PanelUnion(this);
    pestanas->addTab(panelUnion, "Automata");

    panelProbarCadena = new PanelProbarCadena(this);
    pestanas->addTab(panelProbarCadena, "Probar Cadena");

    // Modo simple: se activa con Automata 1 O Automata 2, lo que este listo
    // primero (no hace falta calcular la union para poder probar cadenas).
    connect(panelUnion, &PanelUnion::AutomataIndividualCreado, panelProbarCadena, &PanelProbarCadena::ActualizarAutomata);

    // Modo triple: se activa en cuanto se calcula una union valida, y
    // reemplaza al modo simple (vista mas completa: A1, A2 y Union).
    connect(panelUnion, &PanelUnion::UnionValidaCreada, this, [this]()
    {
        panelProbarCadena->ConfigurarModoTriple(panelUnion->ObtenerAutomata1(), panelUnion->ObtenerAutomata2(),
                                                 panelUnion->ObtenerAutomataUnion());
    });

    setCentralWidget(pestanas);
}
