#include "configscreen.h"
#include "configjuego.h"
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLinearGradient>
#include <QPainter>
#include <QTimer>
#include <QVBoxLayout>

namespace {
    // >>> REPISA DE MEDIDAS: tamano de las tarjetas y de la columna
    const int ANCHO_COLUMNA = 430;
    const int ALTO_TARJETA  = 70;
    const int ESPACIO       = 10;     // separacion entre tarjetas
    const int MARGEN_IZQ    = 44;     // la columna va a la izquierda para que el fondo se vea
}

ConfigScreen::ConfigScreen(GestorUsuarios *gestor, QWidget *parent)
    : QWidget(parent), gestor(gestor), esquemaActual(Config::ESQUEMA_FLECHAS),
      paso(Paso::Ninguno), columna(nullptr), clicsTitulo(0), devModo(false)
{
    fondo = QPixmap(":/images/configScreen.png");
    setFixedSize(820, 620);
    construirInterfaz();
    setEsquema(Config::ESQUEMA_FLECHAS);
}

// >>> REPISA DE ESTILO: todos los colores y tamanos de letra de la pantalla estan en este texto.
void ConfigScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel#tituloPantalla { background: transparent; color: #00e5ff; font-size: 34px; font-weight: bold; }"
        "QLabel#subtitulo { background: transparent; color: #d6defa; font-size: 14px; }"
        "QLabel#tarjetaTitulo { background: transparent; color: #ffffff; font-size: 16px; font-weight: bold; }"
        "QLabel#tarjetaDesc { background: transparent; color: #aeb8e0; font-size: 12px; }"
        "QLabel#tarjetaValor { background: transparent; color: #ffd24a; font-size: 14px; font-weight: bold; }"
        // Tarjeta normal: fondo semitransparente para que se vea la ciudad detras
        "QPushButton#tarjeta { background-color: rgba(6, 8, 28, 175);"
        "  border: 1px solid rgba(0, 229, 255, 120); border-radius: 10px; }"
        "QPushButton#tarjeta:hover { background-color: rgba(24, 32, 96, 215); border: 1px solid #00e5ff; }"
        "QPushButton#tarjeta:pressed { background-color: rgba(122, 60, 255, 200); }"
        // Tarjeta de peligro (rosada)
        "QPushButton#tarjetaPeligro { background-color: rgba(6, 8, 28, 175);"
        "  border: 1px solid rgba(255, 60, 142, 140); border-radius: 10px; }"
        "QPushButton#tarjetaPeligro:hover { background-color: rgba(110, 20, 66, 215); border: 1px solid #ff3c8e; }"
        "QPushButton#tarjetaPeligro:pressed { background-color: rgba(214, 45, 117, 220); }"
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

    // ---- Encabezado ----
    lblTitulo = new QLabel("Configuración", columna);
    lblTitulo->setObjectName("tituloPantalla");
    ponerSombra(lblTitulo);

    lblUsuario = new QLabel(columna);
    lblUsuario->setObjectName("subtitulo");
    ponerSombra(lblUsuario);

    // ---- Tarjetas (una por opcion, todas iguales) ----
    btnControles = crearTarjeta("Controles de la paleta",
                                "Pulsa para cambiar entre flechas y A / D. Esc pausa el juego.",
                                false, &lblValorControles);
    btnClave = crearTarjeta("Cambiar contraseña",
                            "Elige una contraseña nueva para tu cuenta.", false);
    btnTutorial = crearTarjeta("Ver tutorial con Isa",
                               "Repite la guía de cómo se juega.", false);
    btnRestablecer = crearTarjeta("Restablecer mis datos",
                                  "Borra niveles, EuroDolares, puntajes y tiempos. Tu cuenta se conserva.",
                                  true);

    btnVolver = new QPushButton("Volver al menú", columna);
    btnVolver->setObjectName("volver");
    btnVolver->setFixedHeight(46);
    btnVolver->setCursor(Qt::PointingHandCursor);

    lblAviso = new QLabel(columna);
    lblAviso->setMinimumHeight(22);

    layout->addWidget(lblTitulo);
    layout->addWidget(lblUsuario);
    layout->addSpacing(6);
    layout->addWidget(btnControles);
    layout->addWidget(btnClave);
    layout->addWidget(btnTutorial);
    layout->addWidget(btnRestablecer);
    layout->addSpacing(6);
    layout->addWidget(btnVolver);
    layout->addWidget(lblAviso);

    externo->addStretch();
    externo->addWidget(columna, 0, Qt::AlignLeft);
    externo->addStretch();

    // Ventana interna (confirmaciones y cambio de clave). Se crea al final: queda encima de todo.
    dialogo = new DialogoInterno(this);
    connect(dialogo, &DialogoInterno::aceptado, this, &ConfigScreen::alAceptarDialogo);
    connect(dialogo, &DialogoInterno::cancelado, this, &ConfigScreen::alCancelarDialogo);

    // ---- Conexiones: cada tarjeta llama a su funcion ----
    connect(btnControles, &QPushButton::clicked, this, &ConfigScreen::alCambiarControles);
    connect(btnClave, &QPushButton::clicked, this, &ConfigScreen::alCambiarClave);
    connect(btnTutorial, &QPushButton::clicked, this, &ConfigScreen::tutorialClicked);
    connect(btnRestablecer, &QPushButton::clicked, this, &ConfigScreen::alRestablecer);
    connect(btnVolver, &QPushButton::clicked, this, &ConfigScreen::volverClicked);
}

// PLANTILLA DE TARJETA: boton ancho con titulo, descripcion corta y (opcional) un valor a la derecha.
// Si "lblValor" no es nullptr, se crea la etiqueta del valor y se devuelve por ahi.
QPushButton* ConfigScreen::crearTarjeta(const QString &titulo, const QString &descripcion,
                                        bool peligro, QLabel **lblValor)
{
    QPushButton *tarjeta = new QPushButton(columna);
    tarjeta->setObjectName(peligro ? "tarjetaPeligro" : "tarjeta");
    tarjeta->setFixedSize(ANCHO_COLUMNA, ALTO_TARJETA);
    tarjeta->setCursor(Qt::PointingHandCursor);

    QLabel *lblT = new QLabel(titulo, tarjeta);
    lblT->setObjectName("tarjetaTitulo");
    if (peligro) {
        lblT->setStyleSheet("color: #ff8fb3;");
    }
    QLabel *lblD = new QLabel(descripcion, tarjeta);
    lblD->setObjectName("tarjetaDesc");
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

    QHBoxLayout *fila = new QHBoxLayout(tarjeta);
    fila->setContentsMargins(18, 6, 18, 6);
    fila->addLayout(textos, 1);

    if (lblValor) {
        *lblValor = new QLabel(tarjeta);
        (*lblValor)->setObjectName("tarjetaValor");
        (*lblValor)->setAttribute(Qt::WA_TransparentForMouseEvents);
        fila->addWidget(*lblValor);
    }
    return tarjeta;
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
                             "tus puntajes y tus tiempos.\n\n¿Quieres continuar?",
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
