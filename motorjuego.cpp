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

    // Hilo de fisicas: el trabajador vive en otro hilo y solo se comunica con senales/slots
    qRegisterMetaType<EntradaFisica>("EntradaFisica");
    qRegisterMetaType<SalidaFisica>("SalidaFisica");
    hilo = new QThread(this);
    trabajador = new TrabajadorFisicas();            // sin padre: se mueve de hilo
    trabajador->moveToThread(hilo);
    connect(hilo, &QThread::finished, trabajador, &QObject::deleteLater);
    connect(this, &MotorJuego::pedirCalculo, trabajador, &TrabajadorFisicas::calcular);
    connect(trabajador, &TrabajadorFisicas::calculado, this, &MotorJuego::aplicarCalculo);
    hilo->start();

    timer = new QTimer(this);
    timer->setTimerType(Qt::PreciseTimer);   // temporizador de alta precision
    connect(timer, &QTimer::timeout, this, &MotorJuego::actualizarFrame);
}

// Orden importante: la escena (hija de este objeto) sigue viva mientras
// se liberan ladrillos, pelota y paleta.
MotorJuego::~MotorJuego()
{
    if (timer) {
        timer->stop();
    }
    if (hilo) {                // primero se detiene el hilo (espera a que termine)
        hilo->quit();
        hilo->wait();
    }
    liberarBloques();
    liberarExtras();
    delete powerUps;           // antes que la escena: borra sus capsulas e iconos
    powerUps = nullptr;
    delete pelota;
    pelota = nullptr;
    delete paleta;
    paleta = nullptr;
}

// ============================================================
//  CONSTRUCCION DEL NIVEL
// ============================================================

// >>> REPISA DE NIVELES: el tipo de ladrillo de cada celda sale del DIBUJO del nivel
// (MAPA_NIVEL_x en configjuego.h). Aqui solo se traduce la letra a un tipo de ladrillo.
// Para un tipo nuevo de ladrillo: una letra mas en este switch (y en bloque.cpp).
TipoBloque MotorJuego::tipoParaCelda(int fila, int columna, int nivel) const
{
    switch (modoLibre ? Config::celdaLibre(rachaLibre, fila, columna)
                      : Config::celdaDeMapa(nivel, fila, columna)) {
    case 'R': return TipoBloque::Reforzado;        // 2 golpes
    case 'B': return TipoBloque::Blindado;         // 3 golpes
    case 'X': return TipoBloque::Indestructible;   // metal
    case 'G': return TipoBloque::Regenerador;
    case 'F': return TipoBloque::Reforzador;
    case 'E': return TipoBloque::Explosivo;        // 2 golpes y explota
    case 'N':
    default:  return TipoBloque::Normal;           // 1 golpe
    }
}

// Un '.' en el dibujo = esa celda no lleva ladrillo.
bool MotorJuego::celdaVacia(int fila, int columna, int nivel) const
{
    return (modoLibre ? Config::celdaLibre(rachaLibre, fila, columna)
                      : Config::celdaDeMapa(nivel, fila, columna)) == '.';
}

// Las filas moviles se marcan con '1' en MOVIL_NIVEL_x (configjuego.h).
bool MotorJuego::filaMovil(int fila, int nivel) const
{
    return modoLibre ? Config::filaMovilLibre(rachaLibre, fila)
                     : Config::filaEsMovil(nivel, fila);
}

// Arma la matriz de ladrillos del nivel pedido (punteros dobles).
void MotorJuego::crearNivel(int nivel)
{
    liberarBloques();

    Config::DatosNivel datos = modoLibre ? Config::datosLibre(rachaLibre) : Config::datosNivel(nivel);
    filas = datos.filas;
    columnas = datos.columnas;
    anchoBloque = Config::anchoBloque(columnas);
    altoBloque = datos.bloqueAlto;
    velocidadFilas = datos.velocidadFilas;
    bloquesRestantes = 0;

    // Matriz dinamica: arreglo de filas, y cada fila es un arreglo de Bloque
    matriz = new Bloque*[filas];
    for (int f = 0; f < filas; ++f) {
        matriz[f] = new Bloque[columnas];
    }

    // Una posicion y una direccion por fila (solo se usan en las filas moviles)
    desplazFilas = new double[filas];
    dirFilas = new int[filas];
    for (int f = 0; f < filas; ++f) {
        desplazFilas[f] = 0.0;
        dirFilas[f] = (f % 4 == 1) ? 1 : -1;     // filas 1, 5 salen a la derecha; 3, 7 a la izquierda
    }

    const double paso = anchoBloque + Config::BLOQUE_SEPARACION;
    for (int f = 0; f < filas; ++f) {
        for (int c = 0; c < columnas; ++c) {
            if (celdaVacia(f, c, nivel)) {
                continue;                        // la celda queda sin ladrillo (inactiva)
            }
            double x = Config::BLOQUES_INICIO_X + c * paso;
            double y = Config::BLOQUES_INICIO_Y + f * (altoBloque + Config::BLOQUE_SEPARACION);
            TipoBloque tipo = tipoParaCelda(f, c, nivel);

            if (modoLibre && tipo == TipoBloque::Normal) {
                const int azar = QRandomGenerator::global()->bounded(100);
                if (azar < Config::LIBRE_PROB_REGENERADOR) tipo = TipoBloque::Regenerador;
                else if (azar < Config::LIBRE_PROB_REGENERADOR + Config::LIBRE_PROB_REFORZADOR) tipo = TipoBloque::Reforzador;
            }
            matriz[f][c].crear(escena, x, y, tipo, anchoBloque, altoBloque);
            if (tipo != TipoBloque::Indestructible) {
                ++bloquesRestantes;
            }
        }
    }
}

// true solo si el modo desarrollador existe (Config) Y el usuario lo activo en Configuracion.
bool MotorJuego::devActivo() const
{
    return Config::DEV_MODO_DISPONIBLE && modoDev;
}

// MODO DESARROLLADOR (tecla P en la partida): gana el nivel al instante.
void MotorJuego::forzarVictoria()
{
    if (devActivo() && enJuego && !pausado) {
        terminarPorVictoria();
    }
}

// delete[] de cada fila llama al destructor de cada Bloque (que libera su objeto grafico)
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

// Mueve las filas moviles de lado a lado. Cada fila se desplaza como maximo UN
// casillero a cada lado (el hueco de sus extremos) y rebota al llegar.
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

// Aceleracion progresiva: cada ACELERACION_CADA_S segundos la pelota va mas rapido
// (hasta velocidadMaxima). Afecta a la original y a las extras del multipelota.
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

// Milisegundos de juego: el reloj real menos el tiempo que estuvo en pausa.
qint64 MotorJuego::ahoraMs() const
{
    return reloj.elapsed() - msPausados;
}

// ============================================================
//  CONTROL DE LA PARTIDA
// ============================================================

// Prepara todo desde cero: sirve para empezar, reintentar y repetir un nivel.
void MotorJuego::iniciar(int nivel, bool libre, int racha)
{
    acumularTiempoLibre();
    if (modoLibre) EfectosSonido::pausarJackpot();
    if (!libre) EfectosSonido::detenerJackpot();
    ocultarEventoLibre();
    rachaLibre = libre ? qMax(0, racha) : 0;
    Config::DatosNivel datos = libre ? Config::datosLibre(rachaLibre) : Config::datosNivel(nivel);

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
    powerUps->setPesoExtraMultipelota(datos.pesoMultipelota);

    pelota->setVelocidadBase(datos.velocidadPelota);
    liberarExtras();                         // limpia restos de la partida anterior
    reservaBolas.vaciar();
    powerUps->reiniciar();
    paleta->setAncho(Config::PALETA_ANCHO);
    crearNivel(nivel);
    reiniciarPelota();
    paleta->reiniciar();
    paleta->detener();

    // Valores iniciales para el HUD
    emit vidasCambiaron(vidasTotales());
    emit puntosCambiaron(puntos);
    emit segundoTranscurrido(modoLibre ? 0 : tiempoLimiteS);

    // El nivel queda armado pero QUIETO (sin cronometro ni movimiento): empieza cuando el
    // jugador hace clic (comenzar()). Asi no arranca de golpe.
    enJuego = true;
    reloj.start();
    pausado = true;
    esperandoInicio = true;
    inicioPausaMs = reloj.elapsed();
    timer->stop();
}

// El jugador hizo clic: se quita la espera y corre igual que al reanudar una pausa.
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

// Pausa: se detiene el timer de cuadros (nada se mueve) y se anota cuando empezo
// la pausa para descontarla del cronometro y de los power-ups al reanudar.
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

// Aplica la skin a todas las pelotas que existen ahora; las extras nuevas la toman al crearse.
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

// Reaparece sobre la posicion ACTUAL de la paleta y sale hacia arriba.
void MotorJuego::relanzarDesdePaleta()
{
    const QRectF rectPaleta = paleta->rect();
    const double x = rectPaleta.center().x() - Config::PELOTA_DIAMETRO / 2.0;
    const double y = rectPaleta.top() - (Config::PELOTA_DIAMETRO +
                                        Config::PELOTA_DIAMETRO_VISUAL) / 2.0 - 1.0;
    pelota->reiniciar(x, y);
}

// Los eventos usan tiempo acumulado de la sesion, no el reloj de cada ronda.
void MotorJuego::acumularTiempoLibre()
{
    if (modoLibre && enJuego && reloj.isValid()) {
        const qint64 finReloj = pausado ? inicioPausaMs : reloj.elapsed();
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
    // Una capsula de cada tipo por oleada, en carriles y orden aleatorios.
    // Se utiliza la lista enlazada existente; no se activan efectos sin atraparlos.
    int tipos[CANTIDAD_POWERUPS];
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) tipos[i] = i;
    for (int i = CANTIDAD_POWERUPS - 1; i > 0; --i) {
        const int j = azar->bounded(i + 1);
        const int aux = tipos[i]; tipos[i] = tipos[j]; tipos[j] = aux;
    }
    const double carril = (Config::CAMPO_X_MAX - Config::CAMPO_X_MIN) / CANTIDAD_POWERUPS;
    const double margen = Config::POWERUP_ANCHO / 2.0;
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        const double x = Config::CAMPO_X_MIN + i * carril + margen
                         + azar->generateDouble() * (carril - 2 * margen);
        powerUps->soltar(static_cast<TipoPowerUp>(tipos[i]), x, Config::POWERUP_ALTO / 2.0);
    }
}

// Un cuadro del juego: mover paleta, power-ups y pelotas, revisar choques y tiempo.
void MotorJuego::actualizarRegeneradores()
{
    if (!matriz) return;
    const qint64 tiempo = ahoraMs();
    for (int f = 0; f < filas; ++f)
        for (int c = 0; c < columnas; ++c)
            matriz[f][c].regenerar(tiempo);
}

void MotorJuego::reforzarVecinos(int fila, int columna)
{
    const int radio = Config::REFORZADOR_RADIO;
    for (int f = qMax(0, fila-radio); f <= qMin(filas-1, fila+radio); ++f)
        for (int c = qMax(0, columna-radio); c <= qMin(columnas-1, columna+radio); ++c)
            if (f != fila || c != columna) matriz[f][c].reforzar();
}

void MotorJuego::actualizarFrame()
{
    if (!enJuego) {
        return;
    }

    paleta->actualizar();
    moverFilasMoviles();                 // nivel 3: filas de ladrillos que se desplazan
    actualizarEventosLibre();
    actualizarRegeneradores();
    powerUps->actualizar(paleta->rect(), ahoraMs());

    // Pelota original (hilo principal): si cae, se pierde una vida
    pelota->mover();
    bool rebotoPared = false;
    const bool cayo = pelota->rebotarParedes(&rebotoPared);
    if (rebotoPared && !cayo) EfectosSonido::rebote();
    if (cayo) {      // la pelota cayo por abajo
        // Multipelota: si quedan extras, una pasa a ser la original y no se pierde vida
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

    pedirCalculoExtras();                // las extras las calcula el hilo secundario

    revisarTiempo();
}

// ---------------- Multipelota: comunicacion con el hilo de fisicas ----------------

// Cuando cae la original y aun quedan extras, la original "salta" a una de ellas:
// toma su posicion y velocidad y esa extra se elimina. Asi la ultima pelota que
// queda siempre cuenta como la original y no importa cual era cual.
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

// Muros laterales (coinciden con CAMPO_X_MIN/MAX): cierran los costados de la grilla.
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

// Arma una "foto" del juego (pelotas extra, paleta y ladrillos) y se la manda al hilo.
// Si el hilo aun no respondio el pedido anterior, no se manda otro.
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
            entrada.bloque[k] = b.estaActivo() ? b.rect() : QRectF();
            ++k;
        }
    }
    entrada.numBloques = k;

    esperandoCalculo = true;
    emit pedirCalculo(entrada);          // cruza al hilo secundario (conexion en cola)
}

// Llega del hilo secundario, pero este slot SI corre en el hilo principal:
// aqui es el unico lugar donde se mueven los objetos graficos de las extras.
void MotorJuego::aplicarCalculo(SalidaFisica resultado)
{
    esperandoCalculo = false;
    if (!enJuego || pausado) {
        return;                          // en pausa el resultado atrasado se descarta
    }

    for (int i = 0; i < resultado.numBolas; ++i) {
        Pelota *bola = buscarExtra(resultado.bolas[i].id);
        if (!bola) {
            continue;                    // ya no existe (se acabo el efecto mientras se calculaba)
        }
        if (resultado.cayo[i]) {         // las extras al caer solo desaparecen (no quitan vida)
            quitarExtra(bola);
            continue;
        }

        if (resultado.reboto[i]) EfectosSonido::rebote();
        bola->aplicarDatos(resultado.bolas[i]);
        // Si la pelota acelero mientras el hilo calculaba, el resultado trae la velocidad vieja
        if (qAbs(bola->getVelocidad() - velocidadActual) > 0.01 && aceleracion > 1.0) {
            bola->setVelocidad(velocidadActual);
        }

        int indice = resultado.bloqueGolpeado[i];
        if (indice >= 0 && columnas > 0 && matriz) {
            aplicarGolpe(indice / columnas, indice % columnas, bola->rect().center());
            if (!enJuego) {
                return;                  // se gano el nivel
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

// Saca una pelota de la lista enlazada y libera SOLO esa.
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

// ============================================================
//  REGLAS DEL JUEGO (cada una en su funcion)
// ============================================================

// Revisa la pelota ORIGINAL contra cada ladrillo activo. Un ladrillo por cuadro.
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

// Lo que pasa cuando UNA pelota (original o extra) golpea el ladrillo [fila][columna].
void MotorJuego::aplicarGolpe(int fila, int columna, const QPointF &centroBola)
{
    if (fila < 0 || fila >= filas || columna < 0 || columna >= columnas) {
        return;
    }
    Bloque &b = matriz[fila][columna];
    if (!b.estaActivo()) {
        return;                              // otra pelota ya lo destruyo
    }

    if (!b.esDestructible()) { EfectosSonido::indestructible(); return; }
    QRectF rectGolpeado = b.rect();          // se guarda ANTES: al destruirse ya no tiene rect
    const bool laser = powerUps->estaActivo(TipoPowerUp::Laser);
    const bool eraReforzado = b.esDestructible() && b.getTipo() != TipoBloque::Normal;

    if (b.getTipo() == TipoBloque::Reforzador) reforzarVecinos(fila, columna);

    // Con laser el golpe es mas fuerte (ver golpearConLaser); sin laser es un golpe normal.
    bool destruido = laser ? golpearConLaser(b) : b.recibirGolpe();   // true = el ladrillo se destruyo
    if (destruido) {
        registrarDestruccion(rectGolpeado, fila, columna);
        if (!enJuego) {
            return;                          // se gano el nivel
        }
    }

    else { EfectosSonido::golpe(); }

    // Power-up laser (pasivo): si el ladrillo golpeado era NORMAL, el rayo lo atraviesa y golpea al de atras.
    // Un reforzado o blindado detiene el rayo: gasta su fuerza en ese ladrillo y no toca al de atras.
    if (b.esDestructible() && laser && !eraReforzado) {
        dispararLaser(fila, columna, rectGolpeado, centroBola);
    }
}

// Todo lo que pasa cuando un ladrillo se destruye (por pelota o por laser).
void MotorJuego::registrarDestruccion(const QRectF &rectBloque, int fila, int columna)
{
    EfectosSonido::destruccion();
    --bloquesRestantes;
    sumarPuntos(Config::PUNTOS_POR_BLOQUE);
    powerUps->intentarSoltar(rectBloque, ahoraMs());        // a veces suelta un power-up
    emit bloqueDestruido();

    // El tipo se conserva en la celda aunque el ladrillo ya se haya destruido.
    if (matriz[fila][columna].getTipo() == TipoBloque::Explosivo) {
        explotar(fila, columna, rectBloque);
    }
    if (bloquesRestantes == 0 && enJuego) {                 // enJuego: una explosion en cadena ya pudo ganar el nivel
        terminarPorVictoria();
    }
}

// >>> REPISA DEL EXPLOSIVO: al romperse, le da Config::EXPLOSION_GOLPES golpe(s) de dano a cada
// ladrillo destructible pegado a el (alcance Config::EXPLOSION_RADIO celdas). Con 2 golpes (valor actual):
// normales, reforzados y explosivos se rompen; los blindados (morados, 3) quedan con 1 golpe y cambian
// de color. A los indestructibles no les pasa nada. Si un vecino explosivo llega a romperse, estalla
// tambien (reaccion en cadena, por recursion).
void MotorJuego::explotar(int fila, int columna, const QRectF &rectBloque)
{
    EfectosSonido::explosion();
    dibujarExplosion(rectBloque.center());

    const int radio = Config::EXPLOSION_RADIO;
    for (int f = fila - radio; f <= fila + radio; ++f) {
        for (int c = columna - radio; c <= columna + radio; ++c) {
            if ((f == fila && c == columna) || f < 0 || f >= filas || c < 0 || c >= columnas) {
                continue;
            }
            Bloque &vecino = matriz[f][c];
            if (!vecino.estaActivo() || !vecino.esDestructible()) {
                continue;
            }
            QRectF rectVecino = vecino.rect();               // se guarda ANTES de golpearlo
            bool destruido = false;
            for (int i = 0; i < Config::EXPLOSION_GOLPES && !destruido; ++i) {
                destruido = vecino.recibirGolpe();           // si se rompe, libera SOLO ese ladrillo
            }
            if (destruido) {
                registrarDestruccion(rectVecino, f, c);
                if (!enJuego) {
                    return;                                  // la cadena gano el nivel
                }
            } else { EfectosSonido::golpe(); }
        }
    }
}

// Destello naranja que desaparece solo (igual que el rayo del laser).
void MotorJuego::dibujarExplosion(const QPointF &centro)
{
    const double radio = (anchoBloque + Config::BLOQUE_SEPARACION) * (Config::EXPLOSION_RADIO + 0.5);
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

// Vidas que ve el jugador = vidas normales + bolas guardadas en la pila.
int MotorJuego::vidasTotales() const
{
    return vidas + reservaBolas.tamano();
}

void MotorJuego::sumarPuntos(int cantidad)
{
    if (powerUps->estaActivo(TipoPowerUp::PuntosDobles)) {
        cantidad *= Config::MULTIPLICADOR_PUNTOS;    // power-up de puntos dobles
    }
    puntos += cantidad;
    emit puntosCambiaron(puntos);
}

// Pierde una pelota: primero se usa la ultima bola guardada en la PILA (si hay);
// si no hay, se resta una vida. Sin vidas se pierde la partida.
void MotorJuego::perderVida()
{
    int bolaGuardada = 0;
    if (modoLibre || (devActivo() && Config::DEV_VIDAS_INFINITAS)) {
        // MODO LIBRE / DESARROLLADOR: la pelota vuelve a empezar y no se gasta nada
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
    EfectosSonido::downgrade(); // pelota perdida, pero la partida sigue
    powerUps->terminar(TipoPowerUp::Multipelota);   // las extras se van con la original
    // Tras perder una vida la pelota vuelve a la velocidad inicial del nivel
    velocidadActual = velocidadInicial;
    pelota->setVelocidadBase(velocidadActual);
    ultimaAceleracionS = static_cast<int>(ahoraMs() / 1000);
    relanzarDesdePaleta();
}

// Cuenta el tiempo real. Avisa una vez por segundo y pierde si llega a cero.
void MotorJuego::revisarTiempo()
{
    int usado = static_cast<int>(ahoraMs() / 1000);
    if (usado == ultimoSegundo) {
        return;
    }
    ultimoSegundo = usado;
    acelerarPelotas();                   // solo hace algo en niveles con aceleracion

    if (modoLibre) {                     // sin limite: el reloj cuenta hacia arriba
        segundosLibre = usado;
        emit segundoTranscurrido(usado);
        return;
    }

    int restante = tiempoLimiteS - usado;
    emit segundoTranscurrido(restante);

    const bool sinLimite = devActivo() && Config::DEV_TIEMPO_INFINITO;   // modo desarrollador
    if (restante <= 0 && !sinLimite) {
        terminarPorDerrota(RazonDerrota::TiempoAgotado);
    }
}

void MotorJuego::terminarPorVictoria()
{
    EfectosSonido::victoria();
    if (modoLibre) {
        // Modo libre: no hay pantalla de victoria ni puntaje final; main carga el siguiente escenario.
        detener();
        emit escenarioLibreCompletado(nivelActual);
        return;
    }
    detener();
    int usado = static_cast<int>(ahoraMs() / 1000);

    // Puntaje final = ladrillos + bono por tiempo sobrante + bono por vidas restantes (ver resultado.h)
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

// ============================================================
//  EFECTOS DE POWER-UPS
//  >>> REPISA DE POWER-UPS: un "case" por tipo en cada funcion.
//  El tiempo, la caida y los iconos los maneja GestorPowerUps.
// ============================================================

// (2/3) Que pasa cuando el power-up SE ACTIVA
void MotorJuego::aplicarPowerUp(TipoPowerUp tipo)
{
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
    case TipoPowerUp::BolaExtra:             // instantaneo: se apila una bola en el inventario
        reservaBolas.apilar(++contadorBolasExtra);
        emit vidasCambiaron(vidasTotales());
        break;
    case TipoPowerUp::Laser:                 // pasivo: aplicarGolpe() consulta si esta activo
    case TipoPowerUp::PuntosDobles:          // pasivo: sumarPuntos() consulta si esta activo
    case TipoPowerUp::Cantidad:
        break;
    }
}

// (3/3) Que pasa cuando se ACABA el tiempo (solo power-ups con duracion)
void MotorJuego::quitarPowerUp(TipoPowerUp tipo)
{
    switch (tipo) {
    case TipoPowerUp::PaletaGrande:
    case TipoPowerUp::PaletaChica:
        actualizarTamanoPaleta();            // recalcula con lo que siga activo
        break;
    case TipoPowerUp::Multipelota:
        liberarExtras();
        break;
    case TipoPowerUp::Laser:
    case TipoPowerUp::PuntosDobles:
    case TipoPowerUp::BolaExtra:
    case TipoPowerUp::Cantidad:
        break;
    }
}

// Ancho = base x (2 si hay grande) x (0.5 si hay chica). Si estan las dos, se compensan.
void MotorJuego::actualizarTamanoPaleta()
{
    double factor = 1.0;
    if (powerUps->estaActivo(TipoPowerUp::PaletaGrande)) {
        factor *= Config::PALETA_FACTOR_GRANDE;
    }
    if (powerUps->estaActivo(TipoPowerUp::PaletaChica)) {
        factor *= Config::PALETA_FACTOR_CHICA;
    }
    paleta->setAncho(Config::PALETA_ANCHO * factor);
}

// Crea las pelotas extra en abanico desde la posicion de la original.
// Desde aqui en adelante su fisica la calcula el hilo secundario.
void MotorJuego::crearExtras()
{
    liberarExtras();

    int cantidad = Config::MULTIPELOTA_EXTRAS;
    if (cantidad > MAX_BOLAS_HILO) {
        cantidad = MAX_BOLAS_HILO;
    }
    const QRectF origen = pelota->rect();

    for (int i = 0; i < cantidad; ++i) {
        double angulo = (cantidad == 1) ? 0.0 : -45.0 + i * (90.0 / (cantidad - 1));
        Pelota *nueva = new Pelota(escena);
        nueva->setSkin(skinBola);            // las extras llevan la misma skin que la original
        nueva->id = ++siguienteIdExtra;
        nueva->setVelocidadBase(pelota->getVelocidad());
        nueva->lanzar(origen.x(), origen.y(), angulo);
        nueva->siguiente = extras;           // se agrega al inicio de la lista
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

// >>> REPISA DEL LASER: un impacto de laser = Config::LASER_GOLPES golpes seguidos (2 por defecto).
//   Normal (1 de durabilidad)    -> se rompe
//   Reforzado (2 de durabilidad) -> se rompe
//   Blindado (3 de durabilidad)  -> le quita 2 y queda con 1
//   Indestructible               -> no le pasa nada
// Devuelve true si el ladrillo se destruyo.
bool MotorJuego::golpearConLaser(Bloque &b)
{
    bool destruido = false;
    for (int i = 0; i < Config::LASER_GOLPES && !destruido; ++i) {
        destruido = b.recibirGolpe();
    }
    return destruido;
}

// Laser: busca el primer ladrillo "detras" del golpeado, en su misma columna,
// saltando huecos. Un metalico indestructible absorbe el rayo.
void MotorJuego::dispararLaser(int fila, int columna, const QRectF &rectGolpeado, const QPointF &centroBola)
{
    // Si la pelota esta debajo del ladrillo, "atras" es hacia arriba (filas menores)
    int direccion = (centroBola.y() > rectGolpeado.center().y()) ? -1 : 1;

    for (int f = fila + direccion; f >= 0 && f < filas; f += direccion) {
        Bloque &objetivo = matriz[f][columna];
        if (!objetivo.estaActivo()) {
            continue;                        // hueco: el rayo sigue
        }
        if (!objetivo.esDestructible()) {
            EfectosSonido::indestructible();
            return;                          // metal: se detiene aqui
        }

        QRectF rectObjetivo = objetivo.rect();
        EfectosSonido::laser();
        dibujarRayo(centroBola, rectObjetivo.center());

        bool destruido = golpearConLaser(objetivo);     // mismas reglas que el ladrillo golpeado
        if (destruido) {
            registrarDestruccion(rectObjetivo, f, columna);
        } else { EfectosSonido::golpe(); }
        return;
    }
}

// Linea roja que desaparece sola a los pocos milisegundos.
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
