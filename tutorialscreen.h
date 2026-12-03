#ifndef TUTORIALSCREEN_H
#define TUTORIALSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>

// Tutorial con Isa (fondo menuScreen). Se muestra la primera vez que un usuario inicia
// sesion (despues de la historia) y se puede volver a ver desde Configuracion.
// Isa va en la esquina inferior izquierda a tamano completo (la imagen no tiene piernas,
// asi que "sale" por el borde de abajo) y se alterna entre la imagen de frente y la de lado.
class TutorialScreen : public QWidget
{
    Q_OBJECT

public:
    explicit TutorialScreen(QWidget *parent = nullptr);
    void iniciar();                 // vuelve a la primera pagina

signals:
    void tutorialTerminado();       // "Saltar tutorial" o el boton final

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void alPresionarSiguiente();

private:
    static constexpr int TOTAL_PAGINAS = 6;

    void construirInterfaz();
    QWidget *crearPaginaIntro();
    QWidget *crearPaginaBasico();
    QWidget *crearPaginaLadrillos();
    QWidget *crearPaginaPowerUps();
    QWidget *crearPaginaEuroDolares();
    QWidget *crearPaginaTienda();
    QPixmap crearTableroAnotado() const;    // tutorial.jpg con los numeros 1, 2 y 3
    void mostrarPagina(int indice);

    QPixmap fondo;
    QPixmap isaFrente;
    QPixmap isaLado;
    int paginaActual;

    QLabel *lblIsa;
    QLabel *lblTitulo;
    QLabel *lblPagina;
    QStackedWidget *paginas;
    QPushButton *btnSaltar;
    QPushButton *btnSiguiente;
};

#endif // TUTORIALSCREEN_H
