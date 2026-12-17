#include "efectossonido.h"
#include "skinboton.h"
#include "bolasscreen.h"
#include "gestorusuarios.h"
#include "configjuego.h"
#include <QFont>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPolygon>
#include <QRandomGenerator>
#include <QSettings>
#include <QStyle>

// ============================================================
//  CONTENIDO DE LA TIENDA (aqui se editan los textos)
// ============================================================
namespace {

// true = Pops se presenta SIEMPRE (util para probar la introduccion). En el juego final: false.
constexpr bool SIEMPRE_PRESENTARSE = false;

// El nombre, la imagen y el PRECIO de cada bola estan en skinbola.cpp (SkinBola), en el mismo orden.
struct Producto {
    const char *descripcion;   // sale en la ficha (la resistencia no entiende bien que son)
    const char *frase;         // lo que dice Pops al tocarla
};

const Producto PRODUCTOS[BolasScreen::TOTAL_BOLAS] = {
    { "Esfera de demolición estándar, la que usamos en la calle. Pesada, simple y lista para reventar bloques sin complicarse.",
      "La de siempre. Esa no falla, la tienes de regalo." },
    { "Un artefacto sacado de viejas máquinas de recreo. Nadie sabe cómo sigue funcionando después de tanto tiempo, y mejor no preguntar.",
      "Chiquita, pero explota. Nunca he sabido por qué." },
    { "Algo vivo palpita ahí adentro, como un feto en la oscuridad. No la dejes sola de noche. En serio.",
      "Tiene algo adentro. Y creo que me mira." },
    { "Un montón de espejos que tiran luces raras, como de antros de antes. No sé de qué época salió, pero brilla duro.",
      "La encontré en un antro viejo. Todavía brilla, ¿lo ves?" },
    { "Emana un aura que no entendemos, y nos da miedo verla tan encendida. Los viejos dicen que hay más como ella.",
      "No la mires mucho rato. Se pone más caliente." },
    { "Una bola ocho autografiada por alguien que jura y perjura que es famoso. En el sector nadie sabe quién es.",
      "Firmada por un tal Fercho. Dice que es famoso." },
    { "Un amuleto hallado entre escombros de edificios viejos. Atrás tiene letras que no entendemos, pero parecen hablar de luz.",
      "Salió de entre unos escombros. Algo habla de luz." },
    { "Un holograma baila adentro: una mujer que se parece a una actriz de los viejos archivos de cine. Nos mira cuando no la miramos.",
      "Ella baila sola. Yo no le doy cuerda, lo juro." },
    { "Una cabeza metida en un tanque criogénico. Ojalá, al hacerla pedazos, sirva de algo para nuestra rebelión.",
      "Una cabeza congelada. Mejor ella que uno de nosotros." },
    { "Una rebanada de comida sintética, entera y apetitosa. Nadie entiende por qué no se echa a perder. Yo no la he probado. Todavía.",
      "No se pudre. Llevo años mirándola. No la toques." },
    { "Aparato redondo y raro, hecho para encerrar criaturas, como en esas historias viejas de pokémon. Aquí solo encierra ladrillos.",
      "Seguro la hicieron para encerrar bichos. Hoy, ladrillos." },
    { "La cabeza arrancada de una máquina de Altamirano Robotics, los malditos que levantan muros por toda la ciudad. Dársela a los bloques se siente personal.",
      "De esos de Altamirano. Pegarles con su propia cabeza... eso sí es justicia." },
    { "Un vinilo viejo que alguien asocia con un tal Travis Scott y su disco \"Rodeo\". Aquí ya nadie sabe qué es un vinilo.",
      "Dicen que es de un tal Travis. Aquí nadie sabe qué es un vinilo." },
    { "Un emblema con vibra de leyenda rebelde, muy al estilo de Johnny Silverhand. Ideal para llevarle la contraria al sistema.",
      "Esa tiene espíritu de rebelde. De los que no se rinden." },
    { "Emana una energía fuera de nuestra comprensión, de esas cosas raras de libros viejos que nadie termina de entender.",
      "Está en unos libros viejos que nadie entiende. Brilla raro." },
};

// Primera visita: Pops se presenta (una linea tras otra)
const char *INTRODUCCION[] = {
    "Ey, ey... baja la voz. Tú debes ser el maje del que me hablaron.",
    "Soy Pops. Este taller no existe, y tú nunca estuviste aquí.",
    "Rescato reliquias de entre los escombros: esferas, amuletos, cosas raras de antes.",
    "Nadie sabe bien qué son. Yo solo sé que revientan bloques de Altamirano como si nada.",
    "Mira el stock, toca la que te llame y la vemos de cerca. Y aquí no se fía.",
};

// Visitas siguientes: saludo corto
const char *SALUDOS[] = {
    "Otra vez por aquí. ¿Qué se te antoja hoy?",
    "Pasa rápido y cierra. Mira el stock con calma.",
    "Ya volviste. Tengo cosas nuevas... o eso digo.",
};

// Pops suelta comentarios al azar mientras estas en la tienda
const char *CHARLA[] = {
    "Si ves un dron de Altamirano, tú no me conoces.",
    "Cada muro que cae es un barrio que vuelve a respirar.",
    "Esas reliquias aparecen entre los escombros. Nadie sabe de dónde salen.",
    "Ese de allá solo trabaja aquí. No le hables: suelda y no pregunta.",
    "Antes de los muros, esto eran calles. Yo todavía me acuerdo.",
    "¿Oíste eso? ...No, nada. Seguro fue el generador.",
    "Rebota rápido, piensa rápido. Así se les gana.",
    "Si algo brilla demasiado fuerte, no lo toques sin guantes.",
    "El que me debe plata ya sabe quién es.",
    "Los precios no se regatean. El que regatea mucho huele a policía.",
    "Los viejos archivos dicen que estas cosas eran juguetes. Qué cosas.",
};

// Compra hecha
const char *const COMPRA_OK[] = {
    "Trato hecho. Ya es tuya, y esta venta nunca ocurrió.",
    "Cuídala, que el barrio no te va a regalar otra. Equípala cuando quieras.",
    "Esa sí que sabe reventar muros. Ahora toca equiparla.",
};

// No alcanza el saldo (%1 = lo que falta)
const char *const SIN_SALDO[] = {
    "Te faltan %1 EuroDolares, maje. Rompe unos muros y vuelve.",
    "Con eso no alcanza: faltan %1. Aquí no se fía, ya te lo dije.",
    "Tu bolsillo está más vacío que mi generador. Faltan %1.",
};

// Equipar / desequipar
const char *const EQUIPADA[] = {
    "Buena elección. Saldrá en todos los niveles hasta que cambies.",
    "Puesta. Que se note en la calle.",
    "Esa va a rebotar con estilo. Ya está equipada.",
};
const char *const DESEQUIPADA[] = {
    "Vuelves a la de siempre. Esa nunca falla.",
    "Guardada. Sales con la básica otra vez.",
};

const char *FRASE_YA_TUYA   = "Esa ya es tuya, no te la cobro dos veces.";
const char *FRASE_ERROR     = "La caja se trabó y no pude anotar nada. Inténtalo otra vez.";
const char *FRASE_VOLVER    = "¿Algo más te llama la atención?";

constexpr int COLUMNAS_STOCK = 5;
constexpr int ANCHO_CASILLA  = 92;
constexpr int ALTO_CASILLA   = 106;

template <typename T, int N>
constexpr int cantidad(const T (&)[N]) { return N; }

// Una frase al azar de una lista de dialogos
template <int N>
QString elegir(const char *const (&lineas)[N])
{
    return QString::fromUtf8(lineas[QRandomGenerator::global()->bounded(N)]);
}

QFont fuenteMono(int px, bool negrita = true)
{
    QFont f;
    f.setFamilies({ "Consolas", "Courier New", "DejaVu Sans Mono", "monospace" });
    f.setStyleHint(QFont::Monospace);
    f.setPixelSize(px);
    f.setBold(negrita);
    return f;
}

// ---------------- Panel de chapa: sucio, rayado y atornillado ----------------
class PanelChapa : public QFrame
{
public:
    explicit PanelChapa(QWidget *parent) : QFrame(parent) {}

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        const QRect r = rect();
        p.fillRect(r, QColor(14, 11, 24, 228));

        // rayones fijos (siempre los mismos)
        QRandomGenerator g(2098);
        p.setPen(QPen(QColor(255, 255, 255, 16), 1));
        for (int i = 0; i < 34; ++i) {
            int x = g.bounded(r.width() - 20), y = g.bounded(r.height() - 10);
            p.drawLine(x, y, x + g.bounded(8, 46), y + g.bounded(-3, 4));
        }

        // marco de metal
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#2b2540"));
        p.drawRect(0, 0, r.width(), 3);
        p.drawRect(0, r.height() - 3, r.width(), 3);
        p.drawRect(0, 0, 3, r.height());
        p.drawRect(r.width() - 3, 0, 3, r.height());

        // linea de neon, delgada y recta, pegada al marco
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(255, 43, 214, 210), 1));
        p.drawRect(QRect(5, 5, r.width() - 11, r.height() - 11));

        // separador de la cabecera
        p.setPen(QPen(QColor(255, 43, 214, 200), 2));
        p.drawLine(6, 40, r.width() - 7, 40);

        // cinta de peligro abajo
        const int yc = r.height() - 13, alto = 6;
        p.setPen(Qt::NoPen);
        for (int x = 8, k = 0; x < r.width() - 14; x += 10, ++k) {
            if (k % 2) {
                p.setBrush(QColor(16, 14, 10, 230));
            } else {
                p.setBrush(QColor(201, 162, 39, 205));
            }
            QPolygon par;
            par << QPoint(x, yc + alto) << QPoint(x + 5, yc) << QPoint(x + 10, yc) << QPoint(x + 5, yc + alto);
            p.drawPolygon(par);
        }

        // tornillos
        const QPoint tornillos[4] = { QPoint(12, 12), QPoint(r.width() - 13, 12),
                                      QPoint(12, r.height() - 22), QPoint(r.width() - 13, r.height() - 22) };
        for (const QPoint &t : tornillos) {
            p.setBrush(QColor("#4b4466"));
            p.drawEllipse(t, 4, 4);
            p.setBrush(QColor("#8b84a8"));
            p.drawEllipse(t + QPoint(-1, -1), 1, 1);
        }
    }
};

// ---------------- Casilla de la repisa: reliquia + etiqueta de papel pegada con cinta ----------------
class CasillaBola : public QPushButton
{
public:
    CasillaBola(int indice, const QString &nombre, const QPixmap &bola, QWidget *parent = nullptr)
        : QPushButton(parent), idx(indice), etiqueta(nombre.mid(5).toUpper()), imagen(bola)
    {
        setFixedSize(ANCHO_CASILLA, ALTO_CASILLA);
        setCursor(Qt::PointingHandCursor);
        setFlat(true);
        setAttribute(Qt::WA_Hover);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        const bool encima = underMouse() || isDown();
        const QRect r = rect().adjusted(1, 1, -1, -1);
        // Estado que pone BolasScreen::refrescarCasillas: 0 = sin comprar, 1 = tuya, 2 = en uso, 3 = libre (modo dev)
        const int estado = property("estado").toInt();

        static const QPixmap skinNormal(":/images/boton.png");
        static const QPixmap skinHover(":/images/boton.png");
        static const QPixmap skinPressed(":/images/boton.png");
        QPixmap skin = skinNormal;
        if (isDown()) {
            skin = skinPressed;
        } else if (encima) {
            skin = skinHover;
        }
        if (skin.isNull()) p.fillRect(r, QColor(8, 6, 16, 236));
        else p.drawPixmap(r, skin);
        if (encima) {                                           // neon encendido
            p.setPen(QPen(QColor(255, 43, 214, 80), 4));
            p.drawRect(r.adjusted(-1, -1, 1, 1));
        }
        p.setBrush(Qt::NoBrush);
        QColor borde("#3b3350");
        if (estado == 2) {
            borde = QColor("#3dff9a");
        } else if (encima) {
            borde = QColor("#ff2bd6");
        }
        p.setPen(QPen(borde, 2));
        p.drawRect(r);

        p.setFont(fuenteMono(9));
        p.setPen(QColor("#6d6590"));
        p.drawText(QRect(7, 4, 40, 12), Qt::AlignLeft | Qt::AlignVCenter,
                   QString("#%1").arg(idx + 1, 2, 10, QChar('0')));

        // chip de estado, arriba a la derecha
        QString chip;
        QColor colorChip;
        switch (estado) {
        case 2:  chip = "EN USO"; colorChip = QColor("#3dff9a"); break;
        case 1:  chip = "TUYA";   colorChip = QColor("#00e5ff"); break;
        case 3:  chip = "DEV";    colorChip = QColor("#ff2bd6"); break;
        default: chip = QString::number(SkinBola::precio(idx)); colorChip = QColor("#ffd24a"); break;
        }
        p.setPen(colorChip);
        p.drawText(QRect(44, 4, 42, 12), Qt::AlignRight | Qt::AlignVCenter, chip);

        // la reliquia sobre su repisa
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 120));
        p.drawEllipse(QRect(21, 70, 50, 8));
        p.drawPixmap(QRect(14, 10, 64, 64), imagen);
        p.setPen(QPen(QColor("#4a3f66"), 2));
        p.drawLine(8, 77, ANCHO_CASILLA - 9, 77);

        // etiqueta de papel, un poco chueca, con su pedazo de cinta
        p.save();
        p.translate(ANCHO_CASILLA / 2.0, 92);
        p.rotate(((idx * 37) % 7 - 3) * 0.6);
        const QRectF papel(-41, -10, 82, 20);
        p.setPen(QPen(QColor(70, 58, 34), 1));
        p.setBrush(QColor("#cdbf94"));
        p.drawRect(papel);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 80));
        p.drawRect(QRectF(-9, -14, 18, 6));
        p.setFont(fuenteMono(10));
        p.setPen(QColor("#15110a"));
        p.drawText(papel, Qt::AlignCenter, etiqueta);
        p.restore();
    }

private:
    int idx;
    QString etiqueta;
    QPixmap imagen;
};

} // namespace

// ============================================================
//  PANTALLA
// ============================================================
BolasScreen::BolasScreen(GestorUsuarios *gestorUsuarios, QWidget *parent) : QWidget(parent),
    gestor(gestorUsuarios), modoDev(false), bolaDevEquipada(-1),
    bolaActual(-1), letrasMostradas(0), secLineas(nullptr), secTotal(0), secIndice(0), ultimaCharla(-1)
{
    fondo = QPixmap(":/images/ballsScreen.png");
    setFixedSize(820, 620);
    setFocusPolicy(Qt::StrongFocus);

    for (int i = 0; i < TOTAL_BOLAS; ++i) {
        bolasGrandes[i] = QPixmap(QString::fromUtf8(SkinBola::ruta(i)))
                              .scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        botones[i] = nullptr;
    }
    construirInterfaz();
}

void BolasScreen::construirInterfaz()
{
    const QString mono = "font-family: 'Consolas', 'Courier New', 'DejaVu Sans Mono', monospace;";
    setStyleSheet(
        // saldo: letrero de neon tosco
        "QLabel#saldo { background-color: rgba(10, 6, 18, 225); color: #ffd24a; font-size: 15px; font-weight: bold;"
        "  border: 2px solid #ffd24a; padding: 5px 12px; " + mono + " }"
        // cabecera del panel
        "QLabel#tituloPanel { color: #ff4fd8; font-size: 15px; font-weight: bold; background: transparent; " + mono + " }"
        "QLabel#contador { color: #8f87b3; font-size: 12px; font-weight: bold; background: transparent; " + mono + " }"
        "QPushButton#atras { background: #14101f; color: #ffb3f0; font-size: 12px; font-weight: bold;"
        "  border: 2px solid #ff2bd6; padding: 1px 8px; " + mono + " }"
        "QPushButton#atras:hover { background: #ff2bd6; color: #14101f; }"
        // scroll: barra cuadrada
        "QScrollArea { background: transparent; border: none; }"
        "QWidget#contenidoStock { background: transparent; }"
        "QScrollBar:vertical { background: #0c0914; width: 14px; border: 1px solid #3b3350; margin: 0; }"
        "QScrollBar::handle:vertical { background: #ff2bd6; min-height: 30px; border: 1px solid #14001a; }"
        "QScrollBar::handle:vertical:hover { background: #ff6be4; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }"
        // ficha
        "QWidget#ficha { background: transparent; }"
        "QLabel#imagenFicha { background: rgba(6, 4, 14, 240); border: 3px solid #3b3350; }"
        "QLabel#nombre { color: #ff4fd8; font-size: 22px; font-weight: bold; background: transparent; " + mono + " }"
        "QLabel#pieza { color: #7f78a3; font-size: 11px; font-weight: bold; background: transparent; " + mono + " }"
        "QLabel#precio { background: #cdbf94; color: #15110a; font-size: 12px; font-weight: bold;"
        "  border: 1px solid #463a22; padding: 2px; " + mono + " }"
        "QLabel#descripcion { color: #dfe7ff; font-size: 13px; background: transparent; " + mono + " }"
        "QPushButton#comprar { background-color: #1a1208; color: #ffa81f; font-size: 17px; font-weight: bold;"
        "  border: 3px solid #ffa81f; " + mono + " }"
        "QPushButton#comprar:hover { background-color: #ffa81f; color: #1a1208; }"
        "QPushButton#comprar[modo=\"equipar\"] { background-color: #08160f; color: #3dff9a; border-color: #3dff9a; }"
        "QPushButton#comprar[modo=\"equipar\"]:hover { background-color: #3dff9a; color: #08160f; }"
        "QPushButton#comprar[modo=\"quitar\"] { background-color: #1a0a16; color: #ff4fd8; border-color: #ff4fd8; }"
        "QPushButton#comprar[modo=\"quitar\"]:hover { background-color: #ff4fd8; color: #1a0a16; }"
        "QPushButton#comprar:disabled { background-color: #17141f; color: #6d6590; border-color: #3b3350; }"
        // recuadro de Pops: terminal sucia
        "QFrame#globo { background-color: rgba(8, 6, 16, 238); border: 2px solid #00e5ff; }"
        "QLabel#vendedor { background-color: #ff2bd6; color: #12000f; font-size: 12px; font-weight: bold;"
        "  padding-left: 8px; " + mono + " }"
        "QLabel#dialogo { color: #e8f6ff; font-size: 12px; background: transparent; " + mono + " }"
        // volver
        "QPushButton#volver { background-color: #14101f; color: #ffb3f0; font-size: 14px; font-weight: bold;"
        "  border: 3px solid #ff2bd6; " + mono + " }"
        "QPushButton#volver:hover { background-color: #ff2bd6; color: #14101f; }"
    );

    // Saldo arriba a la derecha
    lblSaldo = new QLabel(this);
    lblSaldo->setObjectName("saldo");
    lblSaldo->setAlignment(Qt::AlignCenter);
    lblSaldo->setGeometry(580, 16, 224, 38);

    // Panel de la tienda: del lado de Pops hasta el fondo del taller, debajo del letrero
    panel = new PanelChapa(this);
    panel->setGeometry(262, 296, 548, 264);

    lblTituloPanel = new QLabel("STOCK", panel);
    lblTituloPanel->setObjectName("tituloPanel");
    lblTituloPanel->setGeometry(18, 9, 300, 24);
    auto *brillo = new QGraphicsDropShadowEffect(lblTituloPanel);     // el neon del titulo
    brillo->setColor(QColor("#ff2bd6"));
    brillo->setBlurRadius(14);
    brillo->setOffset(0, 0);
    lblTituloPanel->setGraphicsEffect(brillo);

    lblContador = new QLabel(QString("%1 PIEZAS").arg(TOTAL_BOLAS), panel);
    lblContador->setObjectName("contador");
    lblContador->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    lblContador->setGeometry(400, 9, 138, 24);

    btnAtras = new QPushButton("< VOLVER AL STOCK", panel);
    SkinBoton::aplicarRegreso(btnAtras);
    btnAtras->setObjectName("atras");
    btnAtras->setGeometry(14, 8, 172, 26);
    btnAtras->setCursor(Qt::PointingHandCursor);
    connect(btnAtras, &QPushButton::clicked, this, [this]() {
        mostrarStock();
        decir(FRASE_VOLVER);
    });

    construirStock(panel);
    construirFicha(panel);

    // Recuadro de Pops: sobre su cabeza (el de la izquierda), sin tapar su cara
    globo = new QFrame(this);
    globo->setObjectName("globo");
    globo->setGeometry(14, 80, 276, 108);
    lblVendedor = new QLabel("POPS", globo);
    lblVendedor->setObjectName("vendedor");
    lblVendedor->setGeometry(0, 0, 276, 18);
    lblDialogo = new QLabel(globo);
    lblDialogo->setObjectName("dialogo");
    lblDialogo->setWordWrap(true);
    lblDialogo->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    lblDialogo->setGeometry(10, 24, 256, 78);

    timerTexto = new QTimer(this);
    timerTexto->setInterval(22);
    connect(timerTexto, &QTimer::timeout, this, &BolasScreen::avanzarTexto);
    timerSecuencia = new QTimer(this);
    timerSecuencia->setSingleShot(true);
    connect(timerSecuencia, &QTimer::timeout, this, &BolasScreen::siguienteLinea);
    timerCharla = new QTimer(this);
    timerCharla->setSingleShot(true);
    connect(timerCharla, &QTimer::timeout, this, &BolasScreen::soltarCharla);

    btnVolver = new QPushButton("< VOLVER AL PERFIL", this);
    SkinBoton::aplicarRegreso(btnVolver);
    btnVolver->setObjectName("volver");
    btnVolver->setFixedSize(230, 38);
    btnVolver->move(421, 572);
    btnVolver->setCursor(Qt::PointingHandCursor);
    connect(btnVolver, &QPushButton::clicked, this, &BolasScreen::volverClicked);

    mostrarStock();
}

// Pagina 1: la repisa (cuadricula con scroll)
void BolasScreen::construirStock(QFrame *panel)
{
    scroll = new QScrollArea(panel);
    scroll->setGeometry(10, 48, 528, 198);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->viewport()->setAutoFillBackground(false);

    QWidget *contenido = new QWidget;
    contenido->setObjectName("contenidoStock");
    QGridLayout *rejilla = new QGridLayout(contenido);
    rejilla->setContentsMargins(8, 4, 8, 4);
    rejilla->setHorizontalSpacing(12);
    rejilla->setVerticalSpacing(10);

    for (int i = 0; i < TOTAL_BOLAS; ++i) {
        QPushButton *b = new CasillaBola(i, QString::fromUtf8(SkinBola::nombre(i)), bolasGrandes[i]);
        b->setObjectName("casilla");
        b->setToolTip(QString::fromUtf8(SkinBola::nombre(i)));
        connect(b, &QPushButton::clicked, this, [this, i]() { mostrarFicha(i); });
        rejilla->addWidget(b, i / COLUMNAS_STOCK, i % COLUMNAS_STOCK);
        botones[i] = b;
    }
    rejilla->setRowStretch(rejilla->rowCount(), 1);
    scroll->setWidget(contenido);
}

// Pagina 2: ficha de una reliquia (se llena en mostrarFicha)
void BolasScreen::construirFicha(QFrame *panel)
{
    fichaPagina = new QWidget(panel);
    fichaPagina->setObjectName("ficha");
    fichaPagina->setGeometry(16, 50, 516, 196);

    lblImagen = new QLabel(fichaPagina);
    lblImagen->setObjectName("imagenFicha");
    lblImagen->setAlignment(Qt::AlignCenter);
    lblImagen->setGeometry(0, 0, 140, 140);

    lblPrecio = new QLabel("PRECIO: ¿¿¿???", fichaPagina);
    lblPrecio->setObjectName("precio");
    lblPrecio->setAlignment(Qt::AlignCenter);
    lblPrecio->setGeometry(8, 150, 124, 26);

    lblNombre = new QLabel(fichaPagina);
    lblNombre->setObjectName("nombre");
    lblNombre->setGeometry(158, 0, 358, 32);
    auto *brillo = new QGraphicsDropShadowEffect(lblNombre);
    brillo->setColor(QColor("#ff2bd6"));
    brillo->setBlurRadius(12);
    brillo->setOffset(0, 0);
    lblNombre->setGraphicsEffect(brillo);

    lblPieza = new QLabel(fichaPagina);
    lblPieza->setObjectName("pieza");
    lblPieza->setGeometry(158, 34, 358, 16);

    lblDescripcion = new QLabel(fichaPagina);
    lblDescripcion->setObjectName("descripcion");
    lblDescripcion->setWordWrap(true);
    lblDescripcion->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    lblDescripcion->setGeometry(158, 58, 358, 82);

    btnComprar = new QPushButton("COMPRAR", fichaPagina);
    SkinBoton::aplicar(btnComprar);
    btnComprar->setObjectName("comprar");
    btnComprar->setGeometry(158, 148, 358, 44);
    btnComprar->setCursor(Qt::PointingHandCursor);
    connect(btnComprar, &QPushButton::clicked, this, &BolasScreen::alPulsarAccion);
}

void BolasScreen::mostrarStock()
{
    bolaActual = -1;
    lblTituloPanel->show();
    lblContador->show();
    btnAtras->hide();
    fichaPagina->hide();
    scroll->show();
}

void BolasScreen::mostrarFicha(int indice)
{
    if (indice < 0 || indice >= TOTAL_BOLAS) {
        return;
    }
    bolaActual = indice;
    const Producto &p = PRODUCTOS[indice];

    lblImagen->setPixmap(bolasGrandes[indice].scaled(116, 116, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    lblNombre->setText(QString::fromUtf8(SkinBola::nombre(indice)).toUpper());
    lblPieza->setText(QString("PIEZA %1/%2  //  SIN GARANTIA").arg(indice + 1, 2, 10, QChar('0')).arg(TOTAL_BOLAS));
    lblDescripcion->setText(p.descripcion);

    refrescarFicha();

    lblTituloPanel->hide();
    lblContador->hide();
    btnAtras->show();
    scroll->hide();
    fichaPagina->show();
    decir(p.frase);
}

// ============================================================
//  ESTADO DE LAS BOLAS, COMPRA Y EQUIPAR
// ============================================================

bool BolasScreen::devActivo() const
{
    return Config::DEV_MODO_DISPONIBLE && modoDev;
}

// En modo dev todas son "mias" para poder probarlas; si no, solo las compradas (la Basica siempre lo es).
bool BolasScreen::esMia(int indice) const
{
    return devActivo() || gestor->tieneBola(usuarioActual, indice);
}

// La bola que se vera en el juego: en modo dev la de pruebas (si hay), si no la de la cuenta.
int BolasScreen::equipadaActual() const
{
    if (devActivo() && SkinBola::indiceValido(bolaDevEquipada)) {
        return bolaDevEquipada;
    }
    return gestor->bolaEquipada(usuarioActual);
}

void BolasScreen::refrescarSaldo()
{
    lblSaldo->setText(QString("EURODOLARES: %1").arg(gestor->euroDolares(usuarioActual)));
}

void BolasScreen::refrescarCasillas()
{
    const int equipada = equipadaActual();
    for (int i = 0; i < TOTAL_BOLAS; ++i) {
        int estado;
        if (i == equipada) {
            estado = 2;                                               // EN USO
        } else if (gestor->tieneBola(usuarioActual, i)) {
            estado = 1;                                               // TUYA
        } else {
            if (devActivo()) {
                estado = 3;
            } else {
                estado = 0;
            }                             // LIBRE (dev) / con precio
        }
        botones[i]->setProperty("estado", estado);
        botones[i]->update();
    }
    if (devActivo()) {
        lblContador->setText(QString("DEV: TODAS LIBRES"));
    } else {
        lblContador->setText(QString("%1 PIEZAS").arg(TOTAL_BOLAS));
    }
}

// Un solo boton en la ficha:  COMPRAR  ->  EQUIPAR  ->  DESEQUIPAR.
// La Basica no se puede "quitar" (es la de respaldo): equipada, su boton queda apagado.
void BolasScreen::refrescarFicha()
{
    if (bolaActual < 0) {
        return;
    }
    const int i = bolaActual;
    const int precio = SkinBola::precio(i);
    const bool compradaDeVerdad = gestor->tieneBola(usuarioActual, i);
    const bool equipada = (i == equipadaActual());

    QString textoPrecio;
    if (i == SkinBola::BASICA) {
        textoPrecio = "REGALO DE LA CASA";
    } else if (compradaDeVerdad) {
        textoPrecio = "YA ES TUYA";
    } else if (devActivo()) {
        textoPrecio = "DEV: GRATIS";
    } else {
        textoPrecio = QString("PRECIO: %1").arg(precio);
    }
    lblPrecio->setText(textoPrecio);

    // Si no alcanza el saldo, el precio se ve en rojo (el boton igual responde con la queja de Pops)
    const bool noAlcanza = !esMia(i) && gestor->euroDolares(usuarioActual) < precio;
    if (noAlcanza) {
        lblPrecio->setStyleSheet("color: #9b1c1c;");
    } else {
        lblPrecio->setStyleSheet("");
    }

    QString modo;
    if (!esMia(i)) {
        btnComprar->setText("COMPRAR");
        btnComprar->setEnabled(true);
    } else if (equipada && i == SkinBola::BASICA) {
        btnComprar->setText("EQUIPADA");
        btnComprar->setEnabled(false);
    } else if (equipada) {
        btnComprar->setText("DESEQUIPAR");
        btnComprar->setEnabled(true);
        modo = "quitar";
    } else {
        btnComprar->setText("EQUIPAR");
        btnComprar->setEnabled(true);
        modo = "equipar";
    }
    btnComprar->setProperty("modo", modo);
    btnComprar->style()->unpolish(btnComprar);                       // para que el estilo lea la propiedad nueva
    btnComprar->style()->polish(btnComprar);
    btnComprar->update();
}

void BolasScreen::alPulsarAccion()
{
    if (bolaActual < 0) {
        return;
    }
    const int i = bolaActual;
    if (!esMia(i)) {
        comprar(i);
    } else if (i == equipadaActual()) {
        equipar(SkinBola::BASICA);                                   // desequipar = volver a la Basica
    } else {
        equipar(i);
    }
}

void BolasScreen::comprar(int indice)
{
    const int saldoAntes = gestor->euroDolares(usuarioActual);
    switch (gestor->comprarBola(usuarioActual, indice)) {
    case ResultadoCompraBola::Ok:
        refrescarSaldo();
        refrescarCasillas();
        refrescarFicha();                                            // ahora el boton dice EQUIPAR
        decir(elegir(COMPRA_OK));
        break;
    case ResultadoCompraBola::SaldoInsuficiente:
        decir(QString::fromUtf8(SIN_SALDO[QRandomGenerator::global()->bounded(cantidad(SIN_SALDO))])
                  .arg(SkinBola::precio(indice) - saldoAntes));
        break;
    case ResultadoCompraBola::YaLaTiene:
        refrescarCasillas();
        refrescarFicha();
        decir(FRASE_YA_TUYA);
        break;
    default:
        decir(FRASE_ERROR);
        break;
    }
}

// Equipa la bola (o la Basica, que es "desequipar"). En modo dev solo cambia la bola de pruebas.
void BolasScreen::equipar(int indice)
{
    if (!esMia(indice)) {
        return;
    }
    if (devActivo()) {
        bolaDevEquipada = indice;
    } else if (!gestor->equiparBola(usuarioActual, indice)) {
        decir(FRASE_ERROR);
        return;
    }
    refrescarCasillas();
    refrescarFicha();
    if (indice == SkinBola::BASICA) {
        decir(elegir(DESEQUIPADA));
    } else {
        decir(elegir(EQUIPADA));
    }
}

void BolasScreen::setModoDev(bool activo)
{
    modoDev = Config::DEV_MODO_DISPONIBLE && activo;
    if (!modoDev) {
        bolaDevEquipada = -1;                                        // al salir del modo dev vuelve la bola de la cuenta
    }
    if (!usuarioActual.isEmpty()) {
        refrescarCasillas();
        refrescarFicha();
    }
}

void BolasScreen::setBolaDev(int indice)
{
    if (SkinBola::indiceValido(indice)) {
        bolaDevEquipada = indice;
    } else {
        bolaDevEquipada = -1;
    }
}

// ============================================================
//  DIALOGOS DE POPS
// ============================================================

// Frase suelta: corta cualquier secuencia en curso (el jugador hizo algo)
void BolasScreen::decir(const QString &texto)
{
    secLineas = nullptr;
    timerSecuencia->stop();
    decirLinea(texto);
}

// Escribe una linea con efecto de maquina de escribir
void BolasScreen::decirLinea(const QString &texto)
{
    EfectosSonido::dialogo();
    textoCompleto = texto;
    letrasMostradas = 0;
    lblDialogo->setText(QString());
    timerTexto->start();
    programarCharla();                                    // despues de hablar, espera para la siguiente
}

void BolasScreen::avanzarTexto()
{
    ++letrasMostradas;
    lblDialogo->setText(textoCompleto.left(letrasMostradas));
    if (letrasMostradas >= textoCompleto.size()) {
        timerTexto->stop();
        if (secLineas) {                                  // en una secuencia: pausa y sigue con la otra
            timerSecuencia->start(1300 + 24 * textoCompleto.size());
        }
    }
}

void BolasScreen::iniciarSecuencia(const char *const *lineas, int cantidadLineas)
{
    secLineas = lineas;
    secTotal = cantidadLineas;
    secIndice = 0;
    decirLinea(QString::fromUtf8(secLineas[0]));
}

void BolasScreen::siguienteLinea()
{
    if (!secLineas) {
        return;
    }
    ++secIndice;
    if (secIndice >= secTotal) {
        secLineas = nullptr;                              // se acabo la presentacion
        programarCharla();
        return;
    }
    decirLinea(QString::fromUtf8(secLineas[secIndice]));
}

// Clic en el recuadro de Pops: termina de escribir la linea o pasa a la siguiente
void BolasScreen::saltarDialogo()
{
    if (timerTexto->isActive()) {
        letrasMostradas = textoCompleto.size() - 1;       // completa el texto de un golpe
        avanzarTexto();
    } else if (secLineas) {
        timerSecuencia->stop();
        siguienteLinea();
    }
}

// Pops se pone a hablar solo de vez en cuando
void BolasScreen::programarCharla()
{
    timerCharla->start(QRandomGenerator::global()->bounded(11000, 19000));
}

void BolasScreen::soltarCharla()
{
    if (secLineas || timerTexto->isActive()) {            // esta ocupado hablando: intenta mas tarde
        programarCharla();
        return;
    }
    int i;
    do {
        i = QRandomGenerator::global()->bounded(cantidad(CHARLA));
    } while (i == ultimaCharla && cantidad(CHARLA) > 1);
    ultimaCharla = i;
    decirLinea(QString::fromUtf8(CHARLA[i]));
}

// ============================================================
void BolasScreen::actualizar(const QString &usuario)
{
    usuarioActual = usuario;
    refrescarSaldo();
    refrescarCasillas();
    mostrarStock();
    scroll->verticalScrollBar()->setValue(0);

    // Primera vez de este usuario: Pops se presenta. Despues, solo un saludo corto.
    QSettings ajustes("BrickBreaker", "WorkshopPops");
    QString nombreClave = usuario;
    if (usuario.isEmpty()) { nombreClave = "anonimo"; }
    const QString clave = "tienda/presentado/" + nombreClave;
    const bool primeraVez = SIEMPRE_PRESENTARSE || !ajustes.value(clave, false).toBool();

    if (primeraVez) {
        ajustes.setValue(clave, true);
        iniciarSecuencia(INTRODUCCION, cantidad(INTRODUCCION));
    } else {
        decir(QString::fromUtf8(SALUDOS[QRandomGenerator::global()->bounded(cantidad(SALUDOS))]));
    }
    setFocus();
}

void BolasScreen::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    programarCharla();
}

void BolasScreen::hideEvent(QHideEvent *event)
{
    QWidget::hideEvent(event);
    timerTexto->stop();
    timerSecuencia->stop();
    timerCharla->stop();
    secLineas = nullptr;
}

void BolasScreen::mousePressEvent(QMouseEvent *event)
{
    if (globo->geometry().contains(event->pos())) {
        saltarDialogo();
        return;
    }
    QWidget::mousePressEvent(event);
}

void BolasScreen::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        if (bolaActual >= 0) {
            mostrarStock();                 // Esc en la ficha: vuelve al stock
        } else {
            emit volverClicked();           // Esc en el stock: vuelve al perfil
        }
        return;
    }
    QWidget::keyPressEvent(event);
}

void BolasScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }

    // Colita del recuadro, apuntando a la cabeza de Pops (queda debajo del recuadro, que se pinta despues)
    const int xg = globo->x() + 128;
    const int yg = globo->y() + globo->height();
    QPolygon cola;
    cola << QPoint(xg, yg - 2) << QPoint(xg + 22, yg - 2) << QPoint(xg + 30, yg + 20);
    painter.setPen(QPen(QColor("#00e5ff"), 2));
    painter.setBrush(QColor(8, 6, 16, 238));
    painter.drawPolygon(cola);
}
