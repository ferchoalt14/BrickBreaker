#ifndef PAUSESCREEN_H
#define PAUSESCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>

// Menu de pausa (fondo basicScreen). Se abre SOLO con la tecla Escape (lo maneja pruebaMotor).
// Es un panel hijo de la vista del juego: tapa la partida mientras esta congelada.
class PauseScreen : public QWidget
{
    Q_OBJECT

public:
    explicit PauseScreen(QWidget *parent = nullptr);

    // Muestra el nombre del nivel que esta en pausa
    void setNivel(int nivel);

signals:
    void continuarClicked();
    void reiniciarClicked();
    void mapaClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QLabel *lblNivel;
    QPushButton *btnContinuar;
    QPushButton *btnReiniciar;
    QPushButton *btnMapa;
};

#endif // PAUSESCREEN_H
