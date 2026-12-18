#ifndef RANKSCREEN_H
#define RANKSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QPushButton>
#include <QTableWidget>
#include "gestorusuarios.h"

// Tabla de posiciones (fondo rankScreen): todos los jugadores registrados en esta
// computadora, ordenados por puntos. El que esta jugando sale resaltado.
class RankScreen : public QWidget
{
    Q_OBJECT

public:
    explicit RankScreen(QWidget *parent = nullptr);

    // Recibe el arreglo que devuelve GestorUsuarios::obtenerRanking() (ya ordenado).
    void actualizar(const EntradaRanking *lista, int cantidad, const QString &usuarioActual);

signals:
    void volverClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QTableWidget *tabla;
    QPushButton *btnVolver;
};

#endif // RANKSCREEN_H
