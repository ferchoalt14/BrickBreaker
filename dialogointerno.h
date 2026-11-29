#ifndef DIALOGOINTERNO_H
#define DIALOGOINTERNO_H

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPaintEvent>

// Ventana emergente DENTRO del juego: reemplaza a QMessageBox (que se ve como una ventana
// de Windows). Se dibuja encima de la pantalla que la contiene, oscureciendola, y bloquea
// los clics hasta que el jugador responde.
//
// Como se usa (dos "plantillas"):
//   1) Pregunta si / no:   dialogo->mostrarPregunta(titulo, texto, textoSi, textoNo, peligro);
//   2) Formulario de clave: dialogo->mostrarFormularioClave(titulo, textoAceptar);
// En ambas se escucha aceptado() y cancelado(). La pantalla duena decide que hacer.
// >>> REPISA: para otro tipo de ventana (por ejemplo cambiar de nombre), agregar un
// metodo mostrarXxx() parecido a mostrarFormularioClave().
class DialogoInterno : public QWidget
{
    Q_OBJECT

public:
    explicit DialogoInterno(QWidget *pantalla);   // "pantalla" es la pantalla que tapa

    void mostrarPregunta(const QString &titulo, const QString &texto,
                         const QString &textoSi, const QString &textoNo, bool peligro = false);
    void mostrarFormularioClave(const QString &titulo, const QString &textoAceptar);

    QString textoCampo(int indice) const;         // lo que escribio el jugador (0, 1 o 2)
    void mostrarError(const QString &texto);      // mensaje rojo dentro de la ventana
    void cerrar();                                // oculta la ventana y limpia los campos

    static constexpr int CAMPOS = 3;              // actual, nueva, confirmar

signals:
    void aceptado();                              // boton principal (o Enter en el formulario)
    void cancelado();                             // boton secundario o tecla Esc

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;   // se come los clics: nada pasa por debajo
    void keyPressEvent(QKeyEvent *event) override;

private:
    void construirInterfaz();
    void prepararVentana(const QString &titulo, bool peligro);   // parte comun de las plantillas
    void mostrarCampos(bool visibles);

    QFrame *tarjeta;
    QLabel *lblTitulo;
    QLabel *lblTexto;
    QLabel *lblError;
    QLineEdit *campos[CAMPOS];
    QCheckBox *chkMostrar;
    QPushButton *btnAceptar;
    QPushButton *btnCancelar;
};

#endif // DIALOGOINTERNO_H
