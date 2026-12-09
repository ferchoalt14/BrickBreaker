#ifndef CONFIGSCREEN_H
#define CONFIGSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QScrollArea>
#include <QElapsedTimer>
#include <QMouseEvent>
#include "gestorusuarios.h"
#include "ajustessonido.h"
#include "dialogointerno.h"

class QVBoxLayout;












class ConfigScreen : public QWidget
{
    Q_OBJECT

public:
    ConfigScreen(GestorUsuarios *gestor, AjustesSonido *ajustes, QWidget *parent = nullptr);

    
    void setUsuario(const QString &nombre);
    void setEsquema(int esquema);

signals:
    void volverClicked();
    void tutorialClicked();
    void esquemaElegido(int esquema);       
    void restablecerConfirmado();           
    void eliminarCuentaConfirmado();        
    void devModoCambiado(bool activo);      

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    
    enum class Paso { Ninguno, FormularioClave, RestablecerPrimera, RestablecerFinal,
                      EliminarPrimera, EliminarFinal };

    void construirInterfaz();
    QPushButton* crearFila(const QString &titulo, const QString &descripcion,
                           bool peligro, QLabel **lblValor = nullptr);
    QWidget* crearFilaVolumen(const QString &titulo, QSlider **slider, QPushButton **btnSilencio,
                              QLabel **lblPorcentaje);
    void agregarFila(QWidget *fila, bool conSeparador = true);
    void ponerSombra(QLabel *etiqueta);

    
    void alCambiarControles();
    void alCambiarClave();
    void alRestablecer();
    void alEliminarCuenta();

    
    void sincronizarSonido();

    
    void alAceptarDialogo();
    void alCancelarDialogo();
    void procesarCambioClave();
    void cerrarDialogo();

    void mostrarAviso(const QString &texto, const QString &color);

    GestorUsuarios *gestor;
    AjustesSonido *ajustes;
    QString usuario;
    int esquemaActual;
    Paso paso;

    QPixmap fondo;
    QWidget *columna;               
    QWidget *contenido;             
    QVBoxLayout *layoutFilas;
    QScrollArea *cuadro;
    QLabel *lblTitulo;
    QLabel *lblUsuario;
    QLabel *lblAviso;
    QPushButton *btnSilenciarTodo;

    QSlider *sliderMusica;
    QSlider *sliderEfectos;
    QPushButton *btnSilencioMusica;
    QPushButton *btnSilencioEfectos;
    QLabel *lblPorcentajeMusica;
    QLabel *lblPorcentajeEfectos;

    QLabel *lblValorControles;      
    QPushButton *btnControles;
    QPushButton *btnClave;
    QPushButton *btnTutorial;
    QPushButton *btnRestablecer;
    QPushButton *btnEliminar;
    QPushButton *btnVolver;
    DialogoInterno *dialogo;

    
    int clicsTitulo;
    QElapsedTimer relojClics;
    bool devModo;
};

#endif 
