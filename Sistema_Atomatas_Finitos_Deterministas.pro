QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

HEADERS += \
    EstructurasDeDatos/Node.h \
    EstructurasDeDatos/LinkedList.h \
    EstructurasDeDatos/KeyValuePair.h \
    EstructurasDeDatos/Stack.h \
    EstructurasDeDatos/HashTable.h \
    Modelo/Automata.h \
    Modelo/ResultadoValidacion.h \
    Modelo/ValidadorDFA.h \
    Modelo/OperacionUnion.h \
    Modelo/ResultadoEvaluacion.h \
    Modelo/EvaluadorCadena.h \
    Modelo/ResultadoEvaluacionTriple.h \
    Modelo/EvaluadorTriple.h \
    Ui/TablaTransicionesWidget.h \
    Ui/PanelEntradaAutomata.h \
    Ui/MainWindow.h \
    Ui/AutomataGraphWidget.h \
    Ui/PanelProbarCadena.h  \
    Ui/PanelUnion.h

SOURCES += \
    main.cpp \
    Modelo/Automata.cpp \
    Modelo/ResultadoValidacion.cpp \
    Modelo/ValidadorDFA.cpp \
    Modelo/OperacionUnion.cpp \
    Modelo/ResultadoEvaluacion.cpp \
    Modelo/EvaluadorCadena.cpp \
    Modelo/ResultadoEvaluacionTriple.cpp \
    Modelo/EvaluadorTriple.cpp \
    Ui/TablaTransicionesWidget.cpp \
    Ui/PanelEntradaAutomata.cpp \
    Ui/MainWindow.cpp \
    Ui/AutomataGraphWidget.cpp \
    Ui/PanelProbarCadena.cpp \
    Ui/PanelUnion.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
