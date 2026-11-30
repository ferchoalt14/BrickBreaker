#ifndef BOLASSCREEN_H
#define BOLASSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>

// Pantalla de personalizacion de bolas (fondo ballsScreen): aqui ira la tienda.
// Por ahora muestra el saldo de EuroDolares y un letrero de "proximamente".
// >>> REPISA: cuando se haga la tienda, los productos se agregan en construirInterfaz().
class BolasScreen : public QWidget
{
    Q_OBJECT

public:
    explicit BolasScreen(QWidget *parent = nullptr);
    void actualizar(int euroDolares);        // se llama al abrir la pantalla

signals:
    void volverClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QLabel *lblSaldo;
    QPushButton *btnVolver;
};

#endif // BOLASSCREEN_H
