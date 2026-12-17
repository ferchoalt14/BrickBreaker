#include "powerup.h"
#include <QBrush>
#include <QFont>
#include <QGraphicsPixmapItem>
#include <QPen>
#include <QPixmap>
#include <QRandomGenerator>
#include <QtMath>



static QGraphicsPixmapItem *crearImagen(const QString &ruta, QGraphicsItem *padre,
                                        double cajaX, double cajaY, double cajaW, double cajaH)
{
    if (ruta.isEmpty()) {
        return nullptr;
    }
    QPixmap original(ruta);
    if (original.isNull()) {
        return nullptr;
    }
    
    QPixmap grande = original.scaled(QSize(static_cast<int>(cajaW * 2), static_cast<int>(cajaH * 2)),
                                     Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QGraphicsPixmapItem *imagen = new QGraphicsPixmapItem(grande, padre);
    imagen->setTransformationMode(Qt::SmoothTransformation);
    imagen->setScale(0.5);
    double w = grande.width() / 2.0;
    double h = grande.height() / 2.0;
    imagen->setPos(cajaX + (cajaW - w) / 2.0, cajaY + (cajaH - h) / 2.0);
    return imagen;
}





PowerUp::PowerUp(QGraphicsScene *nuevaEscena, TipoPowerUp nuevoTipo, double centroX, double centroY)
    : escena(nuevaEscena), item(nullptr), tipo(nuevoTipo), siguiente(nullptr)
{
    DatosPowerUp datos = datosPowerUp(tipo);
    const double w = Config::POWERUP_ANCHO;
    const double h = Config::POWERUP_ALTO;

    item = escena->addRect(0, 0, w, h);
    item->setPos(centroX - w / 2.0, centroY - h / 2.0);
    item->setBrush(Qt::NoBrush);           
    item->setPen(Qt::NoPen);
    item->setZValue(4);

    
    
    if (!crearImagen(datos.icono, item, 0, 0, w, h)) {
        QGraphicsSimpleTextItem *letra = new QGraphicsSimpleTextItem(datos.letra, item);
        QFont fuente = letra->font();
        fuente.setBold(true);
        fuente.setPointSize(9);
        letra->setFont(fuente);
        letra->setBrush(QBrush(datos.color));
        QRectF caja = letra->boundingRect();
        letra->setPos((w - caja.width()) / 2.0, (h - caja.height()) / 2.0);
    }
}

PowerUp::~PowerUp()
{
    if (item) {
        escena->removeItem(item);
        delete item;
        item = nullptr;
    }
}

void PowerUp::mover()
{
    item->setY(item->y() + datosPowerUp(tipo).velocidadCaida);
}

bool PowerUp::cayoAbajo() const
{
    return item->y() >= Config::ESCENA_ALTO;
}

QRectF PowerUp::rect() const
{
    return QRectF(item->x(), item->y(), Config::POWERUP_ANCHO, Config::POWERUP_ALTO);
}

<<<<<<< HEAD
// Sorteo con pesos: un tipo con peso 3 cae el triple que uno con peso 1.
TipoPowerUp PowerUp::tipoAleatorio(int nivel, bool libre, int racha, int pesoExtraMultipelota)
=======

TipoPowerUp PowerUp::tipoAleatorio(int pesoExtraMultipelota)
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
{
    int pesos[CANTIDAD_POWERUPS] = {};
    int total = 0;
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (!CatalogoPowerUps::disponible(d, nivel, libre, racha) || d.peso <= 0) { continue; }
        int peso = d.peso;
        if (d.bonusMultipelota) { peso += pesoExtraMultipelota; }
        peso = qMax(0, peso);
        pesos[static_cast<int>(d.tipo)] = peso;
        total += peso;
    }
    if (total <= 0) { return TipoPowerUp::Cantidad; }
    int sorteo = QRandomGenerator::global()->bounded(total);
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        sorteo -= pesos[i];
        if (sorteo < 0) { return static_cast<TipoPowerUp>(i); }
    }
    return TipoPowerUp::Cantidad;
}





GestorPowerUps::GestorPowerUps(QGraphicsScene *nuevaEscena, QObject *padre)
    : QObject(padre), escena(nuevaEscena), caida(nullptr),
      ultimoSoltarMs(-1000000), pesoExtraMultipelota(0), mensajeItem(nullptr), mensajeFinMs(0)
{
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        efectos[i] = Efecto{ 0, 0, 0, false, nullptr, nullptr };
    }
}


GestorPowerUps::~GestorPowerUps()
{
    liberarCaida();
    quitarMensaje();
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        quitarIcono(i);
    }
    
}

void GestorPowerUps::liberarCaida()
{
    while (caida) {
        PowerUp *siguienteNodo = caida->siguiente;
        delete caida;
        caida = siguienteNodo;
    }
}

void GestorPowerUps::soltar(TipoPowerUp tipo, double centroX, double centroY)
{
    if (tipo == TipoPowerUp::Cantidad || !CatalogoPowerUps::disponible(datosPowerUp(tipo), nivelActual, modoLibre, rachaLibre)) { return; }
    PowerUp *nuevo = new PowerUp(escena, tipo, centroX, centroY);
    nuevo->siguiente = caida;          
    caida = nuevo;
}


void GestorPowerUps::intentarSoltar(const QRectF &bloqueRoto, qint64 ahoraMs)
{
    if (ahoraMs - ultimoSoltarMs < Config::POWERUP_ENFRIAMIENTO_MS) {
        return;
    }
    if (QRandomGenerator::global()->generateDouble() < Config::POWERUP_PROBABILIDAD) {
        TipoPowerUp tipo = PowerUp::tipoAleatorio(nivelActual, modoLibre, rachaLibre, pesoExtraMultipelota);
        if (tipo == TipoPowerUp::Cantidad) { return; }
        soltar(tipo, bloqueRoto.center().x(), bloqueRoto.center().y());
        ultimoSoltarMs = ahoraMs;
    }
}


void GestorPowerUps::actualizar(const QRectF &paleta, qint64 ahoraMs)
{
    
    PowerUp *anterior = nullptr;
    PowerUp *actual = caida;
    while (actual) {
        PowerUp *siguienteNodo = actual->siguiente;
        actual->mover();

        bool atrapada = actual->rect().intersects(paleta);
        if (atrapada || actual->cayoAbajo()) {
            TipoPowerUp tipo = actual->getTipo();
            if (anterior) {
                anterior->siguiente = siguienteNodo;
            } else {
                caida = siguienteNodo;
            }
            delete actual;             
            if (atrapada) {
                activar(tipo, ahoraMs);
            }
        } else {
            anterior = actual;
        }
        actual = siguienteNodo;
    }

<<<<<<< HEAD
    // Con duraciones diferentes, un efecto posterior puede vencer antes.
    // Conservamos la cola enlazada y revisamos cada entrada una vez por cuadro.
    const int pendientes = cola.tamano();
    for (int k = 0; k < pendientes; ++k) {
        EntradaEfecto entrada;
        if (!cola.desencolar(entrada)) { break; }
        if (entrada.finMs > ahoraMs) {
            cola.encolar(entrada);
            continue;
=======
    
    EntradaEfecto frente;
    while (cola.verFrente(frente) && frente.finMs <= ahoraMs) {
        cola.desencolar(frente);
        int i = static_cast<int>(frente.tipo);
        --efectos[i].cantidad;
        if (efectos[i].cantidad <= 0) {
            finalizarEfecto(i);        
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
        }
        int i = static_cast<int>(entrada.tipo);
        --efectos[i].cantidad;
        if (efectos[i].cantidad <= 0) { finalizarEfecto(i); }
    }

    
    if (mensajeItem && ahoraMs >= mensajeFinMs) {
        quitarMensaje();
    }

    
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        Efecto &e = efectos[i];
        if (e.cantidad <= 0 || !e.texto) {
            continue;
        }
        qint64 restanteMs = e.ultimoFinMs - ahoraMs;
        int segundos = static_cast<int>((restanteMs + 999) / 1000);   
        if (segundos < 0) {
            segundos = 0;
        }
        if (segundos != e.segundosMostrados) {
            e.segundosMostrados = segundos;
            if (e.conImagen) {
                e.texto->setText(QString("%1s").arg(segundos));
            } else {
                e.texto->setText(QString("%1 %2s").arg(datosPowerUp(static_cast<TipoPowerUp>(i)).letra).arg(segundos));
            }
        }
    }
}



void GestorPowerUps::activar(TipoPowerUp tipo, qint64 ahoraMs)
{
    DatosPowerUp datos = datosPowerUp(tipo);
    mostrarMensaje(tipo, ahoraMs);

    if (datos.duracionS <= 0) {            
        emit efectoActivado(tipo);
        return;
    }

    int i = static_cast<int>(tipo);
    Efecto &e = efectos[i];
    bool yaEstaba = e.cantidad > 0;

    qint64 fin = ahoraMs + static_cast<qint64>(datos.duracionS) * 1000;
    cola.encolar(EntradaEfecto{ tipo, fin });
    ++e.cantidad;                          
    e.ultimoFinMs = fin;
    e.segundosMostrados = -1;              

    if (!yaEstaba) {
        crearIcono(i);
        acomodarIconos();
    }
    
    
    emit efectoActivado(tipo);
}

void GestorPowerUps::finalizarEfecto(int indice)
{
    efectos[indice].cantidad = 0;          
    quitarIcono(indice);
    acomodarIconos();
    emit efectoTerminado(static_cast<TipoPowerUp>(indice));
}



void GestorPowerUps::terminar(TipoPowerUp tipo)
{
    int i = static_cast<int>(tipo);
    if (efectos[i].cantidad <= 0) {
        return;
    }
    int total = cola.tamano();
    for (int k = 0; k < total; ++k) {
        EntradaEfecto e;
        cola.desencolar(e);
        if (e.tipo != tipo) {
            cola.encolar(e);
        }
    }
    finalizarEfecto(i);
}

void GestorPowerUps::reiniciar()
{
    liberarCaida();
    quitarMensaje();
    ultimoSoltarMs = -1000000;
    cola.vaciar();
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        efectos[i].cantidad = 0;
        quitarIcono(i);
    }
}



void GestorPowerUps::crearIcono(int indice)
{
    Efecto &e = efectos[indice];
    DatosPowerUp datos = datosPowerUp(static_cast<TipoPowerUp>(indice));

    
    e.icono = escena->addRect(0, 0, Config::ICONO_ANCHO, Config::ICONO_ALTO);
    e.icono->setBrush(Qt::NoBrush);
    e.icono->setPen(Qt::NoPen);
    e.icono->setZValue(10);

    e.conImagen = (crearImagen(datos.icono, e.icono, 0, 0, 42, Config::ICONO_ALTO) != nullptr);

    e.texto = new QGraphicsSimpleTextItem(datos.letra, e.icono);
    QFont fuente = e.texto->font();
    fuente.setBold(true);
    fuente.setPointSize(10);
    e.texto->setFont(fuente);
    e.texto->setBrush(QBrush(QColor("#ffffff")));
    if (e.conImagen) {
        e.texto->setPos(45, 2);
    } else {
        e.texto->setPos(0, 2);
    }
}

void GestorPowerUps::quitarIcono(int indice)
{
    Efecto &e = efectos[indice];
    if (e.icono) {
        escena->removeItem(e.icono);
        delete e.icono;                    
        e.icono = nullptr;
        e.texto = nullptr;
        e.conImagen = false;
    }
}


void GestorPowerUps::acomodarIconos()
{
    double x = Config::ICONO_BORDE_DERECHO;
    for (int i = 0; i < CANTIDAD_POWERUPS; ++i) {
        if (!efectos[i].icono) {
            continue;
        }
        x -= Config::ICONO_ANCHO;
        efectos[i].icono->setPos(x, Config::ICONO_Y);
        x -= Config::ICONO_SEPARACION;
    }
}




void GestorPowerUps::mostrarMensaje(TipoPowerUp tipo, qint64 ahoraMs)
{
    quitarMensaje();
    DatosPowerUp datos = datosPowerUp(tipo);

    QGraphicsSimpleTextItem *texto = new QGraphicsSimpleTextItem(datos.mensaje);
    QFont fuente = texto->font();
    fuente.setBold(true);
    fuente.setPointSize(12);
    texto->setFont(fuente);
    texto->setBrush(QBrush(datos.color));
    QRectF caja = texto->boundingRect();

    mensajeItem = escena->addRect(0, 0, caja.width() + 16, caja.height() + 6);
    mensajeItem->setBrush(QBrush(QColor(0, 0, 0, 170)));
    mensajeItem->setPen(QPen(datos.color, 1));
    mensajeItem->setPos(Config::MENSAJE_X, Config::MENSAJE_Y);
    mensajeItem->setZValue(11);

    texto->setParentItem(mensajeItem);     
    texto->setPos(8, 3);
    mensajeFinMs = ahoraMs + Config::MENSAJE_MS;
}

void GestorPowerUps::quitarMensaje()
{
    if (mensajeItem) {
        escena->removeItem(mensajeItem);
        delete mensajeItem;
        mensajeItem = nullptr;
    }
}
