# Sistema de Autómatas Finitos Deterministas

Proyecto de Teoría de la Computación: herramienta en C++/Qt que valida
Autómatas Finitos Deterministas (DFA), calcula la unión entre dos DFA
válidos, y permite probar cadenas de entrada viendo su recorrido paso a
paso.

Todas las estructuras de datos (listas, pilas, tablas hash) están
implementadas **desde cero**, sin usar colecciones nativas del lenguaje
ni de Qt (`QList`, `QMap`, `std::vector`, etc.).

## Arquitectura

```
Sistema_Atomatas_Finitos_Deterministas/
├── EstructurasDeDatos/   Estructuras de datos propias (header-only)
│   ├── Node.h
│   ├── LinkedList.h       Lista enlazada generica
│   ├── Stack.h             Pila generica
│   ├── KeyValuePair.h
│   └── HashTable.h         Tabla hash con encadenamiento (usada para delta)
│
├── Modelo/               Logica de dominio, sin nada de UI
│   ├── Automata.h/.cpp             Contenedor crudo: estados, alfabeto, delta
│   ├── ResultadoValidacion.h/.cpp  Reporte de errores
│   ├── ValidadorDFA.h/.cpp         Modulo 1: validacion estricta
│   ├── OperacionUnion.h/.cpp       Modulo 2: union por producto cartesiano
│   ├── ResultadoEvaluacion.h/.cpp
│   ├── EvaluadorCadena.h/.cpp      Evalua una cadena sobre UN automata
│   ├── ResultadoEvaluacionTriple.h/.cpp
│   └── EvaluadorTriple.h/.cpp      Veredicto triple: A1, A2, Union
│
└── Ui/                   Todo QWidgets, construido por codigo (sin .ui)
    ├── TablaTransicionesWidget.h/.cpp  Tabla dinamica de transiciones
    ├── PanelEntradaAutomata.h/.cpp     Carga + valida un automata
    ├── PanelUnion.h/.cpp               Dos automatas + calculo de union
    ├── PanelProbarCadena.h/.cpp        Prueba de cadenas (simple o triple)
    ├── AutomataGraphWidget.h/.cpp      Diagrama (circulos + flechas)
    └── MainWindow.h/.cpp               Ventana principal (2 pestañas)
```

## Decisiones de diseño

- **Templates header-only**: `LinkedList`, `Stack` y `HashTable` no tienen
  `.cpp` separado -- toda la implementacion vive en el `.h`. Es el patron
  estandar para clases template en C++: el compilador necesita ver el
  cuerpo completo en cada punto de uso, asi que separar en `.h`/`.cpp`
  tradicional (con el `.cpp` en `SOURCES`) rompe la compilacion.
- **`Automata` no valida, solo guarda**: `Automata` acepta datos crudos tal
  cual se los den (incluyendo duplicados o transiciones en conflicto);
  `ValidadorDFA` es quien detecta y reporta cada problema. Esto permite
  mensajes de error especificos ("el estado 'q2' carece de transicion para
  el simbolo 'b'") en vez de rechazar silenciosamente en la carga.
- **`HashTable` para delta**: la funcion de transicion se guarda como
  `HashTable<QString>` con clave `"estado|simbolo"`, resuelta con una
  funcion hash polinomica propia y colisiones por encadenamiento (cada
  bucket es una `LinkedList` propia).
- **Union por producto cartesiano completo**: `OperacionUnion` genera
  TODOS los pares (estado_A, estado_B), no solo los alcanzables, y marca
  como final cualquier par donde el estado de A o el de B (o ambos) sea de
  aceptacion (disyuncion OR).

## Compilar y ejecutar

1. Abrir el `.pro` en Qt Creator.
2. Run qmake (boton derecho sobre el proyecto -> Run qmake).
3. Build -> Rebuild All.
4. Ejecutar.

## Uso

1. **Pestaña "Automata"**: llenar la tabla de transiciones de Automata 1
   (y opcionalmente Automata 2) usando los botones `+ Estado` / `+ Simbolo`,
   elegir estado inicial y estados de aceptacion, y presionar
   "Crear Automata". Si es valido, aparece el boton "Ver Diagrama".
   Con los dos automatas validos, "Calcular Union" genera el DFA union
   (tabla + resumen + diagrama).
2. **Pestaña "Probar Cadena"**: escribir una cadena y presionar Evaluar.
   Si solo hay un automata cargado, muestra su veredicto y traza. Si ya se
   calculo una union, muestra el veredicto triple (Automata 1, Automata 2,
   Union) con la traza de cada uno.

## Autor

Steve — Universidad, curso de Teoria de la Computacion.
