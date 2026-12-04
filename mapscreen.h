#ifndef MAPSCREEN_H
#define MAPSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QPushButton>
#include <QLabel>
#include "gestorusuarios.h"

// Mapa de misiones (fondo levelsScreen): un circulo por nivel.
// Cada circulo puede estar Bloqueado, Disponible o Completado.
class MapScreen : public QWidget
{
    Q_OBJECT

public:
    explicit MapScreen(GestorUsuarios *gestor, QWidget *parent = nullptr);

    // Se llama cada vez que se muestra el mapa: recibe el mayor nivel superado
    // por el usuario y actualiza los circulos.
    // En modo desarrollador (devModo) todos los niveles hechos quedan abiertos.
    void actualizar(QString usuario, bool devModo = false);

signals:
    void jugarNivelClicked(int nivel);
    void volverClicked();
    void modoLibreClicked();               // partida sin fin para farmear EuroDolares


protected:
    void paintEvent(QPaintEvent *event) override;

private:
    static constexpr int TOTAL_CIRCULOS = 6;
    enum class Estado { Bloqueado, Disponible, Completado };

    void aplicarEstado(int indice, Estado estado, const QString &textoEstado);

    GestorUsuarios *gestor = nullptr;
    QString usuario;

    QPixmap fondo;
    QPushButton *botones[TOTAL_CIRCULOS];
    QLabel *etiquetas[TOTAL_CIRCULOS];     // nombre del nivel
    QLabel *estados[TOTAL_CIRCULOS];       // Jugar / Repetir / Bloqueado / Proximamente
    QLabel *estrellasReq[TOTAL_CIRCULOS];
    QLabel *estrellasNivel[TOTAL_CIRCULOS];
    QPushButton *btnVolver;
    QPushButton *btnLibre;
};

#endif // MAPSCREEN_H
