#ifndef ESTRELLASWIDGET_H
#define ESTRELLASWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QTimer>





class EstrellasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit EstrellasWidget(QWidget *parent = nullptr);

    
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
    int ganadas;        
    int encendidas;     
};

#endif 
