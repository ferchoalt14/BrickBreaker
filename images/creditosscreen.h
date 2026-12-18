#ifndef CREDITOSSCREEN_H
#define CREDITOSSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QElapsedTimer>
#include <array>

class QTimer;
class QLabel;
class QPushButton;
class QPaintEvent;
class QHideEvent;

class CreditosScreen : public QWidget
{
    Q_OBJECT
public:
    explicit CreditosScreen(QWidget *parent = nullptr);
    void iniciar();

    // REPISA: tiempos modificables (milisegundos).
    static constexpr int ESPERA_VICTORIA_MS = 5500;
    static constexpr int CANTIDAD = 9;
    static constexpr int PAUSA_LECTURA_MS = 15000;
    static constexpr int DESPLAZAMIENTO_MS = 6500;
    static constexpr int PAUSA_LOGO_MS = 1000;

signals:
    void finalizados();

protected:
    void paintEvent(QPaintEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void avanzar();
    std::array<QPixmap, CANTIDAD> escenas;
    QTimer *timer;
    QElapsedTimer reloj;
    QLabel *gracias;
    QPushButton *aceptar;
    int indice = 0;
    qreal progreso = 0;
    bool desplazando = false;
};
#endif
