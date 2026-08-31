#ifndef PANELPROBARCADENA_H
#define PANELPROBARCADENA_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "../Modelo/Automata.h"
#include "../EstructurasDeDatos/LinkedList.h"

// Panel para probar una cadena. Tiene 2 modos:
//  - Simple: contra el ultimo automata valido de la pestaña "Validar Automata".
//  - Triple: contra Automata 1, Automata 2 y su Union (una vez que la
//    pestaña "Union" calculo una union valida) -- el "veredicto de
//    aceptacion triple" que pide la especificacion.
// El modo triple, al activarse, reemplaza al modo simple (MainWindow decide
// cuando llamar a cada uno segun lo que el usuario haya hecho).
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

    QLabel* etiquetaVeredictoA1; // oculto en modo simple
    QLabel* etiquetaVeredictoA2; // oculto en modo simple
    QLabel* etiquetaVeredictoPrincipal; // "Veredicto" en modo simple, "Union (A1 OR A2)" en modo triple
    QLabel* etiquetaTraza;

    QString ConstruirTextoTraza(const LinkedList<QString>& traza) const;
    void EstablecerVeredicto(QLabel* etiqueta, bool aceptada);
};

#endif // PANELPROBARCADENA_H
