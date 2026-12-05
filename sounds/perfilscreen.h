#ifndef PERFILSCREEN_H
#define PERFILSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include "gestorusuarios.h"
#include "dialogointerno.h"

class QVBoxLayout;

// Pantalla de perfil (fondo userScreen). Muestra los datos del jugador:
// nombre, EuroDolares y puntuacion total, y tiene dos botones:
//   - Cambiar usuario  (ventana interna con el nombre nuevo + la contrasena)
//   - Apariencia de las bolas  (abre BolasScreen, la tienda)
// >>> REPISA: para mostrar un dato nuevo (por ejemplo niveles completados):
//   1) un QLabel nuevo con crearDato("Titulo", &lblNuevo) en construirInterfaz()
//   2) llenarlo con una linea en actualizar()
class PerfilScreen : public QWidget
{
    Q_OBJECT

public:
    explicit PerfilScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    // Se llama cada vez que se abre la pantalla: vuelve a leer los datos del usuario
    void actualizar(const QString &nombre);

signals:
    void volverClicked();
    void bolasClicked();
    void usuarioCambiado(const QString &nombreNuevo);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();
    QLabel* crearDato(const QString &titulo, QWidget *padre, QVBoxLayout *layout, bool conIcono = false);

    void alCambiarUsuario();          // abre la ventana interna
    void alAceptarDialogo();          // valida y cambia el nombre
    void mostrarAviso(const QString &texto, const QString &color);

    GestorUsuarios *gestor;
    QString usuario;

    QPixmap fondo;
    QLabel *lblNombre;
    QLabel *lblEuroDolares;
    QLabel *lblPuntos;
    QLabel *lblEstrellas;
    QLabel *lblAviso;
    QPushButton *btnUsuario;
    QPushButton *btnBolas;
    QPushButton *btnVolver;
    DialogoInterno *dialogo;
};

#endif // PERFILSCREEN_H
