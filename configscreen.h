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

// Pantalla de configuracion (fondo configScreen).
// Arriba: titulo y el boton para silenciar TODO el juego.
// En medio: UN solo cuadro con scroll donde van todas las opciones (filas iguales):
//   musica (volumen + silencio), efectos (volumen + silencio), controles de la paleta,
//   idioma, cambiar contrasena, tutorial, restablecer datos y eliminar cuenta.
// Las confirmaciones y formularios usan DialogoInterno (ventana dentro del juego).
//
// >>> REPISA: para agregar una opcion nueva:
//   1) en construirInterfaz(): una linea  crearFila("Titulo", "Descripcion", false)
//      (y  agregarFila(...)  para ponerla dentro del cuadro con scroll)
//   2) conectar su clicked() a un metodo nuevo (alXxx)
class ConfigScreen : public QWidget
{
    Q_OBJECT

public:
    ConfigScreen(GestorUsuarios *gestor, AjustesSonido *ajustes, QWidget *parent = nullptr);

    // Se llaman al abrir la pantalla: quien tiene la sesion y que controles usa
    void setUsuario(const QString &nombre);
    void setEsquema(int esquema);

signals:
    void volverClicked();
    void tutorialClicked();
    void esquemaElegido(int esquema);       // Config::ESQUEMA_FLECHAS o ESQUEMA_WASD
    void idiomaElegido(int idioma);         // Config::IDIOMA_ESPANOL o IDIOMA_INGLES (aun sin efecto)
    void restablecerConfirmado();           // el usuario acepto las dos confirmaciones
    void eliminarCuentaConfirmado();        // idem, para eliminar la cuenta
    void devModoCambiado(bool activo);      // maniobra secreta

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    // Que esta preguntando la ventana interna en este momento
    enum class Paso { Ninguno, FormularioClave, RestablecerPrimera, RestablecerFinal,
                      EliminarPrimera, EliminarFinal };

    void construirInterfaz();
    QPushButton* crearFila(const QString &titulo, const QString &descripcion,
                           bool peligro, QLabel **lblValor = nullptr);
    QWidget* crearFilaVolumen(const QString &titulo, QSlider **slider, QPushButton **btnSilencio,
                              QLabel **lblPorcentaje);
    void agregarFila(QWidget *fila, bool conSeparador = true);
    void ponerSombra(QLabel *etiqueta);

    // Acciones de cada fila (una funcion por boton)
    void alCambiarControles();
    void alCambiarIdioma();
    void alCambiarClave();
    void alRestablecer();
    void alEliminarCuenta();

    // Sonido: los controles se copian de AjustesSonido (y al reves)
    void sincronizarSonido();

    // Respuestas de la ventana interna
    void alAceptarDialogo();
    void alCancelarDialogo();
    void procesarCambioClave();
    void cerrarDialogo();

    void mostrarAviso(const QString &texto, const QString &color);

    GestorUsuarios *gestor;
    AjustesSonido *ajustes;
    QString usuario;
    int esquemaActual;
    int idiomaActual;
    Paso paso;

    QPixmap fondo;
    QWidget *columna;               // todo menos la ventana interna (se desactiva mientras hay una)
    QWidget *contenido;             // lo que se desplaza dentro del cuadro con scroll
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

    QLabel *lblValorControles;      // "Flechas ← →" o "Teclas A / D"
    QLabel *lblValorIdioma;         // "Español" o "English"
    QPushButton *btnControles;
    QPushButton *btnIdioma;
    QPushButton *btnClave;
    QPushButton *btnTutorial;
    QPushButton *btnRestablecer;
    QPushButton *btnEliminar;
    QPushButton *btnVolver;
    DialogoInterno *dialogo;

    // Maniobra secreta del modo desarrollador
    int clicsTitulo;
    QElapsedTimer relojClics;
    bool devModo;
};

#endif // CONFIGSCREEN_H
