#include "creditosscreen.h"
#include <QTimer>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QHideEvent>
#include <QtGlobal>
#include <cmath>

CreditosScreen::CreditosScreen(QWidget *parent) : QWidget(parent)
{
    setFixedSize(820, 620);
    for (int i = 0; i < CANTIDAD; ++i) {
        const QPixmap original(QString(":/images/%1.png").arg(i + 1));
        escenas[i] = original.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    gracias = new QLabel(QString::fromUtf8("¡Gracias por jugar!"), this);
    gracias->setAlignment(Qt::AlignCenter);
    gracias->setGeometry(0, 544, width(), 29);
    gracias->setStyleSheet("background: black; color: #00e5ff; font-size: 23px; font-weight: bold;");
    aceptar = new QPushButton("OK", this);
    aceptar->setGeometry(340, 577, 140, 34);
    aceptar->setStyleSheet("QPushButton {background: #24104a; color: #00e5ff; border: 2px solid #d53cff; border-radius: 6px; font-weight: bold; font-size: 16px;} QPushButton:hover {background: #502080;}");
    gracias->hide();
    aceptar->hide();
    connect(aceptar, &QPushButton::clicked, this, [this]() {
        aceptar->setEnabled(false);
        emit finalizados();
    });
    timer = new QTimer(this);
    timer->setTimerType(Qt::PreciseTimer);
    timer->setInterval(16);
    connect(timer, &QTimer::timeout, this, &CreditosScreen::avanzar);
}

void CreditosScreen::iniciar()
{
    timer->stop();
    indice = 0;
    progreso = 0;
    desplazando = false;
    gracias->hide();
    aceptar->hide();
    aceptar->setEnabled(true);
    reloj.start();
    timer->start();
    update();
}

void CreditosScreen::avanzar()
{
    if (desplazando) {
        const qreal t = qBound(qreal(0), qreal(reloj.elapsed()) / DESPLAZAMIENTO_MS, qreal(1));
        // Aceleracion y frenado suaves: la camara baja a la siguiente imagen.
        progreso = (1.0 - std::cos(t * 3.141592653589793)) / 2.0;
        if (t >= 1.0) {
            ++indice;
            desplazando = false;
            progreso = 0;
            reloj.restart();
        }
        update();
    } else if (indice == CANTIDAD - 1) {
        if (reloj.elapsed() >= PAUSA_LOGO_MS) {
            timer->stop();
            gracias->show();
            aceptar->show();
            aceptar->setFocus();
        }
    } else if (reloj.elapsed() >= PAUSA_LECTURA_MS) {
        desplazando = true;
        progreso = 0;
        reloj.restart();
        update();
    }
}

void CreditosScreen::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), Qt::black);
    const int desplazamiento = qRound(progreso * height());
    auto dibujar = [&](int i, int y) {
        const QPixmap &imagen = escenas[i];
        p.drawPixmap((width() - imagen.width()) / 2,
                     y + (height() - imagen.height()) / 2, imagen);
    };
    dibujar(indice, -desplazamiento);
    if (desplazando && indice + 1 < CANTIDAD)
        dibujar(indice + 1, height() - desplazamiento);
}

void CreditosScreen::hideEvent(QHideEvent *event)
{
    timer->stop();
    QWidget::hideEvent(event);
}
