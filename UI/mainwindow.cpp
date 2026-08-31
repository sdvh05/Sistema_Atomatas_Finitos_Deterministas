#include "MainWindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Sistema de Automatas Finitos Deterministas");
    resize(1150, 850);

    pestanas = new QTabWidget(this);

    panelUnion = new PanelUnion(this);
    pestanas->addTab(panelUnion, "Automata");

    panelProbarCadena = new PanelProbarCadena(this);
    pestanas->addTab(panelProbarCadena, "Probar Cadena");

    connect(panelUnion, &PanelUnion::Automata1Actualizado, panelProbarCadena, &PanelProbarCadena::ActualizarAutomata1);
    connect(panelUnion, &PanelUnion::Automata2Actualizado, panelProbarCadena, &PanelProbarCadena::ActualizarAutomata2);

    connect(panelUnion, &PanelUnion::UnionValidaCreada, this, [this]()
    {
        panelProbarCadena->ConfigurarModoTriple(panelUnion->ObtenerAutomata1(), panelUnion->ObtenerAutomata2(),
                                                 panelUnion->ObtenerAutomataUnion());
    });

    setCentralWidget(pestanas);
}
