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












class DialogoInterno : public QWidget
{
    Q_OBJECT

public:
    explicit DialogoInterno(QWidget *pantalla);   

    void mostrarPregunta(const QString &titulo, const QString &texto,
                         const QString &textoSi, const QString &textoNo, bool peligro = false);
    void mostrarFormulario(const QString &titulo, const QString &textoAceptar,
                           const QString &campo1, const QString &campo2 = QString(),
                           const QString &campo3 = QString(), bool primeroEsTexto = false);
    void mostrarFormularioClave(const QString &titulo, const QString &textoAceptar);   

    QString textoCampo(int indice) const;         
    void mostrarError(const QString &texto);      
    void cerrar();                                

    static constexpr int CAMPOS = 3;              

signals:
    void aceptado();                              
    void cancelado();                             

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;   
    void keyPressEvent(QKeyEvent *event) override;

private:
    void construirInterfaz();
    void prepararVentana(const QString &titulo, bool peligro);   
    void ocultarCampos();

    QFrame *tarjeta;
    QLabel *lblTitulo;
    QLabel *lblTexto;
    QLabel *lblError;
    QLineEdit *campos[CAMPOS];
    QCheckBox *chkMostrar;
    bool esClave[CAMPOS];          
    QPushButton *btnAceptar;
    QPushButton *btnCancelar;
};

#endif 
