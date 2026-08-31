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
    void ActualizarAutomata1(const Automata& automata);
    void ActualizarAutomata2(const Automata& automata);
    void ConfigurarModoTriple(const Automata& automata1, const Automata& automata2, const Automata& automataUnion);

private slots:
    void OnEvaluarClicked();

private:
    bool hayAutomata1;
    bool hayAutomata2;
    bool hayUnion;

    Automata automata1;
    Automata automata2;
    Automata automataUnion;

    QLabel* etiquetaEstadoAutomata;
    QLineEdit* campoCadena;
    QPushButton* botonEvaluar;

    QLabel* etiquetaVeredictoA1;
    QLabel* etiquetaVeredictoA2;
    QLabel* etiquetaVeredictoPrincipal;

    QString ConstruirTextoTraza(const LinkedList<QString>& traza, const QString& cadena) const;
    void EstablecerVeredicto(QLabel* etiqueta, bool aceptada);
    void MostrarResultadoEnEtiqueta(QLabel* etiqueta, const QString& prefijo, const Automata& automata, const QString& cadena);
    void ActualizarVisibilidad();
};

#endif // PANELPROBARCADENA_H
