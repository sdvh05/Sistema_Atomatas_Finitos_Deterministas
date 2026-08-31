#include "PanelUnion.h"
#include "AutomataGraphWidget.h"
#include "../Modelo/OperacionUnion.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QDialog>
#include <QScrollArea>
#include <QSplitter>
#include <QHeaderView>

PanelUnion::PanelUnion(QWidget* parent)
    : QWidget(parent), hayUnionValida(false)
{
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);

    // --- Los dos automatas de entrada, APILADOS (no lado a lado) para que
    // cada uno use el ancho completo -- lado a lado la tabla de transiciones
    // de cada uno quedaba a la mitad del ancho y se saturaba rapido al
    // agregar varios estados/simbolos. El splitter permite ademas
    // arrastrar para darle mas alto al que se este llenando.
    QSplitter* splitterEntradas = new QSplitter(Qt::Vertical, this);
    panelA1 = new PanelEntradaAutomata("Automata 1", this);
    panelA2 = new PanelEntradaAutomata("Automata 2", this);
    // Altura minima generosa para cada panel completo: con solo 2-3 estados
    // la tabla interna quedaba aplastada y habia que hacer scroll para
    // apenas verla. Este minimo asegura espacio real para la tabla incluso
    // con pocos estados, y crece mas alla de esto si agregas mas.
    panelA1->setMinimumHeight(420);
    panelA2->setMinimumHeight(420);
    splitterEntradas->addWidget(panelA1);
    splitterEntradas->addWidget(panelA2);
    splitterEntradas->setChildrenCollapsible(false);

    // Relanza el evento de "automata individual valido" de cualquiera de
    // los dos paneles, para que Probar Cadena pueda trabajar en modo
    // simple aunque todavia no se haya calculado ninguna union.
    connect(panelA1, &PanelEntradaAutomata::AutomataValidoCreado, this, [this]()
    {
        emit AutomataIndividualCreado(panelA1->ObtenerAutomataValido());
    });
    connect(panelA2, &PanelEntradaAutomata::AutomataValidoCreado, this, [this]()
    {
        emit AutomataIndividualCreado(panelA2->ObtenerAutomataValido());
    });

    QScrollArea* areaDesplazable = new QScrollArea(this);
    areaDesplazable->setWidget(splitterEntradas);
    areaDesplazable->setWidgetResizable(true);
    layoutPrincipal->addWidget(areaDesplazable, 9); // domina la pantalla: 90% del espacio relativo

    // --- Boton para calcular la union: compacto, no reclama espacio extra ---
    botonCalcularUnion = new QPushButton("Calcular Union", this);
    botonCalcularUnion->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    layoutPrincipal->addWidget(botonCalcularUnion);
    connect(botonCalcularUnion, &QPushButton::clicked, this, &PanelUnion::OnCalcularUnionClicked);

    // --- Resultado: errores, resumen, tabla, boton de diagrama ---
    listaErrores = new QListWidget(this);
    listaErrores->setMaximumHeight(70);
    layoutPrincipal->addWidget(listaErrores);

    etiquetaResumen = new QLabel("", this);
    etiquetaResumen->setWordWrap(true);
    layoutPrincipal->addWidget(etiquetaResumen);

    tablaResultado = new QTableWidget(this);
    tablaResultado->setEditTriggers(QAbstractItemView::NoEditTriggers); // solo lectura: es un resultado
    tablaResultado->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // Los nombres de estado compuesto (ej. "(p0,r0)") son mas largos que un
    // nombre de estado normal -- que el encabezado de fila se ajuste a su
    // contenido en vez de cortarlos.
    tablaResultado->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    tablaResultado->setMinimumHeight(220); // espacio real para ver varias filas sin scroll
    layoutPrincipal->addWidget(tablaResultado, 1); // el resto del espacio (10%): no necesita tanto

    botonVerDiagramaUnion = new QPushButton("Ver Diagrama de la Union", this);
    botonVerDiagramaUnion->setEnabled(false);
    botonVerDiagramaUnion->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    layoutPrincipal->addWidget(botonVerDiagramaUnion);
    connect(botonVerDiagramaUnion, &QPushButton::clicked, this, &PanelUnion::OnVerDiagramaClicked);

    setLayout(layoutPrincipal);
}

void PanelUnion::OnCalcularUnionClicked()
{
    hayUnionValida = false;
    botonVerDiagramaUnion->setEnabled(false);
    listaErrores->clear();
    etiquetaResumen->setText("");
    tablaResultado->clear();
    tablaResultado->setRowCount(0);
    tablaResultado->setColumnCount(0);

    if (!panelA1->TieneAutomataValido() || !panelA2->TieneAutomataValido())
    {
        QMessageBox::warning(this, "Automatas incompletos",
                              "Primero crea un automata VALIDO en cada panel (Automata 1 y Automata 2) antes de calcular la union.");
        return;
    }

    ResultadoValidacion resultado;
    Automata union_ = OperacionUnion::Unir(panelA1->ObtenerAutomataValido(), panelA2->ObtenerAutomataValido(), resultado);

    if (!resultado.EsValido())
    {
        const LinkedList<QString>& errores = resultado.ObtenerErrores();
        Node<QString>* actual = errores.GetFirstNode();
        while (actual != nullptr)
        {
            listaErrores->addItem(actual->Value);
            actual = actual->Next;
        }
        return;
    }

    listaErrores->addItem("Union calculada correctamente.");
    automataUnionActual = union_;
    hayUnionValida = true;
    botonVerDiagramaUnion->setEnabled(true);

    MostrarResumen(union_);
    MostrarTablaResultado(union_);

    emit UnionValidaCreada();
}

QString PanelUnion::ConstruirTextoListaEstados(const LinkedList<QString>& lista) const
{
    QString texto;
    Node<QString>* actual = lista.GetFirstNode();
    while (actual != nullptr)
    {
        texto += actual->Value;
        if (actual->Next != nullptr)
        {
            texto += ", ";
        }
        actual = actual->Next;
    }
    return texto.isEmpty() ? "(ninguno)" : texto;
}

void PanelUnion::MostrarResumen(const Automata& automata)
{
    QString texto;
    texto += "Estados (" + QString::number(automata.ObtenerEstados().Count()) + "): " +
              ConstruirTextoListaEstados(automata.ObtenerEstados()) + "\n";
    texto += "Alfabeto: " + ConstruirTextoListaEstados(automata.ObtenerAlfabeto()) + "\n";
    texto += "Estado inicial: " + automata.ObtenerEstadoInicial() + "\n";
    texto += "Estados de aceptacion: " + ConstruirTextoListaEstados(automata.ObtenerEstadosFinales());

    etiquetaResumen->setText(texto);
}

void PanelUnion::MostrarTablaResultado(const Automata& automata)
{
    const LinkedList<QString>& estados = automata.ObtenerEstados();
    const LinkedList<QString>& alfabeto = automata.ObtenerAlfabeto();

    tablaResultado->setRowCount(estados.Count());
    tablaResultado->setColumnCount(alfabeto.Count());

    for (int columna = 0; columna < alfabeto.Count(); columna++)
    {
        tablaResultado->setHorizontalHeaderItem(columna, new QTableWidgetItem(alfabeto.Get(columna)));
    }

    for (int fila = 0; fila < estados.Count(); fila++)
    {
        QString nombreEstado = estados.Get(fila);
        QString etiquetaFila = nombreEstado;
        if (nombreEstado == automata.ObtenerEstadoInicial())
        {
            etiquetaFila = "-> " + etiquetaFila;
        }
        if (automata.EsFinal(nombreEstado))
        {
            etiquetaFila = "*" + etiquetaFila;
        }
        tablaResultado->setVerticalHeaderItem(fila, new QTableWidgetItem(etiquetaFila));

        for (int columna = 0; columna < alfabeto.Count(); columna++)
        {
            QString destino;
            automata.ObtenerDestino(nombreEstado, alfabeto.Get(columna), destino);
            QTableWidgetItem* item = new QTableWidgetItem(destino);
            item->setTextAlignment(Qt::AlignCenter);
            tablaResultado->setItem(fila, columna, item);
        }
    }

    tablaResultado->resizeRowsToContents();
    tablaResultado->horizontalHeader()->resizeSections(QHeaderView::Stretch);
}

void PanelUnion::OnVerDiagramaClicked()
{
    if (!hayUnionValida)
    {
        return;
    }

    QDialog dialogo(this);
    dialogo.setWindowTitle("Diagrama del Automata Union");
    dialogo.resize(700, 700);

    QVBoxLayout* layout = new QVBoxLayout(&dialogo);
    AutomataGraphWidget* grafo = new AutomataGraphWidget(&dialogo);
    grafo->MostrarAutomata(automataUnionActual);
    layout->addWidget(grafo);
    dialogo.setLayout(layout);

    dialogo.exec();
}

bool PanelUnion::TieneUnionValida() const
{
    return hayUnionValida;
}

const Automata& PanelUnion::ObtenerAutomata1() const
{
    return panelA1->ObtenerAutomataValido();
}

const Automata& PanelUnion::ObtenerAutomata2() const
{
    return panelA2->ObtenerAutomataValido();
}

const Automata& PanelUnion::ObtenerAutomataUnion() const
{
    return automataUnionActual;
}
