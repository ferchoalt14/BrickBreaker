#include "estrellaswidget.h"
#include "configjuego.h"
#include <QPainter>
#include <QPolygonF>
#include <QtMath>

namespace {
const int PAUSA_ENTRE_ESTRELLAS_MS = 350;   // >>> REPISA: velocidad con la que se encienden
}

EstrellasWidget::EstrellasWidget(QWidget *parent)
    : QWidget(parent), usarImagen(false), timer(nullptr), ganadas(0), encendidas(0)
{
    setAttribute(Qt::WA_TranslucentBackground);

    if (Config::ESTRELLAS_USAR_IMAGEN) {
        imagenLlena = QPixmap(QString::fromUtf8(Config::ESTRELLA_LLENA_RUTA));
        imagenVacia = QPixmap(QString::fromUtf8(Config::ESTRELLA_VACIA_RUTA));
        usarImagen = !imagenLlena.isNull() && !imagenVacia.isNull();   // si falta alguna, se usan las formas
    }

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &EstrellasWidget::encenderSiguiente);
}

void EstrellasWidget::mostrar(int cantidad)
{
    ganadas = qBound(0, cantidad, Config::ESTRELLAS_MAX);
    encendidas = 0;
    update();
    timer->start(PAUSA_ENTRE_ESTRELLAS_MS);
}

void EstrellasWidget::encenderSiguiente()
{
    if (encendidas >= ganadas) {
        timer->stop();
        return;
    }
    ++encendidas;
    update();
    if (encendidas >= ganadas) {
        timer->stop();
    }
}

void EstrellasWidget::dibujarEstrella(QPainter &painter, const QRectF &zona, bool llena) const
{
    if (usarImagen) {
        QPixmap imagen = imagenVacia;
        if (llena) {
            imagen = imagenLlena;
        }
        painter.drawPixmap(zona.toRect(), imagen.scaled(zona.size().toSize(), Qt::KeepAspectRatio,
                                                        Qt::SmoothTransformation));
        return;
    }

    // Estrella de 5 puntas: 10 vertices alternando radio exterior e interior
    const QPointF centro = zona.center() + QPointF(0, zona.height() * 0.04);
    const double radioExt = qMin(zona.width(), zona.height()) / 2.0;
    const double radioInt = radioExt * 0.40;
    QPolygonF estrella;
    for (int i = 0; i < 10; ++i) {
        double radio = radioInt;
        if ((i % 2 == 0)) {
            radio = radioExt;
        }
        const double angulo = qDegreesToRadians(-90.0 + i * 36.0);
        estrella << QPointF(centro.x() + radio * qCos(angulo), centro.y() + radio * qSin(angulo));
    }

    if (llena) {
        painter.setPen(QPen(QColor("#fff3b0"), 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(QColor("#ffd24a"));
    } else {
        painter.setPen(QPen(QColor(110, 120, 150, 200), 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(QColor(20, 24, 50, 170));
    }
    painter.drawPolygon(estrella);
}

void EstrellasWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    const int total = Config::ESTRELLAS_MAX;
    const double separacion = 16.0;
    const double lado = qMin((width() - separacion * (total - 1)) / total, static_cast<double>(height()));
    const double inicioX = (width() - (lado * total + separacion * (total - 1))) / 2.0;
    const double y = (height() - lado) / 2.0;

    for (int i = 0; i < total; ++i) {
        dibujarEstrella(painter, QRectF(inicioX + i * (lado + separacion), y, lado, lado), i < encendidas);
    }
}
