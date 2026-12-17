#include "efectossonido.h"
#include "motorjuego.h"
#include "configjuego.h"
#include <QColor>
#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QPen>
#include <QTimer>
#include <QRandomGenerator>
#include <algorithm>
#include "configfisicas.h"

MotorJuego::MotorJuego(QObject *parent) : QObject(parent),
    escena(nullptr), timer(nullptr), paleta(nullptr), pelota(nullptr),
    extras(nullptr), powerUps(nullptr),
    hilo(nullptr), trabajador(nullptr), esperandoCalculo(false), siguienteIdExtra(0),
    contadorBolasExtra(0), skinBola(SkinBola::BASICA),
    filas(0), columnas(0), matriz(nullptr), bloquesRestantes(0),
    anchoBloque(0), altoBloque(0),
    desplazFilas(nullptr), dirFilas(nullptr), velocidadFilas(0),
    velocidadInicial(Config::PELOTA_VELOCIDAD), velocidadActual(Config::PELOTA_VELOCIDAD),
    velocidadMaxima(0), aceleracion(1.0), ultimaAceleracionS(0),
    pausado(false), msPausados(0), inicioPausaMs(0), modoDev(false),
    modoLibre(false), segundosLibre(0), rachaLibre(0),
    nivelActual(Config::NIVEL_1), vidas(0), puntos(0),
    tiempoLimiteS(0), ultimoSegundo(0), enJuego(false), esperandoInicio(false)
{
    escena = new QGraphicsScene(this);
    escena->setSceneRect(0, 0, Config::ESCENA_ANCHO, Config::ESCENA_ALTO);
    escena->setBackgroundBrush(QColor("#0b0f1e"));
    crearMuros();

    paleta = new Paleta(escena);
    pelota = new Pelota(escena);

    powerUps = new GestorPowerUps(escena, this);
    connect(powerUps, &GestorPowerUps::efectoActivado, this, &MotorJuego::aplicarPowerUp);
    connect(powerUps, &GestorPowerUps::efectoTerminado, this, &MotorJuego::quitarPowerUp);

    
    qRegisterMetaType<EntradaFisica>("EntradaFisica");
    qRegisterMetaType<SalidaFisica>("SalidaFisica");
    hilo = new QThread(this);
    trabajador = new TrabajadorFisicas();            
    trabajador->moveToThread(hilo);
    connect(hilo, &QThread::finished, trabajador, &QObject::deleteLater);
    connect(this, &MotorJuego::pedirCalculo, trabajador, &TrabajadorFisicas::calcular);
    connect(trabajador, &TrabajadorFisicas::calculado, this, &MotorJuego::aplicarCalculo);
    hilo->start();

    timer = new QTimer(this);
    timer->setTimerType(Qt::PreciseTimer);   
    connect(timer, &QTimer::timeout, this, &MotorJuego::actualizarFrame);
}



MotorJuego::~MotorJuego()
{
    if (timer) {
        timer->stop();
    }
    if (hilo) {                
        hilo->quit();
        hilo->wait();
    }
    liberarBloques();
    liberarExtras();
    delete powerUps;           
    powerUps = nullptr;
    delete pelota;
    pelota = nullptr;
    delete paleta;
    paleta = nullptr;
}


<<<<<<< HEAD
// >>> REPISA DE NIVELES: el tipo de ladrillo de cada celda sale del DIBUJO del nivel
// (MAPA_NIVEL_x en configjuego.h). CatalogoBloques traduce la letra y aplica el sorteo.
char MotorJuego::letraCelda(int fila, int columna, int nivel) const
{
    if (modoLibre) { return Config::celdaLibre(rachaLibre, fila, columna); }
    return Config::celdaDeMapa(nivel, fila, columna);
}
TipoBloque MotorJuego::tipoParaCelda(int fila, int columna, int nivel) const
{
    return CatalogoBloques::elegir(letraCelda(fila, columna, nivel), nivel, modoLibre,
                                   rachaLibre, QRandomGenerator::global()->bounded(100));
}
=======






TipoBloque MotorJuego::tipoParaCelda(int fila, int columna, int nivel) const
{
    switch (modoLibre ? Config::celdaLibre(rachaLibre, fila, columna)
                      : Config::celdaDeMapa(nivel, fila, columna)) {
    case 'R': return TipoBloque::Reforzado;        
    case 'B': return TipoBloque::Blindado;         
    case 'X': return TipoBloque::Indestructible;   
    case 'G': return TipoBloque::Regenerador;
    case 'F': return TipoBloque::Reforzador;
    case 'E': return TipoBloque::Explosivo;        
    case 'N':
    default:  return TipoBloque::Normal;           
    }
}


>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
bool MotorJuego::celdaVacia(int fila, int columna, int nivel) const
{
    return letraCelda(fila, columna, nivel) == '.';
}
<<<<<<< HEAD
=======


>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
bool MotorJuego::filaMovil(int fila, int nivel) const
{
    if (modoLibre) { return Config::filaMovilLibre(rachaLibre, fila); }
    return Config::filaEsMovil(nivel, fila);
}


void MotorJuego::crearNivel(int nivel)
{
    liberarBloques();

    Config::DatosNivel datos = Config::datosNivel(nivel);
    if (modoLibre) { datos = Config::datosLibre(rachaLibre); }
    filas = datos.filas;
    columnas = datos.columnas;
    anchoBloque = Config::anchoBloque(columnas);
    altoBloque = datos.bloqueAlto;
    velocidadFilas = datos.velocidadFilas;
    bloquesRestantes = 0;

    
    matriz = new Bloque*[filas];
    for (int f = 0; f < filas; ++f) {
        matriz[f] = new Bloque[columnas];
    }

    
    desplazFilas = new double[filas];
    dirFilas = new int[filas];
    for (int f = 0; f < filas; ++f) {
        desplazFilas[f] = 0.0;
<<<<<<< HEAD
        dirFilas[f] = -1;
        if (f % 4 == 1) { dirFilas[f] = 1; }     // filas 1, 5 salen a la derecha; 3, 7 a la izquierda
=======
        dirFilas[f] = (f % 4 == 1) ? 1 : -1;     
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }

    const double paso = anchoBloque + Config::BLOQUE_SEPARACION;
    for (int f = 0; f < filas; ++f) {
        for (int c = 0; c < columnas; ++c) {
            if (celdaVacia(f, c, nivel)) {
                continue;                        
            }
            double x = Config::BLOQUES_INICIO_X + c * paso;
            double y = Config::BLOQUES_INICIO_Y + f * (altoBloque + Config::BLOQUE_SEPARACION);
            TipoBloque tipo = tipoParaCelda(f, c, nivel);

            matriz[f][c].crear(escena, x, y, tipo, anchoBloque, altoBloque);
            if (matriz[f][c].esDestructible()) {
                ++bloquesRestantes;
            }
        }
    }
}


bool MotorJuego::devActivo() const
{
    return Config::DEV_MODO_DISPONIBLE && modoDev;
}


void MotorJuego::forzarVictoria()
{
    if (devActivo() && enJuego && !pausado) {
        terminarPorVictoria();
    }
}


void MotorJuego::liberarBloques()
{
    if (matriz) {
        for (int f = 0; f < filas; ++f) {
            delete[] matriz[f];
            matriz[f] = nullptr;
        }
        delete[] matriz;
        matriz = nullptr;
    }
    delete[] desplazFilas;
    desplazFilas = nullptr;
    delete[] dirFilas;
    dirFilas = nullptr;
}



void MotorJuego::moverFilasMoviles()
{
    if (velocidadFilas <= 0.0 || !matriz || !desplazFilas || !dirFilas) {
        return;
    }
    const double paso = anchoBloque + Config::BLOQUE_SEPARACION;

    for (int f = 0; f < filas; ++f) {
        if (!filaMovil(f, nivelActual)) {
            continue;
        }
        desplazFilas[f] += dirFilas[f] * velocidadFilas;
        if (desplazFilas[f] >= paso) {
            desplazFilas[f] = paso;
            dirFilas[f] = -1;
        } else if (desplazFilas[f] <= -paso) {
            desplazFilas[f] = -paso;
            dirFilas[f] = 1;
        }

        for (int c = 0; c < columnas; ++c) {
            if (matriz[f][c].estaActivo()) {
                matriz[f][c].moverA(Config::BLOQUES_INICIO_X + c * paso + desplazFilas[f]);
            }
        }
    }
}



void MotorJuego::acelerarPelotas()
{
    if (aceleracion <= 1.0 || velocidadActual >= velocidadMaxima) {
        return;
    }
    int usado = static_cast<int>(ahoraMs() / 1000);
    if (usado - ultimaAceleracionS < Config::ACELERACION_CADA_S) {
        return;
    }
    ultimaAceleracionS = usado;

    velocidadActual = qMin(velocidadActual * aceleracion, velocidadMaxima);
    pelota->setVelocidadBase(velocidadActual);
    pelota->setVelocidad(velocidadActual);
    for (Pelota *p = extras; p; p = p->siguiente) {
        p->setVelocidad(velocidadActual);
    }
}


qint64 MotorJuego::ahoraMs() const
{
    return reloj.elapsed() - msPausados;
}






void MotorJuego::iniciar(int nivel, bool libre, int racha)
{
    acumularTiempoLibre();
    if (modoLibre) EfectosSonido::pausarJackpot();
    if (!libre) EfectosSonido::detenerJackpot();
    ocultarEventoLibre();
    rachaLibre = 0;
    if (libre) { rachaLibre = qMax(0, racha); }
    Config::DatosNivel datos = Config::datosNivel(nivel);
    if (libre) { datos = Config::datosLibre(rachaLibre); }

    modoLibre = libre;
    segundosLibre = 0;
    nivelActual = nivel;
    vidas = datos.vidas;
    puntos = 0;
    tiempoLimiteS = datos.tiempoS;
    ultimoSegundo = 0;

    velocidadInicial = datos.velocidadPelota;
    velocidadActual = datos.velocidadPelota;
    velocidadMaxima = datos.velocidadMaxima;
    aceleracion = datos.aceleracion;
    ultimaAceleracionS = 0;
    pausado = false;
    msPausados = 0;
    inicioPausaMs = 0;
    powerUps->setContexto(nivel, libre, rachaLibre);
    powerUps->setPesoExtraMultipelota(datos.pesoMultipelota);

    pelota->setVelocidadBase(datos.velocidadPelota);
    liberarExtras();                         
    reservaBolas.vaciar();
    powerUps->reiniciar();
    paleta->setAncho(Config::PALETA_ANCHO);
    crearNivel(nivel);
    reiniciarPelota();
    paleta->reiniciar();
    paleta->detener();

    
    emit vidasCambiaron(vidasTotales());
    emit puntosCambiaron(puntos);
    if (modoLibre) { emit segundoTranscurrido(0); }
    else { emit segundoTranscurrido(tiempoLimiteS); }

    
    
    enJuego = true;
    reloj.start();
    pausado = true;
    esperandoInicio = true;
    inicioPausaMs = reloj.elapsed();
    timer->stop();
}


void MotorJuego::comenzar()
{
    if (!esperandoInicio) {
        return;
    }
    esperandoInicio = false;
    reanudar();
}

void MotorJuego::detener()
{
    acumularTiempoLibre();
    if (modoLibre) EfectosSonido::pausarJackpot();
    ocultarEventoLibre();
    enJuego = false;
    pausado = false;
    esperandoInicio = false;
    timer->stop();
}



void MotorJuego::pausar()
{
    if (!enJuego || pausado) {
        return;
    }
    pausado = true;
    inicioPausaMs = reloj.elapsed();
    timer->stop();
    if (modoLibre) EfectosSonido::pausarJackpot();
    paleta->detener();
}

void MotorJuego::reanudar()
{
    if (!pausado) {
        return;
    }
    msPausados += reloj.elapsed() - inicioPausaMs;
    pausado = false;
    if (enJuego) {
        if (modoLibre) EfectosSonido::reanudarJackpot();
        timer->start(Config::FRAME_MS);
    }
}


void MotorJuego::setSkinBola(int indice)
{
    if (!SkinBola::indiceValido(indice)) {
        indice = SkinBola::BASICA;
    }
    skinBola = indice;
    pelota->setSkin(indice);
    for (Pelota *p = extras; p; p = p->siguiente) {
        p->setSkin(indice);
    }
}

void MotorJuego::reiniciarPelota()
{
    pelota->reiniciar(Config::PELOTA_INICIO_X, Config::PELOTA_INICIO_Y);
}


void MotorJuego::relanzarDesdePaleta()
{
    const QRectF rectPaleta = paleta->rect();
    const double x = rectPaleta.center().x() - Config::PELOTA_DIAMETRO / 2.0;
    const double y = rectPaleta.top() - (Config::PELOTA_DIAMETRO +
                                        Config::PELOTA_DIAMETRO_VISUAL) / 2.0 - 1.0;
    pelota->reiniciar(x, y);
}


void MotorJuego::acumularTiempoLibre()
{
    if (modoLibre && enJuego && reloj.isValid()) {
        qint64 finReloj = reloj.elapsed();
        if (pausado) { finReloj = inicioPausaMs; }
        msLibreAcumulados += qMax<qint64>(0, finReloj - msPausados);
    }
}

void MotorJuego::nuevaSesionLibre()
{
    detener();
    EfectosSonido::detenerJackpot();
    msLibreAcumulados = 0;
    eventosLibre = EventosLibre{};
}

void MotorJuego::ocultarEventoLibre()
{
    lluviaSegundos = 0;
    lluviaAnuncio = false;
    emit lluviaPowerUps(0, false);
}

void MotorJuego::actualizarEventosLibre()
{
    if (!modoLibre) return;
    auto *azar = QRandomGenerator::global();
    const auto estado = eventosLibre.actualizar(msLibreAcumulados + ahoraMs(),
        rachaLibre == 0, [azar]() { return azar->bounded(100); });
    if (estado.anticipacion) EfectosSonido::jackpot();
    if (estado.segundosRestantes != lluviaSegundos || estado.anuncio != lluviaAnuncio) {
        lluviaSegundos = estado.segundosRestantes;
        lluviaAnuncio = estado.anuncio;
        emit lluviaPowerUps(lluviaSegundos, lluviaAnuncio);
    }
    if (!estado.oleada) return;
<<<<<<< HEAD
    // Una capsula de cada tipo por oleada, en carriles y orden aleatorios.
    // Se utiliza la lista enlazada existente; no se activan efectos sin atraparlos.
    std::vector<TipoPowerUp> tipos;
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (d.peso > 0 && CatalogoPowerUps::disponible(d, nivelActual, true, rachaLibre)) { tipos.push_back(d.tipo); }
=======
    
    
    int tipos[CANTIDAD_POWERUPS];
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) tipos[i] = i;
    for (int i = CANTIDAD_POWERUPS - 1; i > 0; --i) {
        const int j = azar->bounded(i + 1);
        const int aux = tipos[i]; tipos[i] = tipos[j]; tipos[j] = aux;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }
    int cantidad = static_cast<int>(tipos.size());
    if (cantidad == 0) { return; }
    for (int i = cantidad - 1; i > 0; --i) {
        const int j = azar->bounded(i + 1);
        std::swap(tipos[i], tipos[j]);
    }
    const double carril = (Config::CAMPO_X_MAX - Config::CAMPO_X_MIN) / cantidad;
    const double margen = qMin(Config::POWERUP_ANCHO / 2.0, carril / 2.0);
    for (int i = 0; i < cantidad; ++i) {
        const double x = Config::CAMPO_X_MIN + i * carril + margen
                         + azar->generateDouble() * (carril - 2 * margen);
        powerUps->soltar(tipos[i], x, Config::POWERUP_ALTO / 2.0);
    }
}


void MotorJuego::actualizarRegeneradores()
{
    if (!matriz) return;
    const qint64 tiempo = ahoraMs();
    for (int f = 0; f < filas; ++f)
        for (int c = 0; c < columnas; ++c)
            matriz[f][c].regenerar(tiempo);
}

void MotorJuego::reforzarVecinos(int fila, int columna, int radio, int tope)
{
    for (int f = qMax(0, fila-radio); f <= qMin(filas-1, fila+radio); ++f)
        for (int c = qMax(0, columna-radio); c <= qMin(columnas-1, columna+radio); ++c)
            if (f != fila || c != columna) matriz[f][c].reforzar(tope);
}

void MotorJuego::actualizarFrame()
{
    if (!enJuego) {
        return;
    }

    paleta->actualizar();
    moverFilasMoviles();                 
    actualizarEventosLibre();
    actualizarRegeneradores();
    powerUps->actualizar(paleta->rect(), ahoraMs());

    
    pelota->mover();
    bool rebotoPared = false;
    const bool cayo = pelota->rebotarParedes(&rebotoPared);
    if (rebotoPared && !cayo) EfectosSonido::rebote();
    if (cayo) {      
        
        if (!promoverExtra()) {
            emit pelotaPerdida();
            perderVida();
            return;
        }
    }
    if (pelota->rebotarConPaleta(paleta->rect())) EfectosSonido::rebote();
    procesarBloques(pelota);
    if (!enJuego) {
        return;
    }

    pedirCalculoExtras();                

    revisarTiempo();
}






bool MotorJuego::promoverExtra()
{
    Pelota *candidata = extras;
    if (!candidata) {
        return false;
    }
    pelota->aplicarDatos(candidata->datos());
    quitarExtra(candidata);
    return true;
}


void MotorJuego::crearMuros()
{
    QColor relleno("#121832");
    QPen borde(QColor("#00e5ff"), 2);

    QGraphicsRectItem *izquierdo = escena->addRect(0, 0, Config::CAMPO_X_MIN, Config::ESCENA_ALTO,
                                                   QPen(Qt::NoPen), QBrush(relleno));
    QGraphicsRectItem *derecho = escena->addRect(Config::CAMPO_X_MAX, 0,
                                                 Config::ESCENA_ANCHO - Config::CAMPO_X_MAX, Config::ESCENA_ALTO,
                                                 QPen(Qt::NoPen), QBrush(relleno));
    izquierdo->setZValue(1);
    derecho->setZValue(1);

    QGraphicsLineItem *lineaIzq = escena->addLine(Config::CAMPO_X_MIN, 0, Config::CAMPO_X_MIN, Config::ESCENA_ALTO, borde);
    QGraphicsLineItem *lineaDer = escena->addLine(Config::CAMPO_X_MAX, 0, Config::CAMPO_X_MAX, Config::ESCENA_ALTO, borde);
    lineaIzq->setZValue(1);
    lineaDer->setZValue(1);
}



void MotorJuego::pedirCalculoExtras()
{
    if (!extras || esperandoCalculo || !matriz) {
        return;
    }

    EntradaFisica entrada;
    entrada.paleta = paleta->rect();

    int n = 0;
    for (Pelota *p = extras; p && n < MAX_BOLAS_HILO; p = p->siguiente) {
        entrada.bolas[n++] = p->datos();
    }
    entrada.numBolas = n;

    int k = 0;
    for (int f = 0; f < filas; ++f) {
        for (int c = 0; c < columnas; ++c) {
            const Bloque &b = matriz[f][c];
            entrada.bloqueActivo[k] = b.estaActivo();
            entrada.bloque[k] = QRectF();
            if (b.estaActivo()) { entrada.bloque[k] = b.rect(); }
            ++k;
        }
    }
    entrada.numBloques = k;

    esperandoCalculo = true;
    emit pedirCalculo(entrada);          
}



void MotorJuego::aplicarCalculo(SalidaFisica resultado)
{
    esperandoCalculo = false;
    if (!enJuego || pausado) {
        return;                          
    }

    for (int i = 0; i < resultado.numBolas; ++i) {
        Pelota *bola = buscarExtra(resultado.bolas[i].id);
        if (!bola) {
            continue;                    
        }
        if (resultado.cayo[i]) {         
            quitarExtra(bola);
            continue;
        }

        if (resultado.reboto[i]) EfectosSonido::rebote();
        bola->aplicarDatos(resultado.bolas[i]);
<<<<<<< HEAD
        // Si la pelota acelero mientras el hilo calculaba, el resultado trae la velocidad vieja
        if (!FisicasConfig::VELOCIDAD_VARIABLE && qAbs(bola->getVelocidad() - velocidadActual) > 0.01 && aceleracion > 1.0) {
=======
        
        if (qAbs(bola->getVelocidad() - velocidadActual) > 0.01 && aceleracion > 1.0) {
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
            bola->setVelocidad(velocidadActual);
        }

        int indice = resultado.bloqueGolpeado[i];
        if (indice >= 0 && columnas > 0 && matriz) {
            aplicarGolpe(indice / columnas, indice % columnas, bola->rect().center());
            if (!enJuego) {
                return;                  
            }
        }
    }
}

Pelota* MotorJuego::buscarExtra(int id) const
{
    for (Pelota *p = extras; p; p = p->siguiente) {
        if (p->id == id) {
            return p;
        }
    }
    return nullptr;
}


void MotorJuego::quitarExtra(Pelota *objetivo)
{
    Pelota *anterior = nullptr;
    for (Pelota *p = extras; p; anterior = p, p = p->siguiente) {
        if (p != objetivo) {
            continue;
        }
        if (anterior) {
            anterior->siguiente = p->siguiente;
        } else {
            extras = p->siguiente;
        }
        delete p;
        return;
    }
}






void MotorJuego::procesarBloques(Pelota *bola)
{
    for (int f = 0; f < filas; ++f) {
        for (int c = 0; c < columnas; ++c) {
            Bloque &b = matriz[f][c];
            if (!b.estaActivo()) {
                continue;
            }
            if (!bola->rebotarContraRect(b.rect())) {
                continue;
            }
            aplicarGolpe(f, c, bola->rect().center());
            return;
        }
    }
}


void MotorJuego::aplicarGolpe(int fila, int columna, const QPointF &centroBola)
{
    if (fila < 0 || fila >= filas || columna < 0 || columna >= columnas) {
        return;
    }
    Bloque &b = matriz[fila][columna];
    if (!b.estaActivo()) {
        return;                              
    }

    if (b.definicion().alGolpear) { b.definicion().alGolpear(*this, fila, columna); }
    if (!b.estaActivo() || !enJuego) { return; }
    if (!b.esDestructible()) { EfectosSonido::indestructible(); return; }
<<<<<<< HEAD
    QRectF rectGolpeado = b.rect();          // se guarda ANTES: al destruirse ya no tiene rect
    const bool laser = golpesLaserActivos() > 0;
    const bool atraviesa = b.definicion().laserAtraviesa;
=======
    QRectF rectGolpeado = b.rect();          
    const bool laser = powerUps->estaActivo(TipoPowerUp::Laser);
    const bool eraReforzado = b.esDestructible() && b.getTipo() != TipoBloque::Normal;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

    if (b.definicion().radioRefuerzo > 0) {
        reforzarVecinos(fila, columna, b.definicion().radioRefuerzo, b.definicion().topeRefuerzo);
    }

<<<<<<< HEAD
    // Con laser el golpe es mas fuerte (ver golpearConLaser); sin laser es un golpe normal.
    bool destruido = false;
    if (laser) { destruido = golpearConLaser(b); }
    else { destruido = b.recibirGolpe(); }   // true = el ladrillo se destruyo
=======
    
    bool destruido = laser ? golpearConLaser(b) : b.recibirGolpe();   
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    if (destruido) {
        registrarDestruccion(rectGolpeado, fila, columna);
        if (!enJuego) {
            return;                          
        }
    }

    else { EfectosSonido::golpe(); }

<<<<<<< HEAD
    // Power-up laser (pasivo): si el ladrillo golpeado era NORMAL, el rayo lo atraviesa y golpea al de atras.
    // Un reforzado o blindado detiene el rayo: gasta su fuerza en ese ladrillo y no toca al de atras.
    if (b.esDestructible() && laser && atraviesa) {
=======
    
    
    if (b.esDestructible() && laser && !eraReforzado) {
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
        dispararLaser(fila, columna, rectGolpeado, centroBola);
    }
}


void MotorJuego::registrarDestruccion(const QRectF &rectBloque, int fila, int columna)
{
    EfectosSonido::destruccion();
    --bloquesRestantes;
    sumarPuntos(Config::PUNTOS_POR_BLOQUE);
    powerUps->intentarSoltar(rectBloque, ahoraMs());        
    emit bloqueDestruido();

<<<<<<< HEAD
    // El tipo se conserva en la celda aunque el ladrillo ya se haya destruido.
    const auto &d = matriz[fila][columna].definicion();
    if (d.alDestruir) { d.alDestruir(*this, fila, columna); }
    if (d.radioExplosion > 0 && d.golpesExplosion > 0 && enJuego) {
        explotar(fila, columna, rectBloque, d.radioExplosion, d.golpesExplosion);
=======
    
    if (matriz[fila][columna].getTipo() == TipoBloque::Explosivo) {
        explotar(fila, columna, rectBloque);
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }
    if (bloquesRestantes == 0 && enJuego) {                 
        terminarPorVictoria();
    }
}

<<<<<<< HEAD
// >>> REPISA DEL EXPLOSIVO: al romperse, le da Config::EXPLOSION_GOLPES golpe(s) de dano a cada
// ladrillo destructible pegado a el (alcance Config::EXPLOSION_RADIO celdas). Con 2 golpes (valor actual):
// normales, reforzados y explosivos se rompen; los blindados (morados, 3) quedan con 1 golpe y cambian
// de color. A los indestructibles no les pasa nada. Si un vecino explosivo llega a romperse, estalla
// tambien (reaccion en cadena, por recursion).
void MotorJuego::explotar(int fila, int columna, const QRectF &rectBloque, int radio, int golpes)
=======





void MotorJuego::explotar(int fila, int columna, const QRectF &rectBloque)
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
{
    EfectosSonido::explosion();
    dibujarExplosion(rectBloque.center(), radio);
    for (int f = fila - radio; f <= fila + radio; ++f) {
        for (int c = columna - radio; c <= columna + radio; ++c) {
            if ((f == fila && c == columna) || f < 0 || f >= filas || c < 0 || c >= columnas) {
                continue;
            }
            Bloque &vecino = matriz[f][c];
            if (!vecino.estaActivo() || !vecino.esDestructible()) {
                continue;
            }
            QRectF rectVecino = vecino.rect();               
            bool destruido = false;
<<<<<<< HEAD
            for (int i = 0; i < golpes && !destruido; ++i) {
                destruido = vecino.recibirGolpe();           // si se rompe, libera SOLO ese ladrillo
=======
            for (int i = 0; i < Config::EXPLOSION_GOLPES && !destruido; ++i) {
                destruido = vecino.recibirGolpe();           
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
            }
            if (destruido) {
                registrarDestruccion(rectVecino, f, c);
                if (!enJuego) {
                    return;                                  
                }
            } else { EfectosSonido::golpe(); }
        }
    }
}

<<<<<<< HEAD
// Destello naranja que desaparece solo (igual que el rayo del laser).
void MotorJuego::dibujarExplosion(const QPointF &centro, int alcance)
=======

void MotorJuego::dibujarExplosion(const QPointF &centro)
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
{
    const double radio = (anchoBloque + Config::BLOQUE_SEPARACION) * (alcance + 0.5);
    QGraphicsEllipseItem *destello = escena->addEllipse(
        QRectF(centro.x() - radio, centro.y() - radio, radio * 2, radio * 2),
        QPen(QColor("#fff07a"), 3), QBrush(QColor(255, 140, 30, 150)));
    destello->setZValue(5);

    QGraphicsScene *esc = escena;
    QTimer::singleShot(Config::EXPLOSION_VISIBLE_MS, esc, [esc, destello]() {
        esc->removeItem(destello);
        delete destello;
    });
}


int MotorJuego::vidasTotales() const
{
    return vidas + reservaBolas.tamano();
}

void MotorJuego::sumarPuntos(int cantidad)
{
<<<<<<< HEAD
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (powerUps->estaActivo(d.tipo)) { cantidad *= d.multiplicadorPuntos; }
=======
    if (powerUps->estaActivo(TipoPowerUp::PuntosDobles)) {
        cantidad *= Config::MULTIPLICADOR_PUNTOS;    
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }
    puntos += cantidad;
    emit puntosCambiaron(puntos);
}



void MotorJuego::perderVida()
{
    int bolaGuardada = 0;
    if (modoLibre || (devActivo() && Config::DEV_VIDAS_INFINITAS)) {
        
    } else if (reservaBolas.desapilar(bolaGuardada)) {
        emit vidasCambiaron(vidasTotales());
    } else {
        --vidas;
        emit vidasCambiaron(vidasTotales());
        if (vidas <= 0) {
            terminarPorDerrota(RazonDerrota::SinVidas);
            return;
        }
    }
<<<<<<< HEAD
    EfectosSonido::downgrade(); // pelota perdida, pero la partida sigue
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (d.pelotasExtra > 0) { powerUps->terminar(d.tipo); }
    }   // las extras se van con la original
    // Tras perder una vida la pelota vuelve a la velocidad inicial del nivel
=======
    EfectosSonido::downgrade(); 
    powerUps->terminar(TipoPowerUp::Multipelota);   
    
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    velocidadActual = velocidadInicial;
    pelota->setVelocidadBase(velocidadActual);
    ultimaAceleracionS = static_cast<int>(ahoraMs() / 1000);
    relanzarDesdePaleta();
}


void MotorJuego::revisarTiempo()
{
    int usado = static_cast<int>(ahoraMs() / 1000);
    if (usado == ultimoSegundo) {
        return;
    }
    ultimoSegundo = usado;
    acelerarPelotas();                   

    if (modoLibre) {                     
        segundosLibre = usado;
        emit segundoTranscurrido(usado);
        return;
    }

    int restante = tiempoLimiteS - usado;
    emit segundoTranscurrido(restante);

    const bool sinLimite = devActivo() && Config::DEV_TIEMPO_INFINITO;   
    if (restante <= 0 && !sinLimite) {
        terminarPorDerrota(RazonDerrota::TiempoAgotado);
    }
}

void MotorJuego::terminarPorVictoria()
{
    EfectosSonido::victoria();
    if (modoLibre) {
        
        detener();
        emit escenarioLibreCompletado(nivelActual);
        return;
    }
    detener();
    int usado = static_cast<int>(ahoraMs() / 1000);

    
    const DesgloseNivel d = calcularDesglose(nivelActual, puntos, usado, vidasTotales());
    puntos = d.total;
    emit puntosCambiaron(puntos);
    emit nivelGanado(nivelActual, d.total, usado, d.estrellas, d.bonoTiempo, d.bonoVidas);
}

void MotorJuego::terminarPorDerrota(RazonDerrota razon)
{
    EfectosSonido::derrota();
    detener();
    emit nivelPerdido(nivelActual, razon, bloquesRestantes, puntos);
}

<<<<<<< HEAD
// ============================================================
//  EFECTOS DE POWER-UPS
//  Los efectos se obtienen de CatalogoPowerUps; no hay un case por tipo.
//  El tiempo, la caida y los iconos los maneja GestorPowerUps.
// ============================================================
=======
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6







void MotorJuego::aplicarPowerUp(TipoPowerUp tipo)
{
<<<<<<< HEAD
    const auto &d = datosPowerUp(tipo);
    if (d.sonidoNegativo) { EfectosSonido::downgrade(); }
    else { EfectosSonido::powerUp(); }
    if (d.factorPaleta != 1.0) { actualizarTamanoPaleta(); }
    if (d.pelotasExtra > 0) { crearExtras(d.pelotasExtra); }
    if (d.bolasReserva > 0) {
        for (int i = 0; i < d.bolasReserva; ++i) { reservaBolas.apilar(++contadorBolasExtra); }
        emit vidasCambiaron(vidasTotales());
=======
    if (tipo == TipoPowerUp::PaletaChica) EfectosSonido::downgrade();
    else EfectosSonido::powerUp();
    switch (tipo) {
    case TipoPowerUp::PaletaGrande:
    case TipoPowerUp::PaletaChica:
        actualizarTamanoPaleta();
        break;
    case TipoPowerUp::Multipelota:
        crearExtras();
        break;
    case TipoPowerUp::BolaExtra:             
        reservaBolas.apilar(++contadorBolasExtra);
        emit vidasCambiaron(vidasTotales());
        break;
    case TipoPowerUp::Laser:                 
    case TipoPowerUp::PuntosDobles:          
    case TipoPowerUp::Cantidad:
        break;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }
    if (d.alActivar) { d.alActivar(*this); }
}

<<<<<<< HEAD
void MotorJuego::quitarPowerUp(TipoPowerUp tipo)
{
    const auto &d = datosPowerUp(tipo);
    if (d.alTerminar) { d.alTerminar(*this); }
    if (d.factorPaleta != 1.0) { actualizarTamanoPaleta(); }
    if (d.pelotasExtra > 0) {
        // No quitar las extras si otro power-up de multipelota sigue activo.
        for (const auto &otro : CatalogoPowerUps::todos()) {
            if (otro.pelotasExtra > 0 && powerUps->estaActivo(otro.tipo)) { return; }
        }
=======

void MotorJuego::quitarPowerUp(TipoPowerUp tipo)
{
    switch (tipo) {
    case TipoPowerUp::PaletaGrande:
    case TipoPowerUp::PaletaChica:
        actualizarTamanoPaleta();            
        break;
    case TipoPowerUp::Multipelota:
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
        liberarExtras();
    }
}

<<<<<<< HEAD
=======

>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
void MotorJuego::actualizarTamanoPaleta()
{
    double factor = 1.0;
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (powerUps->estaActivo(d.tipo)) { factor *= d.factorPaleta; }
    }
    paleta->setAncho(Config::PALETA_ANCHO * factor);
}

<<<<<<< HEAD
int MotorJuego::golpesLaserActivos() const
{
    int golpes = 0;
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (powerUps->estaActivo(d.tipo)) { golpes = qMax(golpes, d.golpesLaser); }
    }
    return golpes;
}

// Crea las pelotas extra en abanico desde la posicion de la original.
// Desde aqui en adelante su fisica la calcula el hilo secundario.
void MotorJuego::crearExtras(int cantidad)
=======


void MotorJuego::crearExtras()
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
{
    liberarExtras();

    if (cantidad >= MAX_BOLAS_HILO) {
        cantidad = MAX_BOLAS_HILO - 1;
    }
    const QRectF origen = pelota->rect();

    for (int i = 0; i < cantidad; ++i) {
        double angulo = 0.0;
        if (cantidad > 1) { angulo = -FisicasConfig::ANGULO_ABANICO + i * (2.0 * FisicasConfig::ANGULO_ABANICO / (cantidad - 1)); }
        Pelota *nueva = new Pelota(escena);
        nueva->setSkin(skinBola);            
        nueva->id = ++siguienteIdExtra;
        nueva->setVelocidadBase(pelota->getVelocidad());
        nueva->lanzar(origen.x(), origen.y(), angulo);
        nueva->siguiente = extras;           
        extras = nueva;
    }
}

void MotorJuego::liberarExtras()
{
    while (extras) {
        Pelota *siguienteNodo = extras->siguiente;
        delete extras;
        extras = siguienteNodo;
    }
}







bool MotorJuego::golpearConLaser(Bloque &b)
{
    bool destruido = false;
    for (int i = 0; i < golpesLaserActivos() && !destruido; ++i) {
        destruido = b.recibirGolpe();
    }
    return destruido;
}



void MotorJuego::dispararLaser(int fila, int columna, const QRectF &rectGolpeado, const QPointF &centroBola)
{
<<<<<<< HEAD
    // Si la pelota esta debajo del ladrillo, "atras" es hacia arriba (filas menores)
    int direccion = 1;
    if (centroBola.y() > rectGolpeado.center().y()) { direccion = -1; }
=======
    
    int direccion = (centroBola.y() > rectGolpeado.center().y()) ? -1 : 1;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

    for (int f = fila + direccion; f >= 0 && f < filas; f += direccion) {
        Bloque &objetivo = matriz[f][columna];
        if (!objetivo.estaActivo()) {
            continue;                        
        }
        if (!objetivo.esDestructible()) {
            EfectosSonido::indestructible();
            return;                          
        }

        QRectF rectObjetivo = objetivo.rect();
        EfectosSonido::laser();
        dibujarRayo(centroBola, rectObjetivo.center());

        bool destruido = golpearConLaser(objetivo);     
        if (destruido) {
            registrarDestruccion(rectObjetivo, f, columna);
        } else { EfectosSonido::golpe(); }
        return;
    }
}


void MotorJuego::dibujarRayo(const QPointF &desde, const QPointF &hasta)
{
    QGraphicsLineItem *rayo = escena->addLine(QLineF(desde, hasta));
    rayo->setPen(QPen(QColor("#ff1e1e"), 3));
    rayo->setZValue(5);

    QGraphicsScene *esc = escena;
    QTimer::singleShot(Config::LASER_VISIBLE_MS, esc, [esc, rayo]() {
        esc->removeItem(rayo);
        delete rayo;
    });
}
