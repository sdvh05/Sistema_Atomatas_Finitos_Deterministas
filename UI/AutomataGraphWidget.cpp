#include "AutomataGraphWidget.h"
#include <QPainterPath>
#include <cmath>

AutomataGraphWidget::AutomataGraphWidget(QWidget* parent)
    : QWidget(parent), hayAutomata(false)
{
    setMinimumSize(400, 400);
}

void AutomataGraphWidget::MostrarAutomata(const Automata& automata)
{
    automataActual = automata;
    hayAutomata = true;
    update(); // fuerza a repintar con el nuevo automata
}

// Distribuye los estados en un circulo, en el orden en que fueron agregados.
// No usa ninguna coleccion nativa para el calculo -- solo trigonometria
// recorriendo nuestra propia LinkedList<QString> de estados.
LinkedList<PosicionEstado> AutomataGraphWidget::CalcularPosiciones(int anchoWidget, int altoWidget) const
{
    LinkedList<PosicionEstado> posiciones;

    const LinkedList<QString>& estados = automataActual.ObtenerEstados();
    int cantidad = estados.Count();
    if (cantidad == 0)
    {
        return posiciones;
    }

    QPointF centroLayout(anchoWidget / 2.0, altoWidget / 2.0);
    // El margen debe dejar espacio no solo para el circulo del estado, sino
    // tambien para un posible auto-bucle (que sobresale hacia arriba) y su
    // etiqueta de texto -- si no, un estado que caiga cerca del borde
    // superior del layout puede recortar visualmente su auto-bucle.
    double margen = RadioEstado * 3.5;
    double radioLayout = (std::min(anchoWidget, altoWidget) / 2.0) - margen;
    if (radioLayout < RadioEstado * 1.5)
    {
        radioLayout = RadioEstado * 1.5; // evita que se amontonen si el widget es muy pequeño
    }

    double pasoAngulo = (2.0 * M_PI) / cantidad;

    for (int i = 0; i < cantidad; i++)
    {
        double angulo = -M_PI / 2.0 + i * pasoAngulo; // empieza arriba, gira en sentido horario
        PosicionEstado p;
        p.nombre = estados.Get(i);
        p.centro = centroLayout + QPointF(std::cos(angulo) * radioLayout, std::sin(angulo) * radioLayout);
        posiciones.Add(p);
    }

    return posiciones;
}

QPointF AutomataGraphWidget::ObtenerCentro(const LinkedList<PosicionEstado>& posiciones, const QString& nombreEstado) const
{
    Node<PosicionEstado>* actual = posiciones.GetFirstNode();
    while (actual != nullptr)
    {
        if (actual->Value.nombre == nombreEstado)
        {
            return actual->Value.centro;
        }
        actual = actual->Next;
    }
    return QPointF(0, 0); // no deberia pasar si el automata es consistente
}

// Recorre estados x alfabeto (igual que ValidadorDFA/OperacionUnion) y
// agrupa por (origen,destino): si dos simbolos distintos llevan al mismo
// destino, se acumulan en una sola etiqueta ("a,b") sobre una sola flecha,
// en vez de dibujar flechas superpuestas.
LinkedList<AristaVisual> AutomataGraphWidget::AgruparTransiciones() const
{
    LinkedList<AristaVisual> aristas;

    const LinkedList<QString>& estados = automataActual.ObtenerEstados();
    const LinkedList<QString>& alfabeto = automataActual.ObtenerAlfabeto();

    for (int i = 0; i < estados.Count(); i++)
    {
        QString origen = estados.Get(i);
        for (int j = 0; j < alfabeto.Count(); j++)
        {
            QString simbolo = alfabeto.Get(j);
            QString destino;

            if (!automataActual.ObtenerDestino(origen, simbolo, destino))
            {
                continue; // transicion no definida (automata incompleto/invalido)
            }

            bool encontrada = false;
            Node<AristaVisual>* actual = aristas.GetFirstNode();
            while (actual != nullptr)
            {
                if (actual->Value.origen == origen && actual->Value.destino == destino)
                {
                    actual->Value.etiqueta += "," + simbolo;
                    encontrada = true;
                    break;
                }
                actual = actual->Next;
            }

            if (!encontrada)
            {
                AristaVisual nueva;
                nueva.origen = origen;
                nueva.destino = destino;
                nueva.etiqueta = simbolo;
                aristas.Add(nueva);
            }
        }
    }

    return aristas;
}

void AutomataGraphWidget::DibujarCabezaFlecha(QPainter& painter, const QPointF& punta, const QPointF& direccionDesde)
{
    QPointF direccion = punta - direccionDesde;
    double longitud = std::hypot(direccion.x(), direccion.y());
    if (longitud < 1e-6)
    {
        return;
    }

    QPointF unitario = direccion / longitud;
    QPointF normal(-unitario.y(), unitario.x());

    double tamano = 10.0;
    QPointF base = punta - unitario * tamano;
    QPointF ala1 = base + normal * (tamano * 0.5);
    QPointF ala2 = base - normal * (tamano * 0.5);

    QPolygonF cabeza;
    cabeza << punta << ala1 << ala2;

    painter.setBrush(Qt::black);
    painter.drawPolygon(cabeza);
}

void AutomataGraphWidget::DibujarEstado(QPainter& painter, const QPointF& centro, const QString& nombre, bool esFinal)
{
    painter.setBrush(Qt::white);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(centro, RadioEstado, RadioEstado);

    if (esFinal)
    {
        painter.drawEllipse(centro, RadioEstado - 5, RadioEstado - 5); // doble circulo = estado de aceptacion
    }

    painter.drawText(QRectF(centro.x() - RadioEstado, centro.y() - RadioEstado, RadioEstado * 2, RadioEstado * 2),
                      Qt::AlignCenter, nombre);
}

void AutomataGraphWidget::DibujarFlechaEntreCirculos(QPainter& painter, const QPointF& centroOrigen,
                                                      const QPointF& centroDestino, const QString& etiqueta)
{
    QPointF direccion = centroDestino - centroOrigen;
    double longitud = std::hypot(direccion.x(), direccion.y());
    if (longitud < 1e-6)
    {
        return;
    }
    QPointF unitario = direccion / longitud;

    // Recorta el inicio/fin de la linea para que toque el BORDE del circulo,
    // no el centro (si no, la flecha quedaria enterrada dentro del estado).
    QPointF desde = centroOrigen + unitario * RadioEstado;
    QPointF hasta = centroDestino - unitario * RadioEstado;

    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(desde, hasta);
    DibujarCabezaFlecha(painter, hasta, desde);

    QPointF puntoMedio = (desde + hasta) / 2.0;
    QPointF normal(-unitario.y(), unitario.x());
    QPointF puntoEtiqueta = puntoMedio + normal * 14; // desplaza la etiqueta a un lado de la linea

    painter.drawText(QRectF(puntoEtiqueta.x() - 25, puntoEtiqueta.y() - 10, 50, 20), Qt::AlignCenter, etiqueta);
}

void AutomataGraphWidget::DibujarAutoBucle(QPainter& painter, const QPointF& centro, const QString& etiqueta)
{
    QPointF cima = centro + QPointF(0, -RadioEstado);
    QPointF inicio = cima + QPointF(-RadioEstado * 0.5, 3);
    QPointF finCurva = cima + QPointF(RadioEstado * 0.5, 3);
    QPointF ctrl1 = cima + QPointF(-RadioEstado * 1.3, -RadioEstado * 1.6);
    QPointF ctrl2 = cima + QPointF(RadioEstado * 1.3, -RadioEstado * 1.6);

    QPainterPath ruta(inicio);
    ruta.cubicTo(ctrl1, ctrl2, finCurva);

    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(ruta);

    DibujarCabezaFlecha(painter, finCurva, ctrl2);

    QPointF puntoEtiqueta = (ctrl1 + ctrl2) / 2.0 + QPointF(0, -8);
    painter.drawText(QRectF(puntoEtiqueta.x() - 25, puntoEtiqueta.y() - 10, 50, 20), Qt::AlignCenter, etiqueta);
}

void AutomataGraphWidget::DibujarFlechaEntrada(QPainter& painter, const QPointF& centroInicial)
{
    QPointF desde = centroInicial + QPointF(-RadioEstado * 2.2, 0);
    QPointF hasta = centroInicial + QPointF(-RadioEstado, 0);

    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(desde, hasta);
    DibujarCabezaFlecha(painter, hasta, desde);
}

void AutomataGraphWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    if (!hayAutomata)
    {
        painter.drawText(rect(), Qt::AlignCenter, "No hay automata para mostrar todavia.");
        return;
    }

    LinkedList<PosicionEstado> posiciones = CalcularPosiciones(width(), height());
    LinkedList<AristaVisual> aristas = AgruparTransiciones();

    // 1. Flechas primero (para que los circulos de los estados queden encima).
    Node<AristaVisual>* aristaActual = aristas.GetFirstNode();
    while (aristaActual != nullptr)
    {
        const AristaVisual& arista = aristaActual->Value;
        QPointF centroOrigen = ObtenerCentro(posiciones, arista.origen);

        if (arista.origen == arista.destino)
        {
            DibujarAutoBucle(painter, centroOrigen, arista.etiqueta);
        }
        else
        {
            QPointF centroDestino = ObtenerCentro(posiciones, arista.destino);
            DibujarFlechaEntreCirculos(painter, centroOrigen, centroDestino, arista.etiqueta);
        }

        aristaActual = aristaActual->Next;
    }

    // 2. Flecha de entrada al estado inicial.
    if (automataActual.TieneEstadoInicial())
    {
        QPointF centroInicial = ObtenerCentro(posiciones, automataActual.ObtenerEstadoInicial());
        DibujarFlechaEntrada(painter, centroInicial);
    }

    // 3. Los circulos de los estados, al final, para que queden por encima de todo.
    Node<PosicionEstado>* posActual = posiciones.GetFirstNode();
    while (posActual != nullptr)
    {
        bool esFinal = automataActual.EsFinal(posActual->Value.nombre);
        DibujarEstado(painter, posActual->Value.centro, posActual->Value.nombre, esFinal);
        posActual = posActual->Next;
    }
}
