#ifndef PAUSESCREEN_H
#define PAUSESCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include "ajustessonido.h"



class PauseScreen : public QWidget
{
    Q_OBJECT

public:
    explicit PauseScreen(QWidget *parent = nullptr);

    
    void setNivel(int nivel);
    void enlazarAjustes(AjustesSonido *ajustes);
    void mostrarConfiguracion(bool abierta);
    bool configuracionAbierta() const { return sonidoPanel && !sonidoPanel->isHidden(); }

signals:
    void continuarClicked();
    void reiniciarClicked();
    void mapaClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    AjustesSonido *ajustes = nullptr;
    QWidget *sonidoPanel = nullptr;
    QPushButton *btnConfig = nullptr;
    QLabel *titulo = nullptr;
    QLabel *pista = nullptr;
    QSlider *sliderMusica = nullptr;
    QSlider *sliderEfectos = nullptr;
    QLabel *pctMusica = nullptr;
    QLabel *pctEfectos = nullptr;
    void sincronizarSonido();
    QPixmap fondo;
    QLabel *lblNivel;
    QPushButton *btnContinuar;
    QPushButton *btnReiniciar;
    QPushButton *btnMapa;
};

#endif 
