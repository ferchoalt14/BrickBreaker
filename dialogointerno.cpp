#include "skinboton.h"
#include "dialogointerno.h"
#include <QHBoxLayout>
#include <QPainter>
#include <QStyle>
#include <QVBoxLayout>

namespace {
    // >>> REPISA DE MEDIDAS: ancho de la ventana y margen interno (el texto se mide con estos numeros)
    const int ANCHO_TARJETA = 500;
    const int MARGEN        = 30;
}

DialogoInterno::DialogoInterno(QWidget *pantalla)
    : QWidget(pantalla)
{
    setFocusPolicy(Qt::StrongFocus);
    construirInterfaz();
    hide();
}

// >>> REPISA DE ESTILO: colores y tamanos de la ventana. Todo el aspecto esta en este texto.
void DialogoInterno::construirInterfaz()
{
    setStyleSheet(
        "QFrame#tarjeta { background-color: rgba(8, 10, 30, 245); border: 2px solid #00e5ff;"
        "  border-radius: 14px; }"
        "QFrame#tarjeta[peligro=\"true\"] { border: 2px solid #ff3c8e; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }"
        "QLabel#titulo { color: #00e5ff; font-size: 22px; font-weight: bold; }"
        "QFrame#tarjeta[peligro=\"true\"] QLabel#titulo { color: #ff3c8e; }"
        "QLabel#error { color: #ff5c7a; font-size: 13px; }"
        "QLineEdit { background-color: #0d1233; color: white; border: 1px solid #7a3cff;"
        "  border-radius: 6px; padding: 8px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #00e5ff; }"
        "QCheckBox { background: transparent; color: #e8f6ff; font-size: 13px; spacing: 8px; }"
        "QCheckBox::indicator { width: 16px; height: 16px; border: 1px solid #00e5ff;"
        "  border-radius: 3px; background-color: #0d1233; }"
        "QCheckBox::indicator:checked { background-color: #00e5ff; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; padding: 10px 18px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#cancelar { background-color: #1b2150; border: 1px solid #2a3280; }"
        "QPushButton#cancelar:hover { background-color: #2a3280; }"
        "QPushButton#aceptar[peligro=\"true\"] { background-color: #d62d75; }"
        "QPushButton#aceptar[peligro=\"true\"]:hover { background-color: #ff3c8e; }"
    );

    QVBoxLayout *externo = new QVBoxLayout(this);
    externo->setContentsMargins(0, 0, 0, 0);

    tarjeta = new QFrame(this);
    tarjeta->setObjectName("tarjeta");
    tarjeta->setFixedWidth(ANCHO_TARJETA);

    QVBoxLayout *layout = new QVBoxLayout(tarjeta);
    layout->setContentsMargins(MARGEN, 24, MARGEN, 24);
    layout->setSpacing(10);

    lblTitulo = new QLabel(tarjeta);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);

    lblTexto = new QLabel(tarjeta);
    lblTexto->setWordWrap(true);
    lblTexto->setAlignment(Qt::AlignCenter);

    layout->addWidget(lblTitulo);
    layout->addWidget(lblTexto);

    // Campos de texto (solo los usa el formulario de clave)
    for (int i = 0; i < CAMPOS; ++i) {
        esClave[i] = true;
        campos[i] = new QLineEdit(tarjeta);
        campos[i]->setEchoMode(QLineEdit::Password);
        campos[i]->setMaxLength(32);
        layout->addWidget(campos[i]);
        connect(campos[i], &QLineEdit::returnPressed, this, [this]() { emit aceptado(); });
    }

    chkMostrar = new QCheckBox("Mostrar contraseñas", tarjeta);
    connect(chkMostrar, &QCheckBox::toggled, this, [this](bool visible) {
        for (int i = 0; i < CAMPOS; ++i) {
            if (esClave[i]) {                     // solo los campos de contrasena
                if (visible) {
                    campos[i]->setEchoMode(QLineEdit::Normal);
                } else {
                    campos[i]->setEchoMode(QLineEdit::Password);
                }
            }
        }
    });
    layout->addWidget(chkMostrar);

    lblError = new QLabel(tarjeta);
    lblError->setObjectName("error");
    lblError->setWordWrap(true);
    lblError->setAlignment(Qt::AlignCenter);
    layout->addWidget(lblError);

    btnCancelar = new QPushButton(tarjeta);
    SkinBoton::aplicarRegreso(btnCancelar);
    btnCancelar->setObjectName("cancelar");
    btnCancelar->setCursor(Qt::PointingHandCursor);
    btnAceptar = new QPushButton(tarjeta);
    btnAceptar->setObjectName("aceptar");
    btnAceptar->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *filaBotones = new QHBoxLayout;
    filaBotones->setSpacing(10);
    filaBotones->addWidget(btnCancelar);
    filaBotones->addWidget(btnAceptar);
    layout->addLayout(filaBotones);

    externo->addStretch();
    externo->addWidget(tarjeta, 0, Qt::AlignHCenter);
    externo->addStretch();

    connect(btnAceptar, &QPushButton::clicked, this, &DialogoInterno::aceptado);
    connect(btnCancelar, &QPushButton::clicked, this, &DialogoInterno::cancelado);
}

// Parte comun a todas las plantillas: tapa toda la pantalla y pone el titulo.
void DialogoInterno::prepararVentana(const QString &titulo, bool peligro)
{
    setGeometry(0, 0, parentWidget()->width(), parentWidget()->height());
    lblTitulo->setText(titulo);
    lblError->clear();

    // La propiedad "peligro" activa los colores rosados del stylesheet
    tarjeta->setProperty("peligro", peligro);
    btnAceptar->setProperty("peligro", peligro);
    if (peligro) {
        btnAceptar->setStyleSheet(QString());
    } else {
        btnAceptar->setStyleSheet(SkinBoton::estilo());
    }
    auto refrescarEstilo = [](QWidget *w) {       // vuelve a leer el stylesheet con la propiedad nueva
        w->style()->unpolish(w);
        w->style()->polish(w);
    };
    refrescarEstilo(tarjeta);
    refrescarEstilo(lblTitulo);
    refrescarEstilo(btnAceptar);
    raise();
    show();
}

void DialogoInterno::ocultarCampos()
{
    for (int i = 0; i < CAMPOS; ++i) {
        campos[i]->hide();
        campos[i]->clear();
    }
    chkMostrar->hide();
    chkMostrar->setChecked(false);
}

// ---------- PLANTILLA 1: pregunta de si / no ----------
void DialogoInterno::mostrarPregunta(const QString &titulo, const QString &texto,
                                     const QString &textoSi, const QString &textoNo, bool peligro)
{
    ocultarCampos();
    lblTexto->setText(texto);
    // Se reserva la altura que necesita el texto (si no, el texto largo se corta)
    lblTexto->setMinimumHeight(lblTexto->heightForWidth(ANCHO_TARJETA - 2 * MARGEN) + 10);
    lblTexto->show();
    btnAceptar->setText(textoSi);
    btnCancelar->setText(textoNo);
    prepararVentana(titulo, peligro);
    setFocus();                                   // para que Esc funcione
}

// ---------- PLANTILLA 2: formulario de hasta tres campos ----------
// Un campo con el texto vacio no se muestra. Si "primeroEsTexto" es true, el primer campo
// muestra lo que se escribe (por ejemplo un nombre); los demas esconden el texto (contrasenas).
void DialogoInterno::mostrarFormulario(const QString &titulo, const QString &textoAceptar,
                                       const QString &campo1, const QString &campo2,
                                       const QString &campo3, bool primeroEsTexto)
{
    const QString textos[CAMPOS] = { campo1, campo2, campo3 };
    bool hayClaves = false;
    for (int i = 0; i < CAMPOS; ++i) {
        esClave[i] = !(i == 0 && primeroEsTexto);
        campos[i]->clear();
        if (esClave[i]) {
            campos[i]->setEchoMode(QLineEdit::Password);
        } else {
            campos[i]->setEchoMode(QLineEdit::Normal);
        }
        campos[i]->setPlaceholderText(textos[i]);
        campos[i]->setVisible(!textos[i].isEmpty());
        hayClaves = hayClaves || (esClave[i] && !textos[i].isEmpty());
    }
    chkMostrar->setChecked(false);
    chkMostrar->setVisible(hayClaves);
    lblTexto->hide();
    btnAceptar->setText(textoAceptar);
    btnCancelar->setText("Cancelar");
    prepararVentana(titulo, false);
    campos[0]->setFocus();
}

// Atajo: formulario de cambio de contrasena (actual, nueva, confirmar)
void DialogoInterno::mostrarFormularioClave(const QString &titulo, const QString &textoAceptar)
{
    mostrarFormulario(titulo, textoAceptar, "Contraseña actual", "Nueva contraseña",
                      "Confirmar nueva contraseña");
}

QString DialogoInterno::textoCampo(int indice) const
{
    if ((indice >= 0 && indice < CAMPOS)) { return campos[indice]->text(); }
    return QString();
}

void DialogoInterno::mostrarError(const QString &texto)
{
    lblError->setText(texto);
}

void DialogoInterno::cerrar()
{
    for (int i = 0; i < CAMPOS; ++i) {
        campos[i]->clear();                       // no se queda ninguna contrasena en memoria
    }
    lblError->clear();
    hide();
}

// Fondo negro semitransparente: el juego se sigue viendo, pero apagado.
void DialogoInterno::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), QColor(0, 0, 0, 170));
}

void DialogoInterno::mousePressEvent(QMouseEvent *event)
{
    event->accept();                              // los clics NO pasan a la pantalla de abajo
}

void DialogoInterno::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        emit cancelado();
        return;
    }
    QWidget::keyPressEvent(event);
}
