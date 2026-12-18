#ifndef POWERUP_H
#define POWERUP_H

#include <QObject>
#include <QColor>
#include <QString>
#include <QRectF>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include "configjuego.h"
#include "estructuras.h"

#include "catalogopowerups.h"

// Una capsula que cae. Es un nodo de lista enlazada (puntero "siguiente").
class PowerUp
{
private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item;
    TipoPowerUp tipo;

public:
    PowerUp *siguiente;

    PowerUp(QGraphicsScene *escena, TipoPowerUp tipo, double centroX, double centroY);
    ~PowerUp();
    PowerUp(const PowerUp&) = delete;
    PowerUp& operator=(const PowerUp&) = delete;

    void mover();                       // baja un poco cada cuadro
    bool cayoAbajo() const;
    QRectF rect() const;
    TipoPowerUp getTipo() const { return tipo; }

    // Elige segun el "peso" de cada tipo. pesoExtraMultipelota se suma al peso de
    // Multipelota (el nivel 3 lo usa para que caiga mas seguido).
    static TipoPowerUp tipoAleatorio(int nivel, bool libre, int racha, int pesoExtraMultipelota = 0);
};

// Un efecto temporal activo: se guarda en la COLA de efectos.
struct EntradaEfecto {
    TipoPowerUp tipo;
    qint64 finMs;       // cuando vence, en el reloj de la partida
};

// Maneja TODO lo comun de los power-ups: capsulas que caen, atraparlas con la
// paleta, la cola de temporizadores y los iconos de la esquina.
// No sabe QUE hace cada efecto: solo avisa con senales (el motor decide).
class GestorPowerUps : public QObject
{
    Q_OBJECT
private:
    struct Efecto {
        int cantidad;                   // cuantas activaciones siguen en la cola
        qint64 ultimoFinMs;             // vencimiento de la mas reciente (lo que muestra el icono)
        int segundosMostrados;
        bool conImagen;
        QGraphicsRectItem *icono;
        QGraphicsSimpleTextItem *texto; // hijo del icono
    };

    QGraphicsScene *escena;
    PowerUp *caida;                     // cabeza de la lista enlazada de capsulas
    qint64 ultimoSoltarMs;              // para espaciar las caidas
    int nivelActual = 1;
    bool modoLibre = false;
    int rachaLibre = 0;
    int pesoExtraMultipelota;           // lo fija cada nivel (ver Config::DatosNivel)
    QGraphicsRectItem *mensajeItem;     // aviso "power-up obtenido"
    qint64 mensajeFinMs;
    Cola<EntradaEfecto> cola;           // COLA enlazada: permite duraciones distintas
    Efecto efectos[CANTIDAD_POWERUPS];

    void activar(TipoPowerUp tipo, qint64 ahoraMs);
    void liberarCaida();
    void crearIcono(int indice);
    void quitarIcono(int indice);
    void acomodarIconos();
    void finalizarEfecto(int indice);   // apaga icono y avisa al motor
    void mostrarMensaje(TipoPowerUp tipo, qint64 ahoraMs);
    void quitarMensaje();

signals:
    // >>> REPISA DE SENALES: el motor se conecta a estas dos
    void efectoActivado(TipoPowerUp tipo);
    void efectoTerminado(TipoPowerUp tipo);

public:
    explicit GestorPowerUps(QGraphicsScene *escena, QObject *padre = nullptr);
    ~GestorPowerUps() override;

    void intentarSoltar(const QRectF &bloqueRoto, qint64 ahoraMs);   // tira los dados al romper un ladrillo
    void soltar(TipoPowerUp tipo, double centroX, double centroY);
    void actualizar(const QRectF &paleta, qint64 ahoraMs);  // una vez por cuadro
    void terminar(TipoPowerUp tipo);                        // fuerza el fin de un efecto
    bool estaActivo(TipoPowerUp tipo) const { return efectos[static_cast<int>(tipo)].cantidad > 0; }
    void reiniciar();                                       // limpia todo en silencio (nivel nuevo)
    void setContexto(int nivel, bool libre, int racha) { nivelActual = nivel; modoLibre = libre; rachaLibre = racha; }
    void setPesoExtraMultipelota(int peso) { pesoExtraMultipelota = peso; }
};

#endif // POWERUP_H
