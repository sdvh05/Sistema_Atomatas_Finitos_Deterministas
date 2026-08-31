#include "PanelProbarCadena.h"
#include "../Modelo/EvaluadorCadena.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>

PanelProbarCadena::PanelProbarCadena(QWidget* parent)
    : QWidget(parent), hayAutomata1(false), hayAutomata2(false), hayUnion(false)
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

    // Las 3 etiquetas son MULTILINEA: primera linea el veredicto, segunda
    // linea la traza completa (embebidas juntas en el mismo QLabel).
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
    etiquetaVeredictoPrincipal->setVisible(false);
    layoutPrincipal->addWidget(etiquetaVeredictoPrincipal);

    layoutPrincipal->addStretch();
    setLayout(layoutPrincipal);
}

void PanelProbarCadena::ActualizarAutomata1(const Automata& automata)
{
    automata1 = automata;
    hayAutomata1 = true;
    ActualizarVisibilidad();
}

void PanelProbarCadena::ActualizarAutomata2(const Automata& automata)
{
    automata2 = automata;
    hayAutomata2 = true;
    ActualizarVisibilidad();
}

void PanelProbarCadena::ConfigurarModoTriple(const Automata& automataUno, const Automata& automataDos, const Automata& automataUnionRecibida)
{
    automata1 = automataUno;
    automata2 = automataDos;
    automataUnion = automataUnionRecibida;
    hayAutomata1 = true;
    hayAutomata2 = true;
    hayUnion = true;
    ActualizarVisibilidad();
}

// Decide, segun cuantos automatas hay disponibles
void PanelProbarCadena::ActualizarVisibilidad()
{
    bool algunoDisponible = hayAutomata1 || hayAutomata2 || hayUnion;
    botonEvaluar->setEnabled(algunoDisponible);

    if (hayUnion)
    {
        etiquetaVeredictoA1->setVisible(true);
        etiquetaVeredictoA2->setVisible(true);
        etiquetaVeredictoPrincipal->setVisible(true);
        etiquetaEstadoAutomata->setText("Union lista. Escribe una cadena para ver el veredicto y la traza en Automata 1, Automata 2 y la Union.");
    }
    else if (hayAutomata1 && hayAutomata2)
    {
        etiquetaVeredictoA1->setVisible(true);
        etiquetaVeredictoA2->setVisible(true);
        etiquetaVeredictoPrincipal->setVisible(false);
        etiquetaEstadoAutomata->setText("Automata 1 y Automata 2 listos (union aun no calculada). Escribe una cadena para ver el veredicto de cada uno.");
    }
    else if (hayAutomata1 || hayAutomata2)
    {
        etiquetaVeredictoA1->setVisible(false);
        etiquetaVeredictoA2->setVisible(false);
        etiquetaVeredictoPrincipal->setVisible(true);
        etiquetaEstadoAutomata->setText(QString("Automata %1 listo. Escribe una cadena y presiona Evaluar.").arg(hayAutomata1 ? "1" : "2"));
    }
    else
    {
        etiquetaVeredictoA1->setVisible(false);
        etiquetaVeredictoA2->setVisible(false);
        etiquetaVeredictoPrincipal->setVisible(false);
        etiquetaEstadoAutomata->setText("Aun no hay ningun automata valido. Crea uno en la pestaña 'Automata'.");
    }
}

QString PanelProbarCadena::ConstruirTextoTraza(const LinkedList<QString>& traza, const QString& cadena) const
{
 // ESTADO -(ALFABETO)-> ESTADO
    QString texto;
    int indice = 0;
    Node<QString>* actual = traza.GetFirstNode();

    while (actual != nullptr)
    {
        if (indice == 0)
        {
            texto += actual->Value;
        }
        else
        {
            QString simbolo = (indice - 1 < cadena.length()) ? QString(cadena.at(indice - 1)) : QString("?");
            texto += " -(\"" + simbolo + "\")-> " + actual->Value;
        }

        indice++;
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

void PanelProbarCadena::MostrarResultadoEnEtiqueta(QLabel* etiqueta, const QString& prefijo, const Automata& automataAEvaluar, const QString& cadena)
{
    ResultadoEvaluacion resultado = EvaluadorCadena::Evaluar(automataAEvaluar, cadena);
    etiqueta->setProperty("prefijo", prefijo);

    if (!resultado.SimbolosValidos)
    {
        etiqueta->setText(prefijo + "simbolo invalido: '" + resultado.SimboloInvalido + "'");
        etiqueta->setStyleSheet("color: orange;");
        return;
    }

    EstablecerVeredicto(etiqueta, resultado.Aceptada);
    etiqueta->setText(etiqueta->text() + "\n" + ConstruirTextoTraza(resultado.Traza, cadena));
}

void PanelProbarCadena::OnEvaluarClicked()
{
    QString cadena = campoCadena->text();

    if (hayUnion)
    {
        MostrarResultadoEnEtiqueta(etiquetaVeredictoA1, "AUTOMATA 1  ", automata1, cadena);
        MostrarResultadoEnEtiqueta(etiquetaVeredictoA2, "AUTOMATA 2  ", automata2, cadena);
        MostrarResultadoEnEtiqueta(etiquetaVeredictoPrincipal, "UNION (A1 U A2)  ", automataUnion, cadena);
    }
    else if (hayAutomata1 && hayAutomata2)
    {
        MostrarResultadoEnEtiqueta(etiquetaVeredictoA1, "AUTOMATA 1  ", automata1, cadena);
        MostrarResultadoEnEtiqueta(etiquetaVeredictoA2, "AUTOMATA 2  ", automata2, cadena);
    }
    else if (hayAutomata1)
    {
        MostrarResultadoEnEtiqueta(etiquetaVeredictoPrincipal, "AUTOMATA 1  ", automata1, cadena);
    }
    else if (hayAutomata2)
    {
        MostrarResultadoEnEtiqueta(etiquetaVeredictoPrincipal, "AUTOMATA 2  ", automata2, cadena);
    }
}
