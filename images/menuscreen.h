#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>


class MenuScreen : public QWidget
{
    Q_OBJECT

public:
    explicit MenuScreen(QWidget *parent = nullptr);
    void setUsuario(const QString &usuario);

signals:
    void mapaClicked();
    void rankingClicked();
    void configuracionClicked();
    void perfilClicked();
    void galeriaClicked();
    void cerrarSesionClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QLabel *lblTitulo;
    QLabel *lblMensaje;

    QPushButton *btnMapa;
    QPushButton *btnRanking;
    QPushButton *btnConfiguracion;
    QPushButton *btnPerfil;
    QPushButton *btnGaleria;
    QPushButton *btnCerrarSesion;
};

#endif
