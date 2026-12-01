#ifndef ESTRELLASWIDGET_H
#define ESTRELLASWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QTimer>

// Fila de 3 estrellas para la pantalla de victoria. Las ganadas se encienden una por una.
// >>> REPISA: por ahora las estrellas son formas basicas (poligono dorado / gris).
// Para usar imagenes: poner Config::ESTRELLAS_USAR_IMAGEN en true, agregar las dos
// imagenes a resources.qrc y ajustar Config::ESTRELLA_LLENA_RUTA / ESTRELLA_VACIA_RUTA.
class EstrellasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EstrellasWidget(QWidget *parent = nullptr);

    // Muestra "ganadas" estrellas (0 a 3); se encienden con una pausa entre cada una.
    void mostrar(int ganadas);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void encenderSiguiente();
    void dibujarEstrella(QPainter &painter, const QRectF &zona, bool llena) const;

    QPixmap imagenLlena;
    QPixmap imagenVacia;
    bool usarImagen;
    QTimer *timer;
    int ganadas;        // estrellas que ganó el jugador
    int encendidas;     // estrellas ya encendidas por la animacion
};

#endif // ESTRELLASWIDGET_H
