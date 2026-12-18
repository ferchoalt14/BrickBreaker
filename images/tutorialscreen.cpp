#include "catalogopowerups.h"
#include "efectossonido.h"
#include "skinboton.h"
#include "tutorialscreen.h"
#include "configjuego.h"
#include "resultado.h"
#include "skinbola.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QPainter>
#include <QVBoxLayout>

namespace {
    // Medidas de Isa y del cuadro de texto (la ventana mide 820 x 620)
    const int ISA_ANCHO = 250;
    const int ISA_ALTO  = 400;

    // Etiqueta de texto con ajuste de linea (acepta HTML basico)
    QLabel *crearTexto(const QString &texto, int tamanoPx = 14, const QString &color = "#e8f6ff")
    {
        QLabel *l = new QLabel(texto);
        l->setWordWrap(true);
        l->setTextFormat(Qt::RichText);
        l->setStyleSheet(QString("font-size: %1px; color: %2;").arg(tamanoPx).arg(color));
        return l;
    }

    // Recorta una imagen de Isa a su figura (sin el espacio vacio) y la escala
    QPixmap cargarIsa(const QString &ruta)
    {
        QPixmap original(ruta);
        if (original.isNull()) {
            return QPixmap();
        }
        // La figura ocupa casi todo el alto; su borde de abajo coincide con el de la imagen
        QPixmap recorte = original.copy(QRect(204, 18, 222, original.height() - 18));
        return recorte.scaled(ISA_ANCHO, ISA_ALTO, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
}

TutorialScreen::TutorialScreen(QWidget *parent)
    : QWidget(parent), paginaActual(0)
{
    fondo = QPixmap(":/images/menuScreen.jpg");
    isaFrente = cargarIsa(":/images/isaFront.png");
    isaLado = cargarIsa(":/images/isaSide.png");

    setFixedSize(820, 620);
    construirInterfaz();
    mostrarPagina(0);
}

void TutorialScreen::construirInterfaz()
{
    setStyleSheet(
        "QFrame#panel { background-color: rgba(0, 0, 0, 225);"
        "  border: 2px solid #00e5ff; border-radius: 14px; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }"
        "QLabel#titulo { color: #ffd24a; font-size: 24px; font-weight: bold; }"
        "QLabel#pagina { color: #8fb8cc; font-size: 13px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 6px; padding: 10px 22px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#saltar { background-color: #1b2150; border: 2px solid #ff3c8e; }"
        "QPushButton#saltar:hover { background-color: #ff3c8e; }"
    );

    // Isa: esquina inferior izquierda, pegada al borde de abajo
    lblIsa = new QLabel(this);
    lblIsa->setGeometry(8, 620 - ISA_ALTO, ISA_ANCHO, ISA_ALTO);
    lblIsa->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);

    // Cuadro de dialogo a la derecha de Isa
    QFrame *panel = new QFrame(this);
    panel->setObjectName("panel");
    panel->setGeometry(270, 26, 530, 568);

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(22, 18, 22, 18);
    layout->setSpacing(10);

    lblTitulo = new QLabel(panel);
    lblTitulo->setObjectName("titulo");

    paginas = new QStackedWidget(panel);
    paginas->addWidget(crearPaginaIntro());
    paginas->addWidget(crearPaginaBasico());
    paginas->addWidget(crearPaginaLadrillos());
    paginas->addWidget(crearPaginaPowerUps());
    paginas->addWidget(crearPaginaEuroDolares());
    paginas->addWidget(crearPaginaTienda());

    btnSaltar = new QPushButton("Saltar tutorial", panel);
    SkinBoton::aplicarRegreso(btnSaltar);
    btnSaltar->setObjectName("saltar");
    btnSiguiente = new QPushButton(panel);
    SkinBoton::aplicar(btnSiguiente);
    lblPagina = new QLabel(panel);
    lblPagina->setObjectName("pagina");
    lblPagina->setAlignment(Qt::AlignCenter);

    QHBoxLayout *botones = new QHBoxLayout();
    botones->addWidget(btnSaltar);
    botones->addStretch();
    botones->addWidget(lblPagina);
    botones->addStretch();
    botones->addWidget(btnSiguiente);

    layout->addWidget(lblTitulo);
    layout->addWidget(paginas, 1);
    layout->addLayout(botones);

    connect(btnSiguiente, &QPushButton::clicked, this, &TutorialScreen::alPresionarSiguiente);
    connect(btnSaltar, &QPushButton::clicked, this, &TutorialScreen::tutorialTerminado);
}

// ---------------- Paginas ----------------

QWidget *TutorialScreen::crearPaginaIntro()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 8, 0, 0);
    l->setSpacing(14);

    l->addWidget(crearTexto("Hola, me llamo <b>Isa</b> y soy tu asistente personal en el "
                            "camino a la rebelión.", 18));
    l->addWidget(crearTexto("Los muros de las megacorporaciones no se van a romper solos, y "
                            "en Synth Pedro Sula cada ladrillo que cae es un paso hacia la libertad."));
    l->addWidget(crearTexto("Antes de que salgas a los <b>Barrios bajos</b> déjame enseñarte lo "
                            "básico: cómo se juega, qué ladrillos te vas a encontrar y qué "
                            "power-ups pueden salvarte la vida."));
    l->addWidget(crearTexto("¿Listo? Puedes seguir conmigo o saltarte el tutorial si ya sabes lo que haces.",
                            14, "#8fb8cc"));
    l->addStretch();
    return pagina;
}

// tutorial.jpg con tres marcas numeradas: 1 ladrillos, 2 pelota, 3 paleta
QPixmap TutorialScreen::crearTableroAnotado() const
{
    QPixmap base(":/images/tutorial.jpg");
    if (base.isNull()) {
        return base;
    }
    QPainter p(&base);
    p.setRenderHint(QPainter::Antialiasing);
    QFont f = p.font();
    f.setPixelSize(70);
    f.setBold(true);
    p.setFont(f);

    struct Marca { int x; int y; const char *numero; };
    const Marca marcas[3] = { {513, 190, "1"}, {650, 383, "2"}, {690, 742, "3"} };
    for (int i = 0; i < 3; ++i) {
        p.setPen(QPen(QColor("#0a0e1a"), 6));
        p.setBrush(QColor("#ffd24a"));
        p.drawEllipse(QPoint(marcas[i].x, marcas[i].y), 50, 50);
        p.drawText(QRect(marcas[i].x - 50, marcas[i].y - 50, 100, 100), Qt::AlignCenter,
                   marcas[i].numero);
    }
    p.end();
    return base.scaled(270, 217, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

QWidget *TutorialScreen::crearPaginaBasico()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 4, 0, 0);
    l->setSpacing(12);

    QLabel *tablero = new QLabel;
    tablero->setPixmap(crearTableroAnotado());
    tablero->setFixedSize(272, 219);
    tablero->setStyleSheet("border: 1px solid #00e5ff;");

    QVBoxLayout *leyenda = new QVBoxLayout;
    leyenda->setSpacing(8);
    const QString oro = "<b style=\"color:#ffd24a\">";
    leyenda->addWidget(crearTexto(oro + "1 · Ladrillos.</b> Rómpelos todos para ganar el nivel.", 13));
    leyenda->addWidget(crearTexto(oro + "2 · Pelota.</b> Rebota en las paredes, los ladrillos y tu paleta.", 13));
    leyenda->addWidget(crearTexto(oro + "3 · Paleta.</b> Es tu herramienta: no dejes caer la pelota.", 13));
    leyenda->addStretch();

    QHBoxLayout *arriba = new QHBoxLayout;
    arriba->setSpacing(14);
    arriba->addWidget(tablero);
    arriba->addLayout(leyenda, 1);
    l->addLayout(arriba);

    l->addWidget(crearTexto(oro + "Controles:</b> mueve la paleta con las flechas ← →. Si prefieres usar "
                            "las teclas A / D, cámbialo en <b>Configuración</b> cuando quieras. "
                            "Con <b>Esc</b> pausas el juego.", 13));
    l->addWidget(crearTexto(oro + "Rebote:</b> si la pelota golpea el centro de la paleta sale casi recta "
                            "hacia arriba; si golpea un extremo sale más inclinada.", 13));
    l->addWidget(crearTexto(QString(oro + "Vidas y tiempo:</b> empiezas con %1 vidas y cada nivel tiene un "
                            "tiempo límite. Si la pelota cae pierdes una vida; sin vidas o sin tiempo, "
                            "pierdes el nivel.").arg(Config::VIDAS_INICIALES), 13));
    l->addStretch();
    return pagina;
}

QWidget *TutorialScreen::crearPaginaLadrillos()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 4, 0, 0);
    l->setSpacing(8);      // 5 tipos de ladrillo: espaciado compacto para que quepan

    l->addWidget(crearTexto("Los muros no son todos iguales. Fíjate en el color:", 14, "#8fb8cc"));

    struct Tipo { const char *claro; const char *oscuro; const char *borde; QString titulo; QString texto; };
    const Tipo tipos[5] = {
        { "#9aa7b4", "#4d5963", "#262d34", "Normal",
          "Se rompe con 1 golpe." },
        { "#6f9bc4", "#2f4f6e", "#16293b", "Reforzado",
          "Aguanta 2 golpes y cambia de color al dañarse." },
        { "#9a86d6", "#3f2f75", "#1f1640", "Blindado",
          "Aguanta 3 golpes: morado, azul y naranja antes de romperse." },
        { "#4a5058", "#262b31", "#00e5ff", "Indestructible",
          "Metal puro: no se rompe, solo rebota la pelota. Rodéalo." },
        { "#ff5a4a", "#8f1a14", "#ffb02e", "Explosivo",
          "Aguanta 2 golpes y al romperse golpea 2 veces a los ladrillos pegados a él." },
    };
    for (int i = 0; i < 5; ++i) {
        QLabel *muestra = new QLabel;
        muestra->setFixedSize(84, 30);
        muestra->setStyleSheet(QString("background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
                                       " stop:0 %1, stop:1 %2); border: 2px solid %3; border-radius: 3px;")
                                   .arg(tipos[i].claro, tipos[i].oscuro, tipos[i].borde));

        QVBoxLayout *texto = new QVBoxLayout;
        texto->setSpacing(1);
        texto->addWidget(crearTexto("<b>" + tipos[i].titulo + "</b>", 15, "#ffd24a"));
        texto->addWidget(crearTexto(tipos[i].texto, 13));

        QHBoxLayout *fila = new QHBoxLayout;
        fila->setSpacing(14);
        fila->addWidget(muestra, 0, Qt::AlignTop);
        fila->addLayout(texto, 1);
        l->addLayout(fila);
    }

    l->addWidget(crearTexto("En niveles avanzados algunas filas se desplazan de lado a lado: "
                            "calcula bien tus rebotes.", 13, "#8fb8cc"));
    l->addStretch();
    return pagina;
}

QWidget *TutorialScreen::crearPaginaPowerUps()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 4, 0, 0);
    l->setSpacing(7);

    l->addWidget(crearTexto("Al romper ciertos ladrillos cae una cápsula: atrápala con la paleta.",
                            13, "#8fb8cc"));

    struct Item { const char *icono; QString titulo; QString texto; };
    const Item items[6] = {
        { ":/images/plusPaleta.png", "Paleta grande",
          QString("Alarga tu paleta durante %1 s.").arg(datosPowerUp(TipoPowerUp::PaletaGrande).duracionS) },
        { ":/images/multiBall.png", "Multipelota",
          QString("Aparecen pelotas extra durante %1 s.").arg(datosPowerUp(TipoPowerUp::Multipelota).duracionS) },
        { ":/images/laserBall.png", "Láser",
          QString("Durante %1 s la pelota dispara un rayo: rompe también el ladrillo de atrás "
                  "y los reforzados caen de un solo golpe.").arg(datosPowerUp(TipoPowerUp::Laser).duracionS) },
        { ":/images/doublePts.png", "Puntos x2",
          QString("Todo lo que rompas vale el doble durante %1 s.").arg(datosPowerUp(TipoPowerUp::PuntosDobles).duracionS) },
        { ":/images/plusBall.png", "Bola extra",
          "Guarda una pelota de reserva: cuenta como una vida más." },
        { ":/images/minusPaleta.png", "¡Cuidado! Paleta chica",
          QString("<b>No es un power-up:</b> es una trampa que encoge tu paleta durante %1 s. "
                  "Esquívala.").arg(datosPowerUp(TipoPowerUp::PaletaChica).duracionS) },
    };
    for (int i = 0; i < 6; ++i) {
        const bool trampa = (i == 5);

        QLabel *icono = new QLabel;
        icono->setFixedSize(72, 44);
        icono->setAlignment(Qt::AlignCenter);
        QPixmap pm(items[i].icono);
        if (!pm.isNull()) {
            icono->setPixmap(pm.scaled(72, 44, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }

        QVBoxLayout *texto = new QVBoxLayout;
        texto->setSpacing(0);
        if (trampa) {
            texto->addWidget(crearTexto("<b>" + items[i].titulo + "</b>", 14, "#ff5c7a"));
        } else {
            texto->addWidget(crearTexto("<b>" + items[i].titulo + "</b>", 14, "#ffd24a"));
        }
        if (trampa) {
            texto->addWidget(crearTexto(items[i].texto, 12, "#ffb3c0"));
        } else {
            texto->addWidget(crearTexto(items[i].texto, 12, "#e8f6ff"));
        }

        QHBoxLayout *fila = new QHBoxLayout;
        fila->setSpacing(12);
        fila->addWidget(icono, 0, Qt::AlignVCenter);
        fila->addLayout(texto, 1);
        l->addLayout(fila);
    }
    l->addStretch();
    return pagina;
}

QWidget *TutorialScreen::crearPaginaEuroDolares()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 4, 0, 0);
    l->setSpacing(12);

    // Logo de la moneda (PNG sin fondo). Si el interruptor esta apagado o no carga, se omite.
    QPixmap logo(QString::fromUtf8(Config::EURODOLARES_ICONO_RUTA));
    if (Config::EURODOLARES_USAR_ICONO && !logo.isNull()) {
        QLabel *icono = new QLabel;
        icono->setStyleSheet("background: transparent;");
        icono->setPixmap(logo.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        icono->setAlignment(Qt::AlignCenter);
        l->addWidget(icono);
    }

    l->addWidget(crearTexto("<b style=\"color:#ffd24a\">EuroDolares</b> es la moneda de la rebelión.", 16));
    l->addWidget(crearTexto("Cada vez que ganas un nivel se suman a tu cuenta, y los verás subir en la "
                            "pantalla de victoria:", 13));

    QString premios;
    for (int nivel = 1; nivel <= Config::NIVELES_DISPONIBLES; ++nivel) {
        premios += QString("• %1: <b style=\"color:#ffd24a\">+%2</b><br>")
                       .arg(nombreDeNivel(nivel)).arg(Config::datosNivel(nivel).eurodolares);
    }
    l->addWidget(crearTexto(premios, 13));

    l->addWidget(crearTexto(QString("¿Quieres farmear? En el mapa está el <b style=\"color:#ffd24a\">Modo libre</b>: "
                            "partida sin fin con vidas infinitas. Cada ronda aumenta la dificultad con bloques resistentes, obstáculos y filas móviles. Cada ronda completada da +%1.")
                            .arg(Config::LIBRE_EURODOLARES_POR_ESCENARIO), 13));
    l->addWidget(crearTexto("Puedes gastar tus EuroDolares en la tienda de Pops. ¡Te la enseñaré ahora!", 13, "#8fb8cc"));
    l->addStretch();
    return pagina;
}

QWidget *TutorialScreen::crearPaginaTienda()
{
    QWidget *pagina = new QWidget;
    QVBoxLayout *l = new QVBoxLayout(pagina);
    l->setContentsMargins(0, 8, 0, 0);
    l->setSpacing(12);
    l->addWidget(crearTexto("Antes de irte, tienes que conocer a <b>Pops</b>. En su tienda puedes comprar y equipar apariencias para tus bolas.", 16));
    l->addWidget(crearTexto("Desde el menú principal entra en <b>Perfil</b> y pulsa <b>Apariencia de las bolas</b> para visitar su taller.", 14));
    QHBoxLayout *muestras = new QHBoxLayout;
    const int ejemplos[] = {4, 8, 11, 13};
    for (int indice : ejemplos) {
        QVBoxLayout *columna = new QVBoxLayout;
        QLabel *sprite = new QLabel;
        sprite->setPixmap(SkinBola::pixmapJuego(indice).scaled(72, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        sprite->setAlignment(Qt::AlignCenter);
        QLabel *nombre = crearTexto(QString::fromUtf8(SkinBola::nombre(indice)), 12, "#ffd24a");
        nombre->setAlignment(Qt::AlignCenter);
        columna->addWidget(sprite);
        columna->addWidget(nombre);
        muestras->addLayout(columna, 1);
    }
    l->addLayout(muestras);
    l->addWidget(crearTexto("Las apariencias solo cambian el aspecto de tu pelota, no sus físicas. Puedes equipar las que ya compraste.", 14));
    l->addWidget(crearTexto(QString("¿Te faltan monedas? Entra al <b>Modo libre</b> desde el mapa. Gabs te enseñará a entrenar y ganar %1 EuroDolares por simulación completada.").arg(Config::LIBRE_EURODOLARES_POR_ESCENARIO), 14));
    l->addStretch();
    return pagina;
}

// ---------------- Navegacion ----------------

void TutorialScreen::mostrarPagina(int indice)
{
    paginaActual = indice;
    paginas->setCurrentIndex(indice);

    // La primera pagina no lleva titulo: ya empieza con el saludo de Isa
    static const char *titulos[TOTAL_PAGINAS] = {
        "", "Lo básico", "Los ladrillos", "Power-ups", "EuroDolares", "La tienda de Pops"
    };
    lblTitulo->setText(titulos[indice]);
    lblTitulo->setVisible(indice != 0);

    // Isa alterna entre mirar al frente y mirar de lado en cada pagina
    if ((indice % 2 == 0)) {
        lblIsa->setPixmap(isaFrente);
    } else {
        lblIsa->setPixmap(isaLado);
    }

    lblPagina->setText(QString("%1 / %2").arg(indice + 1).arg(TOTAL_PAGINAS));
    if (indice == TOTAL_PAGINAS - 1) {
        btnSiguiente->setText("¡Entendido!");
    } else {
        btnSiguiente->setText("Seguir");
    }
}

void TutorialScreen::iniciar()
{
    mostrarPagina(0);
    EfectosSonido::dialogo();
}

void TutorialScreen::alPresionarSiguiente()
{
    if (paginaActual < TOTAL_PAGINAS - 1) {
        mostrarPagina(paginaActual + 1);
        EfectosSonido::dialogo();
    } else {
        emit tutorialTerminado();
    }
}

void TutorialScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
