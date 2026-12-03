#include "skinboton.h"
#include "configscreen.h"
#include "configjuego.h"
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLinearGradient>
#include <QPainter>
#include <QTimer>
#include <QVBoxLayout>

namespace {
    // >>> REPISA DE MEDIDAS
    const int ANCHO_COLUMNA = 430;
    const int ALTO_CUADRO   = 340;    // alto del cuadro con scroll (lo que no cabe, se desplaza)
    const int ALTO_FILA     = 62;     // alto de una fila normal
    const int ALTO_FILA_VOL = 70;     // alto de una fila de volumen
    const int ESPACIO       = 10;     // separacion entre las partes de la columna
    const int MARGEN_IZQ    = 44;     // la columna va a la izquierda para que el fondo se vea
}

ConfigScreen::ConfigScreen(GestorUsuarios *gestor, AjustesSonido *ajustes, QWidget *parent)
    : QWidget(parent), gestor(gestor), ajustes(ajustes), esquemaActual(Config::ESQUEMA_FLECHAS),
      idiomaActual(Config::IDIOMA_ESPANOL), paso(Paso::Ninguno), columna(nullptr),
      clicsTitulo(0), devModo(false)
{
    fondo = QPixmap(":/images/configScreen.png");
    setFixedSize(820, 620);
    construirInterfaz();
    setEsquema(Config::ESQUEMA_FLECHAS);
    sincronizarSonido();
}

// >>> REPISA DE ESTILO: todos los colores y tamanos de letra de la pantalla estan en este texto.
void ConfigScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel#tituloPantalla { background: transparent; color: #00e5ff; font-size: 34px; font-weight: bold; }"
        "QLabel#subtitulo { background: transparent; color: #d6defa; font-size: 14px; }"
        // El cuadro grande con scroll: UN solo panel semitransparente, las filas van adentro sin caja
        "QScrollArea#cuadro { background-color: rgba(6, 8, 28, 175);"
        "  border: 1px solid rgba(0, 229, 255, 120); border-radius: 12px; }"
        "QWidget#contenido { background: transparent; }"
        "QScrollBar:vertical { background: rgba(0, 0, 0, 90); width: 10px; margin: 6px 3px 6px 0; border-radius: 4px; }"
        "QScrollBar::handle:vertical { background: #00e5ff; border-radius: 4px; min-height: 28px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        "QFrame#separador { background-color: rgba(0, 229, 255, 40); max-height: 1px; border: none; }"
        // Filas
        "QLabel#filaTitulo { background: transparent; color: #ffffff; font-size: 16px; font-weight: bold; }"
        "QLabel#filaDesc { background: transparent; color: #aeb8e0; font-size: 12px; }"
        "QLabel#filaValor { background: transparent; color: #ffd24a; font-size: 14px; font-weight: bold; }"
        "QLabel#filaPct { background: transparent; color: #e8f6ff; font-size: 13px; font-weight: bold; }"
        "QPushButton#fila { background: transparent; border: none; border-radius: 8px; }"
        "QPushButton#fila:hover { background-color: rgba(24, 32, 96, 170); }"
        "QPushButton#fila:pressed { background-color: rgba(122, 60, 255, 190); }"
        "QPushButton#filaPeligro { background: transparent; border: none; border-radius: 8px; }"
        "QPushButton#filaPeligro:hover { background-color: rgba(110, 20, 66, 190); }"
        "QPushButton#filaPeligro:pressed { background-color: rgba(214, 45, 117, 210); }"
        "QWidget#filaVolumen { background: transparent; }"
        // Botones de silencio (el pequeno de cada volumen y el grande de arriba)
        "QPushButton#silencio { background-color: rgba(27, 33, 80, 200); color: #e8f6ff;"
        "  border: 1px solid #2a3280; border-radius: 6px; padding: 4px 10px; font-size: 12px; font-weight: bold; }"
        "QPushButton#silencio:hover { border: 1px solid #00e5ff; }"
        "QPushButton#silencio:checked { background-color: #d62d75; border: 1px solid #ff3c8e; }"
        "QPushButton#silenciarTodo { background-color: rgba(6, 8, 28, 190); color: #e8f6ff;"
        "  border: 1px solid #00e5ff; border-radius: 8px; padding: 6px 12px; font-size: 14px; font-weight: bold; }"
        "QPushButton#silenciarTodo:hover { background-color: rgba(24, 32, 96, 215); }"
        "QPushButton#silenciarTodo:checked { background-color: #d62d75; border: 1px solid #ff3c8e; }"
        // Barra de volumen
        "QSlider::groove:horizontal { height: 6px; background: rgba(255, 255, 255, 40); border-radius: 3px; }"
        "QSlider::sub-page:horizontal { background: #00e5ff; border-radius: 3px; }"
        "QSlider::handle:horizontal { background: #ffffff; width: 16px; height: 16px; margin: -5px 0; border-radius: 8px; }"
        // Boton de volver
        "QPushButton#volver { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 10px; font-size: 15px; font-weight: bold; }"
        "QPushButton#volver:hover { background-color: #9a63ff; }"
    );

    QVBoxLayout *externo = new QVBoxLayout(this);
    externo->setContentsMargins(MARGEN_IZQ, 0, 0, 0);

    columna = new QWidget(this);
    columna->setFixedWidth(ANCHO_COLUMNA);

    QVBoxLayout *layout = new QVBoxLayout(columna);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(ESPACIO);

    // ---- Encabezado: titulo + boton para silenciar todo ----
    lblTitulo = new QLabel("Configuración", columna);
    lblTitulo->setObjectName("tituloPantalla");
    ponerSombra(lblTitulo);

    btnSilenciarTodo = new QPushButton(columna);
    SkinBoton::aplicar(btnSilenciarTodo, true);
    btnSilenciarTodo->setObjectName("silenciarTodo");
    btnSilenciarTodo->setCheckable(true);
    btnSilenciarTodo->setCursor(Qt::PointingHandCursor);
    btnSilenciarTodo->setFixedSize(150, 38);

    QHBoxLayout *filaTitulo = new QHBoxLayout;
    filaTitulo->addWidget(lblTitulo, 1);
    filaTitulo->addWidget(btnSilenciarTodo, 0, Qt::AlignVCenter);

    lblUsuario = new QLabel(columna);
    lblUsuario->setObjectName("subtitulo");
    ponerSombra(lblUsuario);

    // ---- Cuadro grande con scroll ----
    cuadro = new QScrollArea(columna);
    cuadro->setObjectName("cuadro");
    cuadro->setFixedSize(ANCHO_COLUMNA, ALTO_CUADRO);
    cuadro->setWidgetResizable(true);
    cuadro->setFrameShape(QFrame::NoFrame);
    cuadro->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    cuadro->viewport()->setAutoFillBackground(false);

    contenido = new QWidget;
    contenido->setObjectName("contenido");
    layoutFilas = new QVBoxLayout(contenido);
    layoutFilas->setContentsMargins(8, 8, 8, 8);
    layoutFilas->setSpacing(0);
    cuadro->setWidget(contenido);

    // >>> REPISA DE OPCIONES: el orden de estas lineas es el orden en pantalla.
    agregarFila(crearFilaVolumen("Música", &sliderMusica, &btnSilencioMusica, &lblPorcentajeMusica));
    agregarFila(crearFilaVolumen("Efectos del juego", &sliderEfectos, &btnSilencioEfectos, &lblPorcentajeEfectos));

    btnControles = crearFila("Controles de la paleta",
                             "Pulsa para cambiar entre flechas y A / D. Esc pausa.",
                             false, &lblValorControles);
    agregarFila(btnControles);

    btnIdioma = crearFila("Idioma", "Pulsa para cambiar entre español e inglés.",
                          false, &lblValorIdioma);
    lblValorIdioma->setText("Español");
    agregarFila(btnIdioma);

    btnClave = crearFila("Cambiar contraseña", "Elige una contraseña nueva para tu cuenta.", false);
    agregarFila(btnClave);

    btnTutorial = crearFila("Ver tutorial con Isa", "Repite la guía de cómo se juega.", false);
    agregarFila(btnTutorial);

    btnRestablecer = crearFila("Restablecer mis datos",
                               "Borra niveles, EuroDolares, bolas compradas, puntajes y tiempos. Tu cuenta se conserva.",
                               true);
    agregarFila(btnRestablecer);

    btnEliminar = crearFila("Eliminar mi cuenta",
                            "Borra tu cuenta y todo su progreso para siempre.", true);
    agregarFila(btnEliminar, false);             // la ultima no lleva linea debajo

    layoutFilas->addStretch();

    btnVolver = new QPushButton("Volver al menú", columna);
    SkinBoton::aplicarRegreso(btnVolver);
    btnVolver->setObjectName("volver");
    btnVolver->setFixedHeight(46);
    btnVolver->setCursor(Qt::PointingHandCursor);

    lblAviso = new QLabel(columna);
    lblAviso->setMinimumHeight(22);

    layout->addLayout(filaTitulo);
    layout->addWidget(lblUsuario);
    layout->addWidget(cuadro);
    layout->addWidget(btnVolver);
    layout->addWidget(lblAviso);

    externo->addStretch();
    externo->addWidget(columna, 0, Qt::AlignLeft);
    externo->addStretch();

    // Ventana interna (confirmaciones y formularios). Se crea al final: queda encima de todo.
    dialogo = new DialogoInterno(this);
    connect(dialogo, &DialogoInterno::aceptado, this, &ConfigScreen::alAceptarDialogo);
    connect(dialogo, &DialogoInterno::cancelado, this, &ConfigScreen::alCancelarDialogo);

    // ---- Conexiones: cada fila llama a su funcion ----
    connect(btnControles, &QPushButton::clicked, this, &ConfigScreen::alCambiarControles);
    connect(btnIdioma, &QPushButton::clicked, this, &ConfigScreen::alCambiarIdioma);
    connect(btnClave, &QPushButton::clicked, this, &ConfigScreen::alCambiarClave);
    connect(btnTutorial, &QPushButton::clicked, this, &ConfigScreen::tutorialClicked);
    connect(btnRestablecer, &QPushButton::clicked, this, &ConfigScreen::alRestablecer);
    connect(btnEliminar, &QPushButton::clicked, this, &ConfigScreen::alEliminarCuenta);
    connect(btnVolver, &QPushButton::clicked, this, &ConfigScreen::volverClicked);

    // ---- Sonido: los controles escriben en AjustesSonido ----
    connect(btnSilenciarTodo, &QPushButton::toggled, this, [this](bool on) { ajustes->setTodoSilenciado(on); });
    connect(sliderMusica, &QSlider::valueChanged, this, [this](int v) { ajustes->setVolumenMusica(v); });
    connect(sliderEfectos, &QSlider::valueChanged, this, [this](int v) { ajustes->setVolumenEfectos(v); });
    connect(btnSilencioMusica, &QPushButton::toggled, this, [this](bool on) { ajustes->setMusicaSilenciada(on); });
    connect(btnSilencioEfectos, &QPushButton::toggled, this, [this](bool on) { ajustes->setEfectosSilenciados(on); });
    connect(ajustes, &AjustesSonido::cambiado, this, &ConfigScreen::sincronizarSonido);
}

// PLANTILLA DE FILA: boton ancho y transparente con titulo, descripcion corta y
// (opcional) un valor a la derecha. Si "lblValor" no es nullptr, se crea y se devuelve por ahi.
QPushButton* ConfigScreen::crearFila(const QString &titulo, const QString &descripcion,
                                     bool peligro, QLabel **lblValor)
{
    QPushButton *fila = new QPushButton(contenido);
    fila->setObjectName(peligro ? "filaPeligro" : "fila");
    if (!peligro) SkinBoton::aplicar(fila);
    fila->setFixedHeight(ALTO_FILA);
    fila->setCursor(Qt::PointingHandCursor);

    QLabel *lblT = new QLabel(titulo, fila);
    lblT->setObjectName("filaTitulo");
    if (peligro) {
        lblT->setStyleSheet("color: #ff8fb3;");
    }
    QLabel *lblD = new QLabel(descripcion, fila);
    lblD->setObjectName("filaDesc");
    lblD->setWordWrap(true);

    // Los textos dejan pasar el clic al boton
    lblT->setAttribute(Qt::WA_TransparentForMouseEvents);
    lblD->setAttribute(Qt::WA_TransparentForMouseEvents);

    QVBoxLayout *textos = new QVBoxLayout;
    textos->setSpacing(2);
    textos->addStretch();
    textos->addWidget(lblT);
    textos->addWidget(lblD);
    textos->addStretch();

    QHBoxLayout *interno = new QHBoxLayout(fila);
    interno->setContentsMargins(12, 4, 12, 4);
    interno->addLayout(textos, 1);

    if (lblValor) {
        *lblValor = new QLabel(fila);
        (*lblValor)->setObjectName("filaValor");
        (*lblValor)->setAttribute(Qt::WA_TransparentForMouseEvents);
        interno->addWidget(*lblValor);
    }
    return fila;
}

// PLANTILLA DE FILA DE VOLUMEN: titulo + boton de silencio arriba, barra y porcentaje abajo.
QWidget* ConfigScreen::crearFilaVolumen(const QString &titulo, QSlider **slider,
                                        QPushButton **btnSilencio, QLabel **lblPorcentaje)
{
    QWidget *fila = new QWidget(contenido);
    fila->setObjectName("filaVolumen");
    fila->setFixedHeight(ALTO_FILA_VOL);

    QLabel *lblT = new QLabel(titulo, fila);
    lblT->setObjectName("filaTitulo");

    *btnSilencio = new QPushButton("Silenciar", fila);
    SkinBoton::aplicar(*btnSilencio, true);
    (*btnSilencio)->setObjectName("silencio");
    (*btnSilencio)->setCheckable(true);
    (*btnSilencio)->setCursor(Qt::PointingHandCursor);

    *slider = new QSlider(Qt::Horizontal, fila);
    (*slider)->setRange(0, 100);
    (*slider)->setCursor(Qt::PointingHandCursor);

    *lblPorcentaje = new QLabel("0%", fila);
    (*lblPorcentaje)->setObjectName("filaPct");
    (*lblPorcentaje)->setFixedWidth(44);
    (*lblPorcentaje)->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    QHBoxLayout *arriba = new QHBoxLayout;
    arriba->addWidget(lblT, 1);
    arriba->addWidget(*btnSilencio);

    QHBoxLayout *abajo = new QHBoxLayout;
    abajo->addWidget(*slider, 1);
    abajo->addWidget(*lblPorcentaje);

    QVBoxLayout *interno = new QVBoxLayout(fila);
    interno->setContentsMargins(12, 6, 12, 6);
    interno->setSpacing(4);
    interno->addLayout(arriba);
    interno->addLayout(abajo);
    return fila;
}

// Mete una fila en el cuadro con scroll (con una linea fina debajo para separarla de la siguiente).
void ConfigScreen::agregarFila(QWidget *fila, bool conSeparador)
{
    layoutFilas->addWidget(fila);
    if (conSeparador) {
        QFrame *linea = new QFrame(contenido);
        linea->setObjectName("separador");
        linea->setFixedHeight(1);
        layoutFilas->addWidget(linea);
    }
}

// Sombra oscura detras de un texto, para que se lea sobre cualquier parte del fondo.
void ConfigScreen::ponerSombra(QLabel *etiqueta)
{
    QGraphicsDropShadowEffect *sombra = new QGraphicsDropShadowEffect(etiqueta);
    sombra->setBlurRadius(10);
    sombra->setOffset(0, 2);
    sombra->setColor(QColor(0, 0, 0, 230));
    etiqueta->setGraphicsEffect(sombra);
}

// Copia los ajustes guardados a los controles. Los QSignalBlocker evitan que, al poner
// un valor, el control vuelva a escribir en AjustesSonido (seria un ciclo).
void ConfigScreen::sincronizarSonido()
{
    QSignalBlocker b1(sliderMusica), b2(sliderEfectos), b3(btnSilencioMusica),
                   b4(btnSilencioEfectos), b5(btnSilenciarTodo);

    sliderMusica->setValue(ajustes->volumenMusica());
    sliderEfectos->setValue(ajustes->volumenEfectos());
    lblPorcentajeMusica->setText(QString("%1%").arg(ajustes->volumenMusica()));
    lblPorcentajeEfectos->setText(QString("%1%").arg(ajustes->volumenEfectos()));

    btnSilencioMusica->setChecked(ajustes->musicaSilenciada());
    btnSilencioMusica->setText(ajustes->musicaSilenciada() ? "Silenciada" : "Silenciar");
    btnSilencioEfectos->setChecked(ajustes->efectosSilenciados());
    btnSilencioEfectos->setText(ajustes->efectosSilenciados() ? "Silenciados" : "Silenciar");

    btnSilenciarTodo->setChecked(ajustes->todoSilenciado());
    btnSilenciarTodo->setText(ajustes->todoSilenciado() ? "Sin sonido" : "Silenciar todo");
}

void ConfigScreen::setUsuario(const QString &nombre)
{
    usuario = nombre;
    lblUsuario->setText(nombre.isEmpty() ? QString() : QString("Jugador: %1").arg(nombre));
}

// ---------------- Controles ----------------

void ConfigScreen::setEsquema(int esquema)
{
    esquemaActual = (esquema == Config::ESQUEMA_WASD) ? Config::ESQUEMA_WASD : Config::ESQUEMA_FLECHAS;
    lblValorControles->setText(esquemaActual == Config::ESQUEMA_WASD
                                   ? QString("Teclas  A / D")
                                   : QString("Flechas  \u2190 \u2192"));
}

// Cada clic cambia al otro esquema. (Si algun dia hay un tercero, aqui se agrega el siguiente.)
void ConfigScreen::alCambiarControles()
{
    int nuevo = (esquemaActual == Config::ESQUEMA_WASD) ? Config::ESQUEMA_FLECHAS
                                                       : Config::ESQUEMA_WASD;
    setEsquema(nuevo);
    emit esquemaElegido(nuevo);
}

// ---------------- Idioma ----------------

// De momento solo cambia lo que dice la fila: el juego todavia no esta traducido.
// >>> REPISA: cuando exista el ingles, quien escuche idiomaElegido() recarga los textos.
void ConfigScreen::alCambiarIdioma()
{
    idiomaActual = (idiomaActual == Config::IDIOMA_ESPANOL) ? Config::IDIOMA_INGLES
                                                            : Config::IDIOMA_ESPANOL;
    lblValorIdioma->setText(idiomaActual == Config::IDIOMA_INGLES ? "English" : "Español");
    emit idiomaElegido(idiomaActual);
    mostrarAviso("El inglés llegará pronto: por ahora el juego sigue en español.", "#ffd24a");
}

// ---------------- Ventana interna: abrir ----------------

void ConfigScreen::alCambiarClave()
{
    paso = Paso::FormularioClave;
    columna->setEnabled(false);                  // mientras hay ventana, lo de abajo no responde
    dialogo->mostrarFormularioClave("Cambiar contraseña", "Guardar");
}

// Doble confirmacion: dos preguntas seguidas; si se cancela cualquiera, no pasa nada.
void ConfigScreen::alRestablecer()
{
    paso = Paso::RestablecerPrimera;
    columna->setEnabled(false);
    dialogo->mostrarPregunta("Restablecer datos",
                             "Se borrarán tus niveles completados, tus EuroDolares, "
                             "tus bolas compradas, tus puntajes y tus tiempos.\n\n¿Quieres continuar?",
                             "Sí, continuar", "Cancelar", true);
}

void ConfigScreen::alEliminarCuenta()
{
    paso = Paso::EliminarPrimera;
    columna->setEnabled(false);
    dialogo->mostrarPregunta("Eliminar cuenta",
                             "Se eliminará tu cuenta \"" + usuario + "\" con todo su progreso: "
                             "niveles, EuroDolares, puntajes y tiempos.\n\n¿Quieres continuar?",
                             "Sí, continuar", "Cancelar", true);
}

// ---------------- Ventana interna: respuestas ----------------

void ConfigScreen::alAceptarDialogo()
{
    switch (paso) {
    case Paso::FormularioClave:
        procesarCambioClave();                   // si hay error, la ventana sigue abierta
        break;
    case Paso::RestablecerPrimera:
        paso = Paso::RestablecerFinal;           // segunda pregunta en la misma ventana
        dialogo->mostrarPregunta("Última confirmación",
                                 "Esta acción NO se puede deshacer y también te quitará "
                                 "del ranking.\n\n¿Seguro que quieres borrar todos tus datos?",
                                 "Sí, borrar todo", "No, conservar mis datos", true);
        break;
    case Paso::RestablecerFinal:
        cerrarDialogo();
        emit restablecerConfirmado();
        mostrarAviso("Tus datos fueron restablecidos.", "#ffd24a");
        break;
    case Paso::EliminarPrimera:
        paso = Paso::EliminarFinal;
        dialogo->mostrarPregunta("Última confirmación",
                                 "Tu cuenta se borrará para siempre y saldrás del juego. "
                                 "Esta acción NO se puede deshacer.\n\n¿Seguro que quieres eliminarla?",
                                 "Sí, eliminar mi cuenta", "No, conservarla", true);
        break;
    case Paso::EliminarFinal:
        cerrarDialogo();
        emit eliminarCuentaConfirmado();         // main.cpp borra la cuenta y vuelve al inicio
        break;
    case Paso::Ninguno:
        break;
    }
}

void ConfigScreen::alCancelarDialogo()
{
    cerrarDialogo();
}

void ConfigScreen::cerrarDialogo()
{
    paso = Paso::Ninguno;
    dialogo->cerrar();
    columna->setEnabled(true);
}

// >>> REPISA DE REGLAS DE CLAVE: los mensajes de cada caso estan aqui.
// (los largos minimo/maximo estan en GestorUsuarios::claveValida)
void ConfigScreen::procesarCambioClave()
{
    const QString actual = dialogo->textoCampo(0);
    const QString nueva = dialogo->textoCampo(1);
    const QString repetida = dialogo->textoCampo(2);

    if (actual.isEmpty() || nueva.isEmpty() || repetida.isEmpty()) {
        dialogo->mostrarError("Llena los tres campos.");
        return;
    }
    if (nueva != repetida) {
        dialogo->mostrarError("Las contraseñas nuevas no coinciden.");
        return;
    }

    switch (gestor->cambiarClave(usuario, actual, nueva)) {
    case ResultadoCambioClave::Ok:
        cerrarDialogo();
        mostrarAviso("Tu contraseña fue cambiada.", "#5cff9d");
        break;
    case ResultadoCambioClave::ClaveActualIncorrecta:
        dialogo->mostrarError("La contraseña actual es incorrecta.");
        break;
    case ResultadoCambioClave::ClaveNuevaInvalida:
        dialogo->mostrarError("La contraseña nueva debe tener entre 4 y 32 caracteres.");
        break;
    case ResultadoCambioClave::ClaveIgualALaActual:
        dialogo->mostrarError("La contraseña nueva debe ser distinta a la actual.");
        break;
    case ResultadoCambioClave::ErrorGuardado:
        dialogo->mostrarError("No se pudo guardar el cambio en el archivo.");
        break;
    case ResultadoCambioClave::UsuarioNoExiste:
        dialogo->mostrarError("No se encontró tu cuenta.");
        break;
    }
}

void ConfigScreen::mostrarAviso(const QString &texto, const QString &color)
{
    lblAviso->setStyleSheet(QString("background: transparent; color: %1; font-size: 13px;"
                                    " font-weight: bold;").arg(color));
    lblAviso->setText(texto);
    QTimer::singleShot(3000, this, [this]() { lblAviso->clear(); });
}

// MANIOBRA SECRETA: varios clics seguidos y rapidos sobre el titulo "Configuración"
// activan o desactivan el modo desarrollador. Si Config::DEV_MODO_DISPONIBLE es false
// este codigo no hace nada.
void ConfigScreen::mousePressEvent(QMouseEvent *event)
{
    if (Config::DEV_MODO_DISPONIBLE && event->button() == Qt::LeftButton) {
        QPoint local = lblTitulo->mapFrom(this, event->position().toPoint());
        if (lblTitulo->rect().contains(local)) {
            if (!relojClics.isValid() || relojClics.elapsed() > 1200) {
                clicsTitulo = 0;             // pasaron mas de 1.2 s entre clics: se reinicia la cuenta
            }
            relojClics.restart();
            ++clicsTitulo;
            if (clicsTitulo >= Config::DEV_CLICS_TITULO) {
                clicsTitulo = 0;
                devModo = !devModo;
                emit devModoCambiado(devModo);
                mostrarAviso(devModo ? "Modo desarrollador ACTIVADO" : "Modo desarrollador desactivado",
                             "#ff5c7a");
            }
        } else {
            clicsTitulo = 0;
        }
    }
    QWidget::mousePressEvent(event);
}

// Fondo a pantalla completa + un velo oscuro que se desvanece de izquierda a derecha:
// la columna de opciones se lee bien y el lado derecho de la ciudad se ve completo.
// >>> REPISA: para ver mas fondo, bajar el 215 (transparencia del velo) o el 0.62 (hasta donde llega).
void ConfigScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
    QLinearGradient velo(0, 0, width() * 0.62, 0);
    velo.setColorAt(0.0, QColor(4, 6, 20, 215));
    velo.setColorAt(1.0, QColor(4, 6, 20, 0));
    painter.fillRect(rect(), velo);
}
