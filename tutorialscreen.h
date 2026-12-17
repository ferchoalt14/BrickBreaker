#ifndef TUTORIALSCREEN_H
#define TUTORIALSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>





class TutorialScreen : public QWidget
{
    Q_OBJECT

public:
    explicit TutorialScreen(QWidget *parent = nullptr);
    void iniciar();                 

signals:
    void tutorialTerminado();       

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
    QPixmap crearTableroAnotado() const;    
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

#endif 
