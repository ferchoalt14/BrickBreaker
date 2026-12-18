#ifndef MOTORJUEGO_H
#define MOTORJUEGO_H

#include <QObject>
#include <QGraphicsScene>
#include <QTimer>
#include <QElapsedTimer>
#include <QThread>
#include <QPointF>
#include "bloque.h"
#include "paleta.h"
#include "pelota.h"
#include "skinbola.h"
#include "powerup.h"
#include "estructuras.h"
#include "hilofisicas.h"
#include "resultado.h"
#include "eventoslibre.h"

// Coordina las piezas: la escena, la paleta, la pelota y la matriz de ladrillos.
// Cada pieza vive en su propia clase; aqui se deciden las REGLAS de la partida
// (vidas, puntos, tiempo, victoria y derrota), cada una en su propia funcion.
class MotorJuego : public QObject
{
    Q_OBJECT
    friend class CatalogoPowerUps;
    friend class CatalogoBloques;
private:
    QGraphicsScene *escena;
    QTimer *timer;
    QElapsedTimer reloj;       // tiempo real transcurrido de la partida
    Paleta *paleta;
    Pelota *pelota;            // la pelota ORIGINAL (si cae, se pierde una vida)
    Pelota *extras;            // lista enlazada de pelotas extra (multipelota)
    GestorPowerUps *powerUps;  // capsulas, cola de temporizadores e iconos

    // Hilo secundario (QThread) que calcula las fisicas de las pelotas extra
    QThread *hilo;
    TrabajadorFisicas *trabajador;
    bool esperandoCalculo;     // true mientras el hilo aun no responde
    int siguienteIdExtra;

    // Inventario de bolas extra: PILA (la ultima guardada es la primera en usarse)
    Pila<int> reservaBolas;
    int contadorBolasExtra;

    // Apariencia de TODAS las pelotas de la partida (la original y las extras del multipelota).
    // Solo es dibujo: la fisica y el tamano no dependen de la skin.
    int skinBola;

    int filas;
    int columnas;
    Bloque **matriz;           // matriz dinamica con punteros dobles (new / delete[])
    int bloquesRestantes;      // ladrillos destructibles que quedan
    double anchoBloque;        // tamano de los ladrillos del nivel actual
    double altoBloque;

    // Filas moviles (nivel 3): un desplazamiento y una direccion por fila (arreglos dinamicos)
    double *desplazFilas;      // cuanto se ha movido cada fila respecto a su lugar original
    int *dirFilas;             // +1 = derecha, -1 = izquierda
    double velocidadFilas;     // 0 = las filas no se mueven

    // Aceleracion progresiva de la pelota (nivel 3)
    double velocidadInicial;   // velocidad con la que empieza el nivel
    double velocidadActual;    // velocidad ahora (sube con el tiempo)
    double velocidadMaxima;
    double aceleracion;        // multiplicador; 1.0 = no acelera
    int ultimaAceleracionS;

    // Pausa: el reloj de la partida NO cuenta el tiempo pausado
    bool pausado;
    qint64 msPausados;         // total de milisegundos que estuvo en pausa
    qint64 inicioPausaMs;

    // Modo desarrollador (ver Config::DEV_MODO_DISPONIBLE): vidas infinitas y tecla P para pasar el nivel
    bool modoDev;

    // Modo libre: vidas y tiempo infinitos; al limpiar el escenario se avisa en vez de ganar
    bool modoLibre;
    int segundosLibre;
    int rachaLibre;
    EventosLibre eventosLibre;
    qint64 msLibreAcumulados = 0;
    int lluviaSegundos = 0;
    bool lluviaAnuncio = false;
    void actualizarEventosLibre();
    void ocultarEventoLibre();
    void acumularTiempoLibre();

    // Estado de la partida
    int nivelActual;
    int vidas;
    int puntos;
    int tiempoLimiteS;
    int ultimoSegundo;
    bool enJuego;
    bool esperandoInicio;      // true: el nivel esta armado pero quieto, esperando el clic del jugador

    // ---- Construccion del nivel ----
    void crearNivel(int nivel);
    char letraCelda(int fila, int columna, int nivel) const;
    TipoBloque tipoParaCelda(int fila, int columna, int nivel) const;
    bool celdaVacia(int fila, int columna, int nivel) const;   // true = ahi no va ladrillo
    bool filaMovil(int fila, int nivel) const;                 // true = la fila se desplaza
    void liberarBloques();
    void moverFilasMoviles();
    void acelerarPelotas();
    qint64 ahoraMs() const;    // milisegundos de juego (sin contar la pausa)
    bool devActivo() const;    // true solo si el modo desarrollador existe Y esta activado

    // ---- Reglas del juego (una funcion por regla) ----
    void actualizarRegeneradores();
    void reforzarVecinos(int fila, int columna, int radio, int tope);
    void procesarBloques(Pelota *bola);
    void aplicarGolpe(int fila, int columna, const QPointF &centroBola);
    void registrarDestruccion(const QRectF &rectBloque, int fila, int columna);
    void explotar(int fila, int columna, const QRectF &rectBloque, int radio, int golpes);   // ladrillo explosivo (nivel 5): dano a los vecinos
    void dibujarExplosion(const QPointF &centro, int alcance);
    int vidasTotales() const;
    void pedirCalculoExtras();
    bool promoverExtra();
    void crearMuros();
    Pelota* buscarExtra(int id) const;
    void quitarExtra(Pelota *objetivo);
    void reiniciarPelota();
    void relanzarDesdePaleta();
    void sumarPuntos(int cantidad);
    void perderVida();
    void revisarTiempo();
    void terminarPorVictoria();
    void terminarPorDerrota(RazonDerrota razon);

    // ---- Efectos de power-ups (ver REPISA DE POWER-UPS en powerup.h) ----
    void crearExtras(int cantidad);
    int golpesLaserActivos() const;
    void liberarExtras();
    void actualizarTamanoPaleta();
    bool golpearConLaser(Bloque &b);   // >>> REPISA DEL LASER: dano de un impacto segun el tipo de ladrillo
    void dispararLaser(int fila, int columna, const QRectF &rectGolpeado, const QPointF &centroBola);
    void dibujarRayo(const QPointF &desde, const QPointF &hasta);

private slots:
    void actualizarFrame();    // se ejecuta cada FRAME_MS milisegundos
    void aplicarCalculo(SalidaFisica resultado);   // llega del hilo de fisicas
    void aplicarPowerUp(TipoPowerUp tipo);   // >>> REPISA DE POWER-UPS (2/3)
    void quitarPowerUp(TipoPowerUp tipo);    // >>> REPISA DE POWER-UPS (3/3)

signals:
    void pedirCalculo(EntradaFisica entrada);      // se envia al hilo de fisicas
    // >>> REPISA DE SENALES: conectar aqui sonidos, efectos, power-ups, etc.
    void bloqueDestruido();
    void pelotaPerdida();
    void segundoTranscurrido(int tiempoRestante);
    void vidasCambiaron(int vidas);
    void puntosCambiaron(int puntos);
    // puntos = puntaje FINAL (ladrillos + bono de tiempo + bono de vidas); estrellas de 1 a 3
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas);
    void nivelPerdido(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);
    void lluviaPowerUps(int segundos, bool anuncio);
    void escenarioLibreCompletado(int nivel);      // solo en modo libre

public:
    explicit MotorJuego(QObject *padre = nullptr);
    ~MotorJuego() override;

    QGraphicsScene* get_escena() const { return escena; }
    Paleta* getPaleta() const { return paleta; }
    Pelota* getPelota() const { return pelota; }

    // Skin de la bola (indice de SkinBola). Se puede cambiar en cualquier momento: se aplica a la
    // original, a las extras que ya existen y a las que se creen despues.
    void setSkinBola(int indice);
    int getSkinBola() const { return skinBola; }

    void setModoDev(bool activo) { modoDev = activo; }
    void forzarVictoria();         // solo modo desarrollador (tecla P): gana el nivel al instante
    void iniciar(int nivel, bool libre = false, int racha = 0);
    void nuevaSesionLibre();
    bool esModoLibre() const { return modoLibre; }
    void detener();
    void pausar();             // congela pelotas, ladrillos, power-ups y cronometro
    void reanudar();
    bool estaPausado() const { return pausado; }
    bool estaEsperando() const { return esperandoInicio; }
    void comenzar();               // el jugador hizo clic: empieza a correr el nivel
    bool estaEnJuego() const { return enJuego; }
};

#endif // MOTORJUEGO_H
