#ifndef GALERIASCREEN_H
#define GALERIASCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>

// Galeria de Arte: muestra la ilustracion de cada uno de los 6 niveles a pantalla completa,
// con un titulo y una breve descripcion. Cada obra se desbloquea al SUPERAR su nivel;
// mientras tanto se ve una silueta pixelada con un candado.
//
// >>> REPISA: los textos de cada obra estan en OBRAS[] (galeriascreen.cpp) y la regla de
// desbloqueo en desbloqueada(). Para cambiar una descripcion basta con editar su texto.
class GaleriaScreen : public QWidget
{
    Q_OBJECT

public:
    explicit GaleriaScreen(QWidget *parent = nullptr);

    // Se llama cada vez que se abre la galeria: recibe el mayor nivel superado por el usuario.
    // En modo desarrollador todas las obras quedan abiertas.
    void actualizar(int nivelesCompletados, bool devModo = false);

signals:
    void volverClicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    static constexpr int TOTAL_OBRAS = 6;

    bool desbloqueada(int indice) const;     // regla de desbloqueo (obra N = nivel N superado)
    int  cuantasDesbloqueadas() const;
    void mostrar(int indice);                // cambia de obra y refresca textos y botones
    void siguiente();
    void anterior();

    QPixmap obras[TOTAL_OBRAS];              // arte completo (ya escalado al ancho de la ventana)
    QPixmap siluetas[TOTAL_OBRAS];           // version pixelada y oscura para las bloqueadas
    int indice = 0;
    int nivelesCompletados = 0;
    bool devModo = false;

    QLabel *lblTitulo;
    QLabel *lblDescripcion;
    QLabel *lblPuntos;                       // "● ○ ○ ○ ○ ○"
    QLabel *lblProgreso;                     // "Obras desbloqueadas: 2 / 6"
    QPushButton *btnAnterior;
    QPushButton *btnSiguiente;
    QPushButton *btnVolver;
};

#endif // GALERIASCREEN_H
