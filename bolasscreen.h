#ifndef BOLASSCREEN_H
#define BOLASSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>
#include <QScrollBar>
#include <QTimer>

// Tienda clandestina "Workshop Pops" (fondo ballsScreen), Synth Pedro Sula, 2098.
//
//   - Panel de chapa en el centro/derecha con el STOCK: 15 reliquias en una repisa con scroll.
//   - Al tocar una, el panel muestra su FICHA: imagen, nombre, precio (aun sin precio), descripcion
//     y el boton COMPRAR. "< VOLVER AL STOCK" (o Esc) regresa a la repisa.
//   - POPS (el de la izquierda, el que atiende) habla desde un recuadro sobre su cabeza:
//       * la primera vez que entras el usuario se presenta (secuencia de varias lineas);
//       * despues suelta comentarios al azar cada cierto tiempo;
//       * comenta cada reliquia que tocas y responde cuando intentas comprar.
//     Hacer clic en su recuadro salta al siguiente texto.
//
// POR AHORA TODO ES VISUAL: comprar solo hace hablar a Pops y la bola del juego no cambia.
// >>> REPISA: las 15 reliquias (nombre, descripcion, frase de Pops, imagen) estan en PRODUCTOS[]
// al inicio de bolasscreen.cpp, junto con INTRODUCCION[], CHARLA[] y los demas dialogos.
// Cuando haya precios y compra real: conectar la senal comprarClicked(indice) en main.cpp.
class BolasScreen : public QWidget
{
    Q_OBJECT

public:
    static constexpr int TOTAL_BOLAS = 15;

    explicit BolasScreen(QWidget *parent = nullptr);

    // Se llama al abrir la pantalla. "usuario" sirve para recordar si ya conocio a Pops.
    void actualizar(int euroDolares, const QString &usuario = QString());

signals:
    void volverClicked();
    void comprarClicked(int indiceBola);     // aun sin conectar: la compra real llega despues

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void construirInterfaz();
    void construirStock(QFrame *panel);
    void construirFicha(QFrame *panel);
    void mostrarStock();
    void mostrarFicha(int indice);

    // Dialogos de Pops
    void decir(const QString &texto);                       // una frase suelta (cancela la secuencia)
    void decirLinea(const QString &texto);                  // escribe la frase con maquina de escribir
    void iniciarSecuencia(const char *const *lineas, int cantidad);
    void siguienteLinea();
    void avanzarTexto();
    void saltarDialogo();                                   // clic en el recuadro de Pops
    void programarCharla();
    void soltarCharla();

    QPixmap fondo;
    QPixmap bolasGrandes[TOTAL_BOLAS];       // una imagen por bola (128 px), lista para usar

    QLabel *lblSaldo;
    QPushButton *btnVolver;
    QString usuarioActual;

    // Panel de la tienda
    QFrame *panel;
    QLabel *lblTituloPanel;
    QLabel *lblContador;
    QPushButton *btnAtras;                   // "< VOLVER AL STOCK" (solo en la ficha)
    QScrollArea *scroll;                     // pagina 1: repisa
    QPushButton *botones[TOTAL_BOLAS];
    QWidget *fichaPagina;                    // pagina 2: ficha de la reliquia
    QLabel *lblImagen;
    QLabel *lblNombre;
    QLabel *lblPieza;
    QLabel *lblPrecio;
    QLabel *lblDescripcion;
    QPushButton *btnComprar;
    int bolaActual;                          // -1 = viendo la repisa

    // Recuadro de dialogo de Pops
    QFrame *globo;
    QLabel *lblVendedor;
    QLabel *lblDialogo;
    QTimer *timerTexto;                      // maquina de escribir
    QTimer *timerSecuencia;                  // pausa entre linea y linea
    QTimer *timerCharla;                     // comentarios al azar
    QString textoCompleto;
    int letrasMostradas;
    const char *const *secLineas;            // secuencia en curso (nullptr = ninguna)
    int secTotal;
    int secIndice;
    int ultimaCharla;
};

#endif // BOLASSCREEN_H
