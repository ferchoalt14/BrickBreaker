#include "skinboton.h"
#include "rankscreen.h"
#include "resultado.h"
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QPainter>
#include <QStringList>
#include <QTableWidgetItem>

RankScreen::RankScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/rankScreen.jpg");
    setFixedSize(820, 620);
    construirInterfaz();
}

void RankScreen::construirInterfaz()
{
    setStyleSheet(
        "QTableWidget { background: transparent; color: #e8f6ff; font-size: 15px; border: none; }"
        "QHeaderView::section { background-color: rgba(0, 229, 255, 45); color: #00e5ff;"
        "  font-weight: bold; font-size: 14px; border: none; padding: 4px; }"
        "QScrollBar:vertical { background: rgba(0, 0, 0, 90); width: 10px; }"
        "QScrollBar::handle:vertical { background: #00e5ff; border-radius: 4px; min-height: 24px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
    );

    // La tabla ocupa la pantalla oscura del marco que trae la imagen
    tabla = new QTableWidget(0, 5, this);
    tabla->setGeometry(172, 184, 476, 304);
    tabla->setHorizontalHeaderLabels(QStringList() << "#" << "Jugador" << "Niveles" << "Puntos" << "Tiempo");
    tabla->verticalHeader()->setVisible(false);
    tabla->verticalHeader()->setDefaultSectionSize(30);
    tabla->horizontalHeader()->setFixedHeight(30);
    tabla->horizontalHeader()->setSectionsClickable(false);
    tabla->horizontalHeader()->setStretchLastSection(true);
    tabla->setColumnWidth(0, 44);
    tabla->setColumnWidth(1, 172);
    tabla->setColumnWidth(2, 80);
    tabla->setColumnWidth(3, 100);
    tabla->setShowGrid(false);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionMode(QAbstractItemView::NoSelection);
    tabla->setFocusPolicy(Qt::NoFocus);
    tabla->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    tabla->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    btnVolver = new QPushButton("Volver al menú", this);
    SkinBoton::aplicarRegreso(btnVolver);
    btnVolver->setFixedSize(200, 42);
    btnVolver->move((820 - 200) / 2, 538);
    btnVolver->setCursor(Qt::PointingHandCursor);
    connect(btnVolver, &QPushButton::clicked, this, &RankScreen::volverClicked);
}

// Se llama cada vez que se abre la pantalla: vuelve a llenar la tabla con los datos al dia
// (asi, si alguien restablece sus datos, el ranking lo refleja).
void RankScreen::actualizar(const EntradaRanking *lista, int cantidad, const QString &usuarioActual)
{
    tabla->setRowCount(cantidad);

    for (int i = 0; i < cantidad; ++i) {
        const bool esActual = (QString::compare(lista[i].nombre, usuarioActual, Qt::CaseInsensitive) == 0);

        QColor color("#e8f6ff");
        if (esActual)      color = QColor("#00e5ff");
        else if (i == 0)   color = QColor("#ffd24a");     // oro
        else if (i == 1)   color = QColor("#cfd8e3");     // plata
        else if (i == 2)   color = QColor("#e0925a");     // bronce

        QString nombre = lista[i].nombre;
        if (esActual) {
            nombre = lista[i].nombre + QString::fromUtf8("  (tú)");
        }
        QString tiempo = QString("--:--");
        if ((lista[i].tiempoS > 0)) {
            tiempo = formatearTiempo(lista[i].tiempoS);
        }

        QString textos[5] = {
            QString::number(i + 1), nombre, QString::number(lista[i].niveles),
            QString::number(lista[i].puntos), tiempo
        };
        for (int c = 0; c < 5; ++c) {
            QTableWidgetItem *item = new QTableWidgetItem(textos[c]);
            if (c == 1) {
                item->setTextAlignment((Qt::AlignLeft | Qt::AlignVCenter));
            } else {
                item->setTextAlignment(Qt::AlignCenter);
            }
            item->setForeground(QBrush(color));
            if (esActual || i < 3) {
                QFont f = item->font();
                f.setBold(true);
                item->setFont(f);
            }
            tabla->setItem(i, c, item);
        }
    }
    tabla->scrollToTop();
}

void RankScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
