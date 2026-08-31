#include "PanelProbarCadena.h"
#include "../Modelo/EvaluadorCadena.h"
#include "../Modelo/EvaluadorTriple.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>

PanelProbarCadena::PanelProbarCadena(QWidget* parent)
    : QWidget(parent), modoTriple(false), hayAutomata(false)
{
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);

    etiquetaEstadoAutomata = new QLabel("Aun no hay ningun automata valido. Crea uno en la pestaña 'Automata'.", this);
    etiquetaEstadoAutomata->setWordWrap(true);
    layoutPrincipal->addWidget(etiquetaEstadoAutomata);

    QHBoxLayout* layoutEntrada = new QHBoxLayout();
    campoCadena = new QLineEdit(this);
    campoCadena->setPlaceholderText("Escribe una cadena, ej: abba");
    botonEvaluar = new QPushButton("Evaluar", this);
    botonEvaluar->setEnabled(false);
    layoutEntrada->addWidget(campoCadena);
    layoutEntrada->addWidget(botonEvaluar);
    layoutPrincipal->addLayout(layoutEntrada);

    connect(botonEvaluar, &QPushButton::clicked, this, &PanelProbarCadena::OnEvaluarClicked);
    connect(campoCadena, &QLineEdit::returnPressed, this, &PanelProbarCadena::OnEvaluarClicked);

    QFont fuenteVeredicto;
    fuenteVeredicto.setBold(true);
    fuenteVeredicto.setPointSize(fuenteVeredicto.pointSize() + 2);

    // Cada una de estas 3 etiquetas es MULTILINEA: en modo triple muestra
    // "AUTOMATA N  VEREDICTO" en la primera linea y la traza completa
    // ("q0 -> q1 -> ...") en la segunda, todo dentro del mismo QLabel
    // (QLabel interpreta '\n' como salto de linea aunque no sea rich text).
    etiquetaVeredictoA1 = new QLabel("", this);
    etiquetaVeredictoA1->setFont(fuenteVeredicto);
    etiquetaVeredictoA1->setWordWrap(true);
    etiquetaVeredictoA1->setVisible(false);
    layoutPrincipal->addWidget(etiquetaVeredictoA1);

    etiquetaVeredictoA2 = new QLabel("", this);
    etiquetaVeredictoA2->setFont(fuenteVeredicto);
    etiquetaVeredictoA2->setWordWrap(true);
    etiquetaVeredictoA2->setVisible(false);
    layoutPrincipal->addWidget(etiquetaVeredictoA2);

    etiquetaVeredictoPrincipal = new QLabel("", this);
    etiquetaVeredictoPrincipal->setFont(fuenteVeredicto);
    etiquetaVeredictoPrincipal->setWordWrap(true);
    layoutPrincipal->addWidget(etiquetaVeredictoPrincipal);

    // Solo se usa en modo SIMPLE (un unico automata) -- en modo triple la
    // traza de cada automata ya va embebida dentro de su propia etiqueta
    // de veredicto (arriba), asi que esta se oculta.
    etiquetaTraza = new QLabel("", this);
    etiquetaTraza->setWordWrap(true);
    layoutPrincipal->addWidget(etiquetaTraza);

    layoutPrincipal->addStretch();
    setLayout(layoutPrincipal);
}

void PanelProbarCadena::ActualizarAutomata(const Automata& automata)
{
    // Solo actualiza el modo simple si NO estamos ya en modo triple -- una
    // vez que existe una union valida, esa es la vista mas completa y no
    // queremos que un automata suelto la reemplace por accidente.
    if (modoTriple)
    {
        return;
    }

    automataSimple = automata;
    hayAutomata = true;
    botonEvaluar->setEnabled(true);
    etiquetaEstadoAutomata->setText("Automata listo. Escribe una cadena y presiona Evaluar.");
    etiquetaVeredictoA1->setVisible(false);
    etiquetaVeredictoA2->setVisible(false);
    etiquetaTraza->setVisible(true);
}

void PanelProbarCadena::ConfigurarModoTriple(const Automata& automata1, const Automata& automata2, const Automata& automataUnion)
{
    modoTriple = true;
    automata1Guardado = automata1;
    automata2Guardado = automata2;
    automataUnionGuardado = automataUnion;
    hayAutomata = true;

    botonEvaluar->setEnabled(true);
    etiquetaEstadoAutomata->setText("Union lista. Escribe una cadena para ver el veredicto y la traza en Automata 1, Automata 2 y la Union.");
    etiquetaVeredictoA1->setVisible(true);
    etiquetaVeredictoA2->setVisible(true);
    etiquetaTraza->setVisible(false); // la traza de cada uno ya va embebida arriba
    etiquetaTraza->setText("");
}

QString PanelProbarCadena::ConstruirTextoTraza(const LinkedList<QString>& traza) const
{
    QString texto;
    Node<QString>* actual = traza.GetFirstNode();
    while (actual != nullptr)
    {
        texto += actual->Value;
        if (actual->Next != nullptr)
        {
            texto += "  ->  ";
        }
        actual = actual->Next;
    }
    return texto;
}

void PanelProbarCadena::EstablecerVeredicto(QLabel* etiqueta, bool aceptada)
{
    if (aceptada)
    {
        etiqueta->setText(etiqueta->property("prefijo").toString() + "ACEPTADA");
        etiqueta->setStyleSheet("color: green;");
    }
    else
    {
        etiqueta->setText(etiqueta->property("prefijo").toString() + "RECHAZADA");
        etiqueta->setStyleSheet("color: red;");
    }
}

void PanelProbarCadena::OnEvaluarClicked()
{
    if (!hayAutomata)
    {
        return;
    }

    QString cadena = campoCadena->text();

    if (!modoTriple)
    {
        ResultadoEvaluacion resultado = EvaluadorCadena::Evaluar(automataSimple, cadena);

        if (!resultado.SimbolosValidos)
        {
            etiquetaVeredictoPrincipal->setText("Simbolo invalido: '" + resultado.SimboloInvalido + "' no pertenece al alfabeto.");
            etiquetaVeredictoPrincipal->setStyleSheet("color: orange;");
            etiquetaTraza->setText("");
            return;
        }

        etiquetaVeredictoPrincipal->setProperty("prefijo", "Veredicto: ");
        EstablecerVeredicto(etiquetaVeredictoPrincipal, resultado.Aceptada);
        etiquetaTraza->setText("Traza: " + ConstruirTextoTraza(resultado.Traza));
        return;
    }

    // --- Modo triple: se evalua la MISMA cadena por separado en cada
    // automata (los 3 comparten alfabeto, ya lo garantiza OperacionUnion),
    // y cada resultado trae su propia traza -- eso es lo que permite
    // mostrar "AUTOMATA 1 ACEPTADA / a -> b -> a" como bloques independientes.
    ResultadoEvaluacion r1 = EvaluadorCadena::Evaluar(automata1Guardado, cadena);
    ResultadoEvaluacion r2 = EvaluadorCadena::Evaluar(automata2Guardado, cadena);
    ResultadoEvaluacion rUnion = EvaluadorCadena::Evaluar(automataUnionGuardado, cadena);

    if (!rUnion.SimbolosValidos)
    {
        etiquetaVeredictoPrincipal->setText("Simbolo invalido: '" + rUnion.SimboloInvalido + "' no pertenece al alfabeto.");
        etiquetaVeredictoPrincipal->setStyleSheet("color: orange;");
        etiquetaVeredictoA1->setText("");
        etiquetaVeredictoA2->setText("");
        return;
    }

    etiquetaVeredictoA1->setProperty("prefijo", "AUTOMATA 1  ");
    EstablecerVeredicto(etiquetaVeredictoA1, r1.Aceptada);
    etiquetaVeredictoA1->setText(etiquetaVeredictoA1->text() + "\n" + ConstruirTextoTraza(r1.Traza));

    etiquetaVeredictoA2->setProperty("prefijo", "AUTOMATA 2  ");
    EstablecerVeredicto(etiquetaVeredictoA2, r2.Aceptada);
    etiquetaVeredictoA2->setText(etiquetaVeredictoA2->text() + "\n" + ConstruirTextoTraza(r2.Traza));

    etiquetaVeredictoPrincipal->setProperty("prefijo", "UNION (A1 U A2)  ");
    EstablecerVeredicto(etiquetaVeredictoPrincipal, rUnion.Aceptada);
    etiquetaVeredictoPrincipal->setText(etiquetaVeredictoPrincipal->text() + "\n" + ConstruirTextoTraza(rUnion.Traza));
}
