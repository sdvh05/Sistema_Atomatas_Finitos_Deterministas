#ifndef PANELPROBARCADENA_H
#define PANELPROBARCADENA_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "../Modelo/Automata.h"
#include "../EstructurasDeDatos/LinkedList.h"


class PanelProbarCadena : public QWidget
{
    Q_OBJECT

public:
    explicit PanelProbarCadena(QWidget* parent = nullptr);

public slots:
    void ActualizarAutomata(const Automata& automata);
    void ConfigurarModoTriple(const Automata& automata1, const Automata& automata2, const Automata& automataUnion);

private slots:
    void OnEvaluarClicked();

private:
    bool modoTriple;

    Automata automataSimple;
    Automata automata1Guardado;
    Automata automata2Guardado;
    Automata automataUnionGuardado;
    bool hayAutomata;

    QLabel* etiquetaEstadoAutomata;
    QLineEdit* campoCadena;
    QPushButton* botonEvaluar;

    QLabel* etiquetaVeredictoA1;
    QLabel* etiquetaVeredictoA2;
    QLabel* etiquetaVeredictoPrincipal;
    QLabel* etiquetaTraza;

    QString ConstruirTextoTraza(const LinkedList<QString>& traza) const;
    void EstablecerVeredicto(QLabel* etiqueta, bool aceptada);
};

#endif // PANELPROBARCADENA_H
