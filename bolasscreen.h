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
























class BolasScreen : public QWidget
{
    Q_OBJECT

public:
    static constexpr int TOTAL_BOLAS = SkinBola::TOTAL;

    explicit BolasScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    
    
    void actualizar(const QString &usuario);

    
    void setModoDev(bool activo);
    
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

    
    bool devActivo() const;                  
    bool esMia(int indice) const;
    int equipadaActual() const;
    void refrescarSaldo();
    void refrescarCasillas();                
    void refrescarFicha();                   
    void alPulsarAccion();                   
    void comprar(int indice);
    void equipar(int indice);

    
    void decir(const QString &texto);                       
    void decirLinea(const QString &texto);                  
    void iniciarSecuencia(const char *const *lineas, int cantidad);
    void siguienteLinea();
    void avanzarTexto();
    void saltarDialogo();                                   
    void programarCharla();
    void soltarCharla();

    QPixmap fondo;
    QPixmap bolasGrandes[TOTAL_BOLAS];       
    GestorUsuarios *gestor;                  
    bool modoDev;
    int bolaDevEquipada;                     

    QLabel *lblSaldo;
    QPushButton *btnVolver;
    QString usuarioActual;

    
    QFrame *panel;
    QLabel *lblTituloPanel;
    QLabel *lblContador;
    QPushButton *btnAtras;                   
    QScrollArea *scroll;                     
    QPushButton *botones[TOTAL_BOLAS];
    QWidget *fichaPagina;                    
    QLabel *lblImagen;
    QLabel *lblNombre;
    QLabel *lblPieza;
    QLabel *lblPrecio;
    QLabel *lblDescripcion;
    QPushButton *btnComprar;                 
    int bolaActual;                          

    
    QFrame *globo;
    QLabel *lblVendedor;
    QLabel *lblDialogo;
    QTimer *timerTexto;                      
    QTimer *timerSecuencia;                  
    QTimer *timerCharla;                     
    QString textoCompleto;
    int letrasMostradas;
    const char *const *secLineas;            
    int secTotal;
    int secIndice;
    int ultimaCharla;
};

#endif 
