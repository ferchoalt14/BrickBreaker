#ifndef PERFILSCREEN_H
#define PERFILSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include "gestorusuarios.h"
#include "dialogointerno.h"

class QVBoxLayout;








class PerfilScreen : public QWidget
{
    Q_OBJECT

public:
    explicit PerfilScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    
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

    void alCambiarUsuario();          
    void alAceptarDialogo();          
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

#endif 
