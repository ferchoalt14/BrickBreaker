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

// ============================================================
//  REPISA DE POWER-UPS
//  Para un power-up NUEVO se tocan solo 3 lugares:
//    1) aqui: agregarlo al enum y a datosPowerUp() (letra, icono, color, duracion, peso)
//    2) MotorJuego::aplicarPowerUp()  -> que pasa al activarse
//    3) MotorJuego::quitarPowerUp()   -> que pasa al terminar (si tiene duracion)
//  El resto (caida, atrapado, cola de temporizadores e icono en pantalla) es automatico.
// ============================================================
enum class TipoPowerUp {
    PaletaGrande,
    PaletaChica,
    Laser,
    Multipelota,
    PuntosDobles,
    BolaExtra,      // instantaneo: se guarda una bola extra en el inventario (una Pila)
    Cantidad        // siempre al final: sirve para contar los tipos
};

constexpr int CANTIDAD_POWERUPS = static_cast<int>(TipoPowerUp::Cantidad);

struct DatosPowerUp {
    QString letra;      // texto de respaldo si la imagen no carga
    QString icono;      // imagen del recurso (resources.qrc)
    QString mensaje;    // aviso que sale en pantalla al atraparlo
    QColor  color;      // fondo de la capsula
    int     duracionS;  // 0 = instantaneo (sin timer ni icono)
    int     peso;       // que tan seguido cae (mas alto = mas comun)
};

inline DatosPowerUp datosPowerUp(TipoPowerUp tipo)
{
    switch (tipo) {
    case TipoPowerUp::PaletaGrande:  return DatosPowerUp{ QString("G"),  QString(":/images/plusPaleta.png"), QString::fromUtf8("¡Paleta grande!"),  QColor("#2ecc71"), Config::POWERUP_DURACION_S, 3 };
    case TipoPowerUp::PaletaChica:   return DatosPowerUp{ QString("P"),  QString(":/images/minusPaleta.png"), QString::fromUtf8("¡Paleta chica!"), QColor("#e67e22"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::Laser:         return DatosPowerUp{ QString("L"),  QString(":/images/laserBall.png"),   QString::fromUtf8("¡Láser activado!"), QColor("#e74c3c"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::Multipelota:   return DatosPowerUp{ QString("M"),  QString(":/images/multiBall.png"),   QString::fromUtf8("¡Multipelota!"), QColor("#3498db"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::PuntosDobles:  return DatosPowerUp{ QString("x2"), QString(":/images/doublePts.png"),   QString::fromUtf8("¡Puntos dobles!"), QColor("#9b59b6"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::BolaExtra:     return DatosPowerUp{ QString("+1"), QString(":/images/plusBall.png"),    QString::fromUtf8("¡Bola extra! +1"), QColor("#f1c40f"), 0, 1 };
    case TipoPowerUp::Cantidad:      break;
    }
    return DatosPowerUp{ QString("?"), QString(), QString(), QColor("#ffffff"), 0, 0 };
}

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
    static TipoPowerUp tipoAleatorio(int pesoExtraMultipelota = 0);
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
    int pesoExtraMultipelota;           // lo fija cada nivel (ver Config::DatosNivel)
    QGraphicsRectItem *mensajeItem;     // aviso "power-up obtenido"
    qint64 mensajeFinMs;
    Cola<EntradaEfecto> cola;           // COLA FIFO: el efecto que se activo primero vence primero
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
    void setPesoExtraMultipelota(int peso) { pesoExtraMultipelota = peso; }
};

#endif // POWERUP_H
