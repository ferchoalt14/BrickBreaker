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




class MotorJuego : public QObject
{
    Q_OBJECT
    friend class CatalogoPowerUps;
    friend class CatalogoBloques;
private:
    QGraphicsScene *escena;
    QTimer *timer;
    QElapsedTimer reloj;       
    Paleta *paleta;
    Pelota *pelota;            
    Pelota *extras;            
    GestorPowerUps *powerUps;  

    
    QThread *hilo;
    TrabajadorFisicas *trabajador;
    bool esperandoCalculo;     
    int siguienteIdExtra;

    
    Pila<int> reservaBolas;
    int contadorBolasExtra;

    
    
    int skinBola;

    int filas;
    int columnas;
    Bloque **matriz;           
    int bloquesRestantes;      
    double anchoBloque;        
    double altoBloque;

    
    double *desplazFilas;      
    int *dirFilas;             
    double velocidadFilas;     

    
    double velocidadInicial;   
    double velocidadActual;    
    double velocidadMaxima;
    double aceleracion;        
    int ultimaAceleracionS;

    
    bool pausado;
    qint64 msPausados;         
    qint64 inicioPausaMs;

    
    bool modoDev;

    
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

    
    int nivelActual;
    int vidas;
    int puntos;
    int tiempoLimiteS;
    int ultimoSegundo;
    bool enJuego;
    bool esperandoInicio;      

    
    void crearNivel(int nivel);
    char letraCelda(int fila, int columna, int nivel) const;
    TipoBloque tipoParaCelda(int fila, int columna, int nivel) const;
    bool celdaVacia(int fila, int columna, int nivel) const;   
    bool filaMovil(int fila, int nivel) const;                 
    void liberarBloques();
    void moverFilasMoviles();
    void acelerarPelotas();
    qint64 ahoraMs() const;    
    bool devActivo() const;    

    
    void actualizarRegeneradores();
    void reforzarVecinos(int fila, int columna, int radio, int tope);
    void procesarBloques(Pelota *bola);
    void aplicarGolpe(int fila, int columna, const QPointF &centroBola);
    void registrarDestruccion(const QRectF &rectBloque, int fila, int columna);
<<<<<<< HEAD
    void explotar(int fila, int columna, const QRectF &rectBloque, int radio, int golpes);   // ladrillo explosivo (nivel 5): dano a los vecinos
    void dibujarExplosion(const QPointF &centro, int alcance);
=======
    void explotar(int fila, int columna, const QRectF &rectBloque);   
    void dibujarExplosion(const QPointF &centro);
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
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

<<<<<<< HEAD
    // ---- Efectos de power-ups (ver REPISA DE POWER-UPS en powerup.h) ----
    void crearExtras(int cantidad);
    int golpesLaserActivos() const;
=======
    
    void crearExtras();
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    void liberarExtras();
    void actualizarTamanoPaleta();
    bool golpearConLaser(Bloque &b);   
    void dispararLaser(int fila, int columna, const QRectF &rectGolpeado, const QPointF &centroBola);
    void dibujarRayo(const QPointF &desde, const QPointF &hasta);

private slots:
    void actualizarFrame();    
    void aplicarCalculo(SalidaFisica resultado);   
    void aplicarPowerUp(TipoPowerUp tipo);   
    void quitarPowerUp(TipoPowerUp tipo);    

signals:
    void pedirCalculo(EntradaFisica entrada);      
    
    void bloqueDestruido();
    void pelotaPerdida();
    void segundoTranscurrido(int tiempoRestante);
    void vidasCambiaron(int vidas);
    void puntosCambiaron(int puntos);
    
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas);
    void nivelPerdido(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);
    void lluviaPowerUps(int segundos, bool anuncio);
    void escenarioLibreCompletado(int nivel);      

public:
    explicit MotorJuego(QObject *padre = nullptr);
    ~MotorJuego() override;

    QGraphicsScene* get_escena() const { return escena; }
    Paleta* getPaleta() const { return paleta; }
    Pelota* getPelota() const { return pelota; }

    
    
    void setSkinBola(int indice);
    int getSkinBola() const { return skinBola; }

    void setModoDev(bool activo) { modoDev = activo; }
    void forzarVictoria();         
    void iniciar(int nivel, bool libre = false, int racha = 0);
    void nuevaSesionLibre();
    bool esModoLibre() const { return modoLibre; }
    void detener();
    void pausar();             
    void reanudar();
    bool estaPausado() const { return pausado; }
    bool estaEsperando() const { return esperandoInicio; }
    void comenzar();               
    bool estaEnJuego() const { return enJuego; }
};

#endif 
