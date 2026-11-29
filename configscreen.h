#ifndef CONFIGSCREEN_H
#define CONFIGSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QElapsedTimer>
#include <QMouseEvent>
#include "gestorusuarios.h"
#include "dialogointerno.h"

// Pantalla de configuracion (fondo configScreen). Una sola columna de "tarjetas":
//  - controles de la paleta (flechas o A / D), se guardan por usuario
//  - cambiar la contrasena de la cuenta
//  - ver el tutorial otra vez
//  - restablecer datos (con doble confirmacion)
//  - modo desarrollador secreto (solo si Config::DEV_MODO_DISPONIBLE es true)
// Las confirmaciones y el cambio de clave usan DialogoInterno (ventana dentro del juego,
// no la ventana de Windows).
//
// >>> REPISA: para agregar una opcion nueva (sonido, etc.):
//   1) en construirInterfaz(): una linea  crearTarjeta("Titulo", "Descripcion", false)
//   2) conectar su clicked() a un metodo nuevo (alXxx)
class ConfigScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ConfigScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    // Se llaman al abrir la pantalla: quien tiene la sesion y que controles usa
    void setUsuario(const QString &nombre);
    void setEsquema(int esquema);

signals:
    void volverClicked();
    void tutorialClicked();
    void esquemaElegido(int esquema);       // Config::ESQUEMA_FLECHAS o ESQUEMA_WASD
    void restablecerConfirmado();           // el usuario acepto las dos confirmaciones
    void devModoCambiado(bool activo);      // maniobra secreta

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    // Que esta preguntando la ventana interna en este momento
    enum class Paso { Ninguno, FormularioClave, RestablecerPrimera, RestablecerFinal };

    void construirInterfaz();
    QPushButton* crearTarjeta(const QString &titulo, const QString &descripcion,
                              bool peligro, QLabel **lblValor = nullptr);
    void ponerSombra(QLabel *etiqueta);

    // Acciones de cada tarjeta (una funcion por boton)
    void alCambiarControles();
    void alCambiarClave();
    void alRestablecer();

    // Respuestas de la ventana interna
    void alAceptarDialogo();
    void alCancelarDialogo();
    void procesarCambioClave();
    void cerrarDialogo();

    void mostrarAviso(const QString &texto, const QString &color);

    GestorUsuarios *gestor;
    QString usuario;
    int esquemaActual;
    Paso paso;

    QPixmap fondo;
    QWidget *columna;               // todas las tarjetas (se desactiva mientras hay ventana interna)
    QLabel *lblTitulo;
    QLabel *lblUsuario;
    QLabel *lblAviso;
    QLabel *lblValorControles;      // "Flechas ← →" o "Teclas A / D"
    QPushButton *btnControles;
    QPushButton *btnClave;
    QPushButton *btnTutorial;
    QPushButton *btnRestablecer;
    QPushButton *btnVolver;
    DialogoInterno *dialogo;

    // Maniobra secreta del modo desarrollador
    int clicsTitulo;
    QElapsedTimer relojClics;
    bool devModo;
};

#endif // CONFIGSCREEN_H
