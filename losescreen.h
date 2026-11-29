#ifndef LOSESCREEN_H
#define LOSESCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include "resultado.h"

// Pantalla de derrota (fondo loseScreen): nivel, razon, bloques que faltaron y puntaje.
class LoseScreen : public QWidget
{
    Q_OBJECT

public:
    explicit LoseScreen(QWidget *parent = nullptr);

    // >>> REPISA: para mostrar un dato nuevo, agregar un parametro aqui y una linea en losescreen.cpp
    void mostrarResultado(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);

signals:
    void reintentarClicked();
    void mapaClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QLabel *lblTitulo;
    QLabel *lblMotivo;
    QLabel *lblDatos;
    QPushButton *btnReintentar;
    QPushButton *btnMapa;
};

#endif // LOSESCREEN_H
