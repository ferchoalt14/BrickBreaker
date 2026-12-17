#include "skinboton.h"
#include "perfilscreen.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QPainter>
#include <QTimer>
#include <QVBoxLayout>

namespace {
// >>> REPISA DE MEDIDAS: donde va la tarjeta (en la zona oscura de la izquierda del fondo)
const int TARJETA_X = 36;
const int TARJETA_Y = 28;
const int TARJETA_ANCHO = 430;
}

PerfilScreen::PerfilScreen(GestorUsuarios *gestor, QWidget *parent)
    : QWidget(parent), gestor(gestor)
{
    fondo = QPixmap(":/images/userScreen.jpg");
    setFixedSize(820, 620);
    construirInterfaz();
}

// >>> REPISA DE ESTILO: colores y tamanos de letra de la pantalla.
void PerfilScreen::construirInterfaz()
{
    setStyleSheet(
        "QFrame#tarjeta { background-color: rgba(6, 8, 28, 150);"
        "  border: 1px solid rgba(0, 229, 255, 130); border-radius: 14px; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }"
        "QLabel#titulo { color: #00e5ff; font-size: 30px; font-weight: bold; }"
        "QLabel#datoTitulo { color: #aeb8e0; font-size: 14px; }"
        "QLabel#datoValor { color: #ffffff; font-size: 18px; font-weight: bold; }"
        "QLabel#datoOro { color: #ffd24a; font-size: 18px; font-weight: bold; }"
        "QFrame#separador { background-color: rgba(0, 229, 255, 40); max-height: 1px; border: none; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 15px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#volver { background-color: rgba(27, 33, 80, 220); border: 1px solid #2a3280; }"
        "QPushButton#volver:hover { border: 1px solid #00e5ff; }"
        );

    QFrame *tarjeta = new QFrame(this);
    tarjeta->setObjectName("tarjeta");
    tarjeta->setGeometry(TARJETA_X, TARJETA_Y, TARJETA_ANCHO, 10);   // el alto lo decide el layout

    QVBoxLayout *layout = new QVBoxLayout(tarjeta);
    layout->setContentsMargins(26, 18, 26, 20);
    layout->setSpacing(6);

    QLabel *lblTitulo = new QLabel("Perfil", tarjeta);
    lblTitulo->setObjectName("titulo");
    layout->addWidget(lblTitulo);

    // ---- Datos del jugador ----
    lblNombre = crearDato("Jugador", tarjeta, layout);
    lblEuroDolares = crearDato("EuroDolares", tarjeta, layout, true);
    lblPuntos = crearDato("Puntuación total", tarjeta, layout);
    lblEstrellas = crearDato("Estrellas", tarjeta, layout);

    lblAviso = new QLabel(tarjeta);
    lblAviso->setMinimumHeight(18);
    layout->addWidget(lblAviso);

    // ---- Botones (dentro de la misma tarjeta) ----
    btnUsuario = new QPushButton("Cambiar usuario", tarjeta);
    SkinBoton::aplicar(btnUsuario);
    btnBolas = new QPushButton("Apariencia de las bolas", tarjeta);
    btnBolas->setObjectName("bolas");
    SkinBoton::aplicar(btnBolas);
    btnVolver = new QPushButton("Volver al menú", tarjeta);
    SkinBoton::aplicarRegreso(btnVolver);
    btnVolver->setObjectName("volver");
    QPushButton *botones[3] = { btnUsuario, btnBolas, btnVolver };
    for (int i = 0; i < 3; ++i) {
        botones[i]->setFixedHeight(40);
        botones[i]->setCursor(Qt::PointingHandCursor);
        layout->addWidget(botones[i]);
    }

    tarjeta->adjustSize();

    // Ventana interna (cambiar usuario)
    dialogo = new DialogoInterno(this);
    connect(dialogo, &DialogoInterno::aceptado, this, &PerfilScreen::alAceptarDialogo);
    connect(dialogo, &DialogoInterno::cancelado, this, [this]() { dialogo->cerrar(); });

    connect(btnUsuario, &QPushButton::clicked, this, &PerfilScreen::alCambiarUsuario);
    connect(btnBolas, &QPushButton::clicked, this, &PerfilScreen::bolasClicked);
    connect(btnVolver, &QPushButton::clicked, this, &PerfilScreen::volverClicked);
}

// PLANTILLA DE DATO: una fila con el titulo a la izquierda y el valor a la derecha
// (con el icono del EuroDolar si "conIcono" es true), y una linea fina debajo.
// Devuelve el QLabel del valor para poder cambiarle el texto despues.
QLabel* PerfilScreen::crearDato(const QString &titulo, QWidget *padre, QVBoxLayout *layout, bool conIcono)
{
    QLabel *lblTitulo = new QLabel(titulo, padre);
    lblTitulo->setObjectName("datoTitulo");
    lblTitulo->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);   // el titulo nunca se corta

    QLabel *lblValor = new QLabel(padre);
    if (conIcono) {
        lblValor->setObjectName("datoOro");
    } else {
        lblValor->setObjectName("datoValor");
    }

    QHBoxLayout *fila = new QHBoxLayout;
    fila->setSpacing(8);
    fila->addWidget(lblTitulo);
    fila->addStretch();
    if (conIcono) {
        QLabel *icono = new QLabel(padre);
        icono->setPixmap(QPixmap(":/images/euroDollar.png").scaledToHeight(22, Qt::SmoothTransformation));
        fila->addWidget(icono);
    }
    fila->addWidget(lblValor);
    layout->addLayout(fila);

    QFrame *linea = new QFrame(padre);
    linea->setObjectName("separador");
    linea->setFixedHeight(1);
    layout->addWidget(linea);
    return lblValor;
}

void PerfilScreen::actualizar(const QString &nombre)
{
    usuario = nombre;
    lblNombre->setText(nombre);
    lblEuroDolares->setText(QString::number(gestor->euroDolares(nombre)));
    lblPuntos->setText(QString::number(gestor->puntosTotales(nombre)));
    lblEstrellas->setText(QString("%1 / %2").arg(gestor->estrellasTotales(nombre))
                              .arg(Config::TOTAL_NIVELES * Config::ESTRELLAS_MAX));
    lblAviso->clear();
}

// ---------------- Cambiar usuario ----------------

void PerfilScreen::alCambiarUsuario()
{
    // Primer campo: texto normal (el nombre). Segundo: contrasena (hace falta para confirmar).
    dialogo->mostrarFormulario("Cambiar usuario", "Guardar", "Nuevo usuario",
                               "Tu contraseña actual", QString(), true);
}

// >>> REPISA DE MENSAJES: un texto por cada resultado posible de cambiarNombre().
void PerfilScreen::alAceptarDialogo()
{
    const QString nuevo = dialogo->textoCampo(0).trimmed();
    const QString clave = dialogo->textoCampo(1);

    if (nuevo.isEmpty() || clave.isEmpty()) {
        dialogo->mostrarError("Escribe el usuario nuevo y tu contraseña.");
        return;
    }

    switch (gestor->cambiarNombre(usuario, nuevo, clave)) {
    case ResultadoCambioNombre::Ok:
        dialogo->cerrar();
        actualizar(nuevo);
        emit usuarioCambiado(nuevo);              // main.cpp actualiza el resto del juego
        mostrarAviso("Tu usuario fue cambiado.", "#5cff9d");
        break;
    case ResultadoCambioNombre::ClaveIncorrecta:
        dialogo->mostrarError("La contraseña es incorrecta.");
        break;
    case ResultadoCambioNombre::NombreInvalido:
        dialogo->mostrarError("El usuario debe tener de 3 a 16 letras, números o guion bajo.");
        break;
    case ResultadoCambioNombre::IgualAlActual:
        dialogo->mostrarError("Ese ya es tu usuario.");
        break;
    case ResultadoCambioNombre::NombreEnUso:
        dialogo->mostrarError("Ese usuario ya existe. Elige otro.");
        break;
    case ResultadoCambioNombre::ErrorGuardado:
        dialogo->mostrarError("No se pudo guardar el cambio en el archivo.");
        break;
    case ResultadoCambioNombre::UsuarioNoExiste:
        dialogo->mostrarError("No se encontró tu cuenta.");
        break;
    }
}

void PerfilScreen::mostrarAviso(const QString &texto, const QString &color)
{
    lblAviso->setStyleSheet(QString("color: %1; font-size: 13px; font-weight: bold;").arg(color));
    lblAviso->setText(texto);
    QTimer::singleShot(3000, this, [this]() { lblAviso->clear(); });
}

void PerfilScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
