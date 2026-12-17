#ifndef RANKSCREEN_H
#define RANKSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QPushButton>
#include <QTableWidget>
#include "gestorusuarios.h"



class RankScreen : public QWidget
{
    Q_OBJECT

public:
    explicit RankScreen(QWidget *parent = nullptr);

    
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

#endif 
