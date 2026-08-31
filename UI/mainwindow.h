#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include "PanelUnion.h"
#include "PanelProbarCadena.h"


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
