#ifndef GALERIASCREEN_H
#define GALERIASCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>







class GaleriaScreen : public QWidget
{
    Q_OBJECT

public:
    explicit GaleriaScreen(QWidget *parent = nullptr);

    
    
    void actualizar(int nivelesCompletados, bool devModo = false);

signals:
    void volverClicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    static constexpr int TOTAL_OBRAS = 6;

    bool desbloqueada(int indice) const;     
    int  cuantasDesbloqueadas() const;
    void mostrar(int indice);                
    void siguiente();
    void anterior();

    QPixmap obras[TOTAL_OBRAS];              
    QPixmap siluetas[TOTAL_OBRAS];           
    int indice = 0;
    int nivelesCompletados = 0;
    bool devModo = false;

    QLabel *lblTitulo;
    QLabel *lblDescripcion;
    QLabel *lblPuntos;                       
    QLabel *lblProgreso;                     
    QPushButton *btnAnterior;
    QPushButton *btnSiguiente;
    QPushButton *btnVolver;
};

#endif 
