#ifndef AUTOMATAGRAPHWIDGET_H
#define AUTOMATAGRAPHWIDGET_H

#include <QWidget>
#include <QPainter>
#include "../Modelo/Automata.h"
#include "../EstructurasDeDatos/LinkedList.h"

// Posicion calculada para un estado dentro del layout circular.
struct PosicionEstado
{
    QString nombre;
    QPointF centro;
};

// Una flecha visual entre dos estados, con la etiqueta acumulada de TODOS
// los simbolos que comparten ese mismo par origen->destino (para no dibujar
// varias flechas superpuestas cuando hay mas de un simbolo entre los
// mismos dos estados).
struct AristaVisual
{
    QString origen;
    QString destino;
    QString etiqueta;
};

// Dibuja el automata: estados como circulos (doble circulo si es de
// aceptacion), una flecha de "entrada" apuntando al estado inicial, y
// flechas dirigidas por cada transicion (con auto-bucle para origen==destino).
class AutomataGraphWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AutomataGraphWidget(QWidget* parent = nullptr);

    void MostrarAutomata(const Automata& automata);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Automata automataActual;
    bool hayAutomata;

    static const int RadioEstado = 28;

    LinkedList<PosicionEstado> CalcularPosiciones(int anchoWidget, int altoWidget) const;
    LinkedList<AristaVisual> AgruparTransiciones() const;
    QPointF ObtenerCentro(const LinkedList<PosicionEstado>& posiciones, const QString& nombreEstado) const;

    void DibujarEstado(QPainter& painter, const QPointF& centro, const QString& nombre, bool esFinal);
    void DibujarFlechaEntreCirculos(QPainter& painter, const QPointF& centroOrigen, const QPointF& centroDestino, const QString& etiqueta);
    void DibujarAutoBucle(QPainter& painter, const QPointF& centro, const QString& etiqueta);
    void DibujarCabezaFlecha(QPainter& painter, const QPointF& punta, const QPointF& direccionDesde);
    void DibujarFlechaEntrada(QPainter& painter, const QPointF& centroInicial);
};

#endif // AUTOMATAGRAPHWIDGET_H
