#ifndef LIBRETUTSCREEN_H
#define LIBRETUTSCREEN_H
#include <QWidget>
#include <QPixmap>
class QLabel;
class QPushButton;
class LibreTutScreen : public QWidget {
    Q_OBJECT
public:
    explicit LibreTutScreen(QWidget *parent = nullptr);
    void iniciar();
signals:
    void terminada();
protected:
    void paintEvent(QPaintEvent *) override;
private:
    void mostrar();
    int paso = 0;
    QPixmap fondo;
    QLabel *personaje, *dialogo, *contador;
    QPushButton *siguiente;
};
#endif
