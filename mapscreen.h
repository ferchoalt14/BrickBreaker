#ifndef MAPSCREEN_H
#define MAPSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QPushButton>
#include <QLabel>
#include "gestorusuarios.h"



class MapScreen : public QWidget
{
    Q_OBJECT

public:
    explicit MapScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    
    
    
    void actualizar(QString usuario, bool devModo = false);

signals:
    void jugarNivelClicked(int nivel);
    void volverClicked();
    void modoLibreClicked();               


protected:
    void paintEvent(QPaintEvent *event) override;

private:
    static constexpr int TOTAL_CIRCULOS = 6;
    enum class Estado { Bloqueado, Disponible, Completado };

    void aplicarEstado(int indice, Estado estado, const QString &textoEstado);

    GestorUsuarios *gestor = nullptr;
    QString usuario;

    QPixmap fondo;
    QPushButton *botones[TOTAL_CIRCULOS];
    QLabel *etiquetas[TOTAL_CIRCULOS];     
    QLabel *estados[TOTAL_CIRCULOS];       
    QLabel *estrellasReq[TOTAL_CIRCULOS];
    QLabel *estrellasNivel[TOTAL_CIRCULOS];
    QPushButton *btnVolver;
    QPushButton *btnLibre;
};

#endif 
