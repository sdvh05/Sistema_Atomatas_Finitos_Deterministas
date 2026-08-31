#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include "PanelUnion.h"
#include "PanelProbarCadena.h"

// Ventana principal, construida enteramente por codigo (sin .ui de Qt
// Designer). Un QTabWidget con 2 pestañas:
//  1. Automata      -- crear/validar Automata 1 y 2, y calcular su union (PanelUnion)
//  2. Probar Cadena -- evalua una cadena (modo simple o triple segun haya union)
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QTabWidget* pestanas;
    PanelUnion* panelUnion;
    PanelProbarCadena* panelProbarCadena;
};

#endif // MAINWINDOW_H
