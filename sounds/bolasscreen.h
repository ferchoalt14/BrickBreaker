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
#include "skinbola.h"

class GestorUsuarios;

// Tienda clandestina "Workshop Pops" (fondo ballsScreen), Synth Pedro Sula, 2098.
//
//   - Panel de chapa en el centro/derecha con el STOCK: 15 reliquias en una repisa con scroll.
//     Cada casilla muestra su estado: precio (sin comprar), TUYA (comprada) o EN USO (equipada).
//   - Al tocar una, el panel muestra su FICHA: imagen, nombre, precio, descripcion y UN boton que cambia:
//         sin comprar -> COMPRAR   |   comprada -> EQUIPAR   |   equipada -> DESEQUIPAR
//     "< VOLVER AL STOCK" (o Esc) regresa a la repisa.
//   - POPS (el de la izquierda, el que atiende) habla desde un recuadro sobre su cabeza:
//       * la primera vez que entras el usuario se presenta (secuencia de varias lineas);
//       * despues suelta comentarios al azar cada cierto tiempo;
//       * comenta cada reliquia que tocas y responde cuando compras, equipas o no te alcanza.
//     Hacer clic en su recuadro salta al siguiente texto.
//
// REGLAS DE LAS BOLAS (se guardan en la cuenta, ver GestorUsuarios::comprarBola / equiparBola):
//   - La Bola Basica es gratis, siempre es del jugador y es la que sale en TODOS los niveles
//     mientras no se equipe otra. Desequipar una bola = volver a la Basica.
//   - Comprar descuenta los EuroDolares pero NO equipa: despues aparece el boton EQUIPAR.
//   - Los precios y las imagenes viven en skinbola.cpp (SkinBola); aqui solo estan los textos de Pops.
//
// MODO DESARROLLADOR (setModoDev): todas las bolas quedan desbloqueadas para probarlas. Lo que se equipa
// en ese modo NO se guarda en la cuenta: vale solo mientras el modo dev siga activo (ver bolaDev()).
// >>> REPISA: las 15 reliquias (descripcion y frase de Pops) estan en PRODUCTOS[] al inicio de
// bolasscreen.cpp, junto con INTRODUCCION[], CHARLA[] y los demas dialogos.
class BolasScreen : public QWidget
{
    Q_OBJECT

public:
    static constexpr int TOTAL_BOLAS = SkinBola::TOTAL;

    explicit BolasScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    // Se llama al abrir la pantalla. "usuario" es la cuenta cuyas bolas y saldo se muestran,
    // y sirve para recordar si ya conocio a Pops.
    void actualizar(const QString &usuario);

    // Modo desarrollador: todas las bolas desbloqueadas para probarlas (lo equipado no se guarda).
    void setModoDev(bool activo);
    // Bola equipada solo para las pruebas del modo dev (-1 = ninguna: se usa la de la cuenta).
    int bolaDev() const { return bolaDevEquipada; }
    void setBolaDev(int indice);

signals:
    void volverClicked();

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

    // Estado de las bolas (cuenta del usuario, o todo desbloqueado en modo dev)
    bool devActivo() const;                  // true solo si el modo desarrollador existe Y esta activado
    bool esMia(int indice) const;
    int equipadaActual() const;
    void refrescarSaldo();
    void refrescarCasillas();                // precio / TUYA / EN USO en cada casilla de la repisa
    void refrescarFicha();                   // texto, color y estado del boton de la ficha
    void alPulsarAccion();                   // el boton de la ficha: comprar, equipar o desequipar
    void comprar(int indice);
    void equipar(int indice);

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
    GestorUsuarios *gestor;                  // cuenta: saldo, bolas compradas y equipada
    bool modoDev;
    int bolaDevEquipada;                     // -1 = ninguna (solo para pruebas del modo dev)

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
    QPushButton *btnComprar;                 // comprar / equipar / desequipar, segun el estado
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
