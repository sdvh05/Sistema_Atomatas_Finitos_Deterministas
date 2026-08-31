#include "PanelEntradaAutomata.h"
#include "../Modelo/ValidadorDFA.h"
#include "AutomataGraphWidget.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QInputDialog>
#include <QMessageBox>
#include <QDialog>
#include <QVBoxLayout>

PanelEntradaAutomata::PanelEntradaAutomata(const QString& titulo, QWidget* parent)
    : QWidget(parent), hayAutomataValido(false)
{
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);

    QLabel* etiquetaTitulo = new QLabel(titulo, this);
    QFont fuenteTitulo = etiquetaTitulo->font();
    fuenteTitulo.setBold(true);
    fuenteTitulo.setPointSize(fuenteTitulo.pointSize() + 2);
    etiquetaTitulo->setFont(fuenteTitulo);
    layoutPrincipal->addWidget(etiquetaTitulo);

    // --- Fila de botones para agregar/quitar estados y simbolos ---
    QHBoxLayout* layoutBotonesEstructura = new QHBoxLayout();
    QPushButton* botonAgregarEstado = new QPushButton("+ Estado", this);
    QPushButton* botonQuitarEstado = new QPushButton("- Estado", this);
    QPushButton* botonAgregarSimbolo = new QPushButton("+ Simbolo", this);
    QPushButton* botonQuitarSimbolo = new QPushButton("- Simbolo", this);
    layoutBotonesEstructura->addWidget(botonAgregarEstado);
    layoutBotonesEstructura->addWidget(botonQuitarEstado);
    layoutBotonesEstructura->addWidget(botonAgregarSimbolo);
    layoutBotonesEstructura->addWidget(botonQuitarSimbolo);
    layoutBotonesEstructura->addStretch();
    layoutPrincipal->addLayout(layoutBotonesEstructura);

    connect(botonAgregarEstado, &QPushButton::clicked, this, &PanelEntradaAutomata::OnAgregarEstadoClicked);
    connect(botonQuitarEstado, &QPushButton::clicked, this, &PanelEntradaAutomata::OnQuitarEstadoClicked);
    connect(botonAgregarSimbolo, &QPushButton::clicked, this, &PanelEntradaAutomata::OnAgregarSimboloClicked);
    connect(botonQuitarSimbolo, &QPushButton::clicked, this, &PanelEntradaAutomata::OnQuitarSimboloClicked);

    // --- La tabla dinamica en si: se lleva la mayor parte del espacio
    // vertical relativo del panel -- es lo que mas necesita crecer cuando
    // hay varios estados/simbolos.
    tabla = new TablaTransicionesWidget(this);
    layoutPrincipal->addWidget(tabla, 4);
    connect(tabla, &TablaTransicionesWidget::EstructuraModificada, this, &PanelEntradaAutomata::OnEstructuraModificada);

    // --- Estado inicial y estados finales, lado a lado ---
    QHBoxLayout* layoutInicialFinales = new QHBoxLayout();

    QVBoxLayout* layoutInicial = new QVBoxLayout();
    layoutInicial->addWidget(new QLabel("Estado inicial:", this));
    comboEstadoInicial = new QComboBox(this);
    layoutInicial->addWidget(comboEstadoInicial);
    layoutInicial->addStretch();
    layoutInicialFinales->addLayout(layoutInicial);

    grupoFinales = new QGroupBox("Estados de aceptacion", this);
    layoutFinales = new QVBoxLayout();
    grupoFinales->setLayout(layoutFinales);
    layoutInicialFinales->addWidget(grupoFinales);

    layoutPrincipal->addLayout(layoutInicialFinales);

    // --- Boton crear + boton diagrama + resultado ---
    QHBoxLayout* layoutBotonesAccion = new QHBoxLayout();
    QPushButton* botonCrear = new QPushButton("Crear Automata", this);
    botonVerDiagrama = new QPushButton("Ver Diagrama", this);
    botonVerDiagrama->setEnabled(false); // solo se habilita tras crear un automata VALIDO
    layoutBotonesAccion->addWidget(botonCrear);
    layoutBotonesAccion->addWidget(botonVerDiagrama);
    layoutPrincipal->addLayout(layoutBotonesAccion);

    connect(botonCrear, &QPushButton::clicked, this, &PanelEntradaAutomata::OnCrearAutomataClicked);
    connect(botonVerDiagrama, &QPushButton::clicked, this, &PanelEntradaAutomata::OnVerDiagramaClicked);

    layoutPrincipal->addWidget(new QLabel("Resultado de validacion:", this));
    listaResultado = new QListWidget(this);
    layoutPrincipal->addWidget(listaResultado, 1);

    setLayout(layoutPrincipal);
}

void PanelEntradaAutomata::OnAgregarEstadoClicked()
{
    bool ok = false;
    QString nombre = QInputDialog::getText(this, "Agregar estado", "Nombre del estado:", QLineEdit::Normal, "", &ok);

    if (!ok || nombre.trimmed().isEmpty())
    {
        return;
    }

    nombre = nombre.trimmed();

    if (tabla->ObtenerEstados().Contains(nombre))
    {
        QMessageBox::warning(this, "Estado duplicado", "Ya existe un estado llamado '" + nombre + "'.");
        return;
    }

    tabla->AgregarEstado(nombre);
}

void PanelEntradaAutomata::OnAgregarSimboloClicked()
{
    bool ok = false;
    QString simbolo = QInputDialog::getText(this, "Agregar simbolo", "Simbolo del alfabeto:", QLineEdit::Normal, "", &ok);

    if (!ok || simbolo.trimmed().isEmpty())
    {
        return;
    }

    simbolo = simbolo.trimmed();

    if (tabla->ObtenerAlfabeto().Contains(simbolo))
    {
        QMessageBox::warning(this, "Simbolo duplicado", "Ya existe el simbolo '" + simbolo + "' en el alfabeto.");
        return;
    }

    tabla->AgregarSimbolo(simbolo);
}

void PanelEntradaAutomata::OnQuitarEstadoClicked()
{
    tabla->EliminarUltimoEstado();
}

void PanelEntradaAutomata::OnQuitarSimboloClicked()
{
    tabla->EliminarUltimoSimbolo();
}

void PanelEntradaAutomata::OnEstructuraModificada()
{
    ActualizarComboInicial();
    ActualizarCheckboxesFinales();
}

void PanelEntradaAutomata::ActualizarComboInicial()
{
    QString seleccionPrevia = comboEstadoInicial->currentText();

    comboEstadoInicial->clear();

    LinkedList<QString> estados = tabla->ObtenerEstados();
    Node<QString>* actual = estados.GetFirstNode();
    while (actual != nullptr)
    {
        comboEstadoInicial->addItem(actual->Value);
        actual = actual->Next;
    }

    int indicePrevio = comboEstadoInicial->findText(seleccionPrevia);
    if (indicePrevio >= 0)
    {
        comboEstadoInicial->setCurrentIndex(indicePrevio);
    }
}

void PanelEntradaAutomata::ActualizarCheckboxesFinales()
{
    // Recuerda cuales estaban marcados antes de reconstruir, para no perder
    // la seleccion del usuario cuando solo se agrega/quita OTRO estado.
    LinkedList<QString> marcadosPrevios = ObtenerEstadosFinalesMarcados();

    // Limpia los checkboxes anteriores
    QLayoutItem* item;
    while ((item = layoutFinales->takeAt(0)) != nullptr)
    {
        delete item->widget();
        delete item;
    }

    LinkedList<QString> estados = tabla->ObtenerEstados();
    Node<QString>* actual = estados.GetFirstNode();
    while (actual != nullptr)
    {
        QCheckBox* checkbox = new QCheckBox(actual->Value, grupoFinales);
        if (marcadosPrevios.Contains(actual->Value))
        {
            checkbox->setChecked(true);
        }
        layoutFinales->addWidget(checkbox);
        actual = actual->Next;
    }
}

LinkedList<QString> PanelEntradaAutomata::ObtenerEstadosFinalesMarcados() const
{
    LinkedList<QString> marcados;

    for (int i = 0; i < layoutFinales->count(); i++)
    {
        QWidget* widget = layoutFinales->itemAt(i)->widget();
        QCheckBox* checkbox = qobject_cast<QCheckBox*>(widget);
        if (checkbox != nullptr && checkbox->isChecked())
        {
            marcados.Add(checkbox->text());
        }
    }

    return marcados;
}

void PanelEntradaAutomata::OnCrearAutomataClicked()
{
    hayAutomataValido = false;
    Automata nuevoAutomata;

    LinkedList<QString> estados = tabla->ObtenerEstados();
    LinkedList<QString> alfabeto = tabla->ObtenerAlfabeto();

    if (estados.IsEmpty() || alfabeto.IsEmpty())
    {
        QMessageBox::warning(this, "Datos incompletos", "Agrega al menos un estado y un simbolo antes de crear el automata.");
        return;
    }

    for (int i = 0; i < estados.Count(); i++)
    {
        nuevoAutomata.AgregarEstado(estados.Get(i));
    }

    for (int i = 0; i < alfabeto.Count(); i++)
    {
        nuevoAutomata.AgregarSimbolo(alfabeto.Get(i));
    }

    if (!comboEstadoInicial->currentText().isEmpty())
    {
        nuevoAutomata.EstablecerEstadoInicial(comboEstadoInicial->currentText());
    }

    LinkedList<QString> finales = ObtenerEstadosFinalesMarcados();
    for (int i = 0; i < finales.Count(); i++)
    {
        nuevoAutomata.AgregarEstadoFinal(finales.Get(i));
    }

    // Recorre la tabla completa (estados x alfabeto) cargando cada
    // transicion que el usuario haya llenado.
    for (int fila = 0; fila < estados.Count(); fila++)
    {
        for (int columna = 0; columna < alfabeto.Count(); columna++)
        {
            QString destino = tabla->ObtenerDestino(fila, columna);
            if (!destino.trimmed().isEmpty())
            {
                nuevoAutomata.AgregarTransicion(estados.Get(fila), alfabeto.Get(columna), destino.trimmed());
            }
        }
    }

    ResultadoValidacion resultado = ValidadorDFA::Validar(nuevoAutomata);
    MostrarResultadoValidacion(resultado);

    if (resultado.EsValido())
    {
        automataActual = nuevoAutomata;
        hayAutomataValido = true;
        botonVerDiagrama->setEnabled(true);
        emit AutomataValidoCreado();
    }
    else
    {
        botonVerDiagrama->setEnabled(false);
    }
}

void PanelEntradaAutomata::OnVerDiagramaClicked()
{
    if (!hayAutomataValido)
    {
        return;
    }

    QDialog dialogo(this);
    dialogo.setWindowTitle("Diagrama del Automata");
    dialogo.resize(600, 600);

    QVBoxLayout* layout = new QVBoxLayout(&dialogo);
    AutomataGraphWidget* grafo = new AutomataGraphWidget(&dialogo);
    grafo->MostrarAutomata(automataActual);
    layout->addWidget(grafo);
    dialogo.setLayout(layout);

    dialogo.exec(); // popup modal
}

void PanelEntradaAutomata::MostrarResultadoValidacion(const ResultadoValidacion& resultado)
{
    listaResultado->clear();

    if (resultado.EsValido())
    {
        listaResultado->addItem("Automata valido.");
        return;
    }

    const LinkedList<QString>& errores = resultado.ObtenerErrores();
    Node<QString>* actual = errores.GetFirstNode();
    while (actual != nullptr)
    {
        listaResultado->addItem(actual->Value);
        actual = actual->Next;
    }
}

bool PanelEntradaAutomata::TieneAutomataValido() const
{
    return hayAutomataValido;
}

const Automata& PanelEntradaAutomata::ObtenerAutomataValido() const
{
    return automataActual;
}
