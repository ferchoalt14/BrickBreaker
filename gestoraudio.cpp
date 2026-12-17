#include "gestoraudio.h"
#include "ajustessonido.h"
#include "configjuego.h"
#include <QAudioDevice>
#include <QAudioOutput>
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QMediaDevices>
#include <QMediaPlayer>
#include <QUrl>

namespace {
    
    void infoAudio(const QString &texto)
    {
        if (Config::AUDIO_DEPURAR) {
            qInfo().noquote() << "[Audio]" << texto;
        }
    }

    
    void avisoAudio(const QString &texto)
    {
        qWarning().noquote() << "[Audio]" << texto;
    }
}







ReproductorMusica::DatosLista ReproductorMusica::pistasDeLista(ListaMusica lista)
{
    switch (lista) {
    case ListaMusica::Menu:
        return { 2, { Pista::TheRain, Pista::UniqueByDesign } };
    case ListaMusica::Niveles1a3:
        return { 1, { Pista::FightAgainstTime } };
    case ListaMusica::Nivel4:
        return { 1, { Pista::AnotherParadox } };
    case ListaMusica::Libre:
        return { 1, { Pista::TrippingOnLove } };
    case ListaMusica::Creditos:
        return { 1, { Pista::IReallyWantToStayAtYourHouse } };
    case ListaMusica::Nivel6:
        return { 2, { Pista::AnotherParadox, Pista::FightAgainstTime } };
    case ListaMusica::Ninguna:
        break;
    }
    return { 0, { Pista::TheRain } };
}



QStringList ReproductorMusica::carpetasDeSonidos()
{
    const QString exe = QCoreApplication::applicationDirPath();
    QStringList carpetas;
    carpetas << exe + "/sounds"                         
             << exe + "/../sounds"
             << QDir::currentPath() + "/sounds";        
#ifdef RUTA_SONIDOS_FUENTE
    carpetas << QString::fromUtf8(RUTA_SONIDOS_FUENTE); 
#endif
    return carpetas;
}


QString ReproductorMusica::rutaDePista(Pista pista)
{
    QString archivo;
    switch (pista) {
    case Pista::AnotherParadox:               archivo = "Another Paradox.mp3"; break;
    case Pista::FightAgainstTime:             archivo = "Fight Against Time.mp3"; break;
    case Pista::IReallyWantToStayAtYourHouse: archivo = "I Really Want to Stay at Your House.mp3"; break;
    case Pista::TheRain:                      archivo = "The Rain.mp3"; break;
    case Pista::TrippingOnLove:              archivo = "tripping on love.mp3"; break;
    case Pista::UniqueByDesign:               archivo = "Unique by Design.mp3"; break;
    }

    const QStringList carpetas = carpetasDeSonidos();
    for (const QString &carpeta : carpetas) {
        const QString ruta = QDir::cleanPath(carpeta + "/" + archivo);
        if (QFileInfo::exists(ruta)) {
            return ruta;
        }
    }
    const QString recurso = ":/sounds/" + archivo;
    if (QFile::exists(recurso)) return recurso;
    avisoAudio("No encuentro \"" + archivo + "\". Busque en: " + carpetas.join("  |  "));
    return QString();
}


void ReproductorMusica::iniciar()
{
    reproductor = new QMediaPlayer(this);
    salida = new QAudioOutput(this);
    salida->setDevice(QMediaDevices::defaultAudioOutput());
    auto *dispositivos = new QMediaDevices(this);
    connect(dispositivos, &QMediaDevices::audioOutputsChanged, this, [this]() {
        salida->setDevice(QMediaDevices::defaultAudioOutput());
        infoAudio("Salida actualizada: " + salida->device().description());
    });
    reproductor->setAudioOutput(salida);
    salida->setVolume(volumenActual);
    salida->setMuted(silenciadoActual);
    connect(reproductor, &QMediaPlayer::mediaStatusChanged, this,
            [this](QMediaPlayer::MediaStatus estado) { alCambiarEstado(static_cast<int>(estado)); });
    connect(reproductor, &QMediaPlayer::errorOccurred, this,
            [](QMediaPlayer::Error, const QString &texto) { avisoAudio("Error del reproductor: " + texto); });

    if (salida->device().isNull()) {
        avisoAudio("Windows no tiene un dispositivo de salida de audio por defecto (bocinas/audifonos).");
    } else {
        infoAudio("Dispositivo de salida: " + salida->device().description());
    }
}

void ReproductorMusica::reproducirLista(int lista)
{
    const ListaMusica nueva = static_cast<ListaMusica>(lista);
    if (reproductor == nullptr || nueva == ListaMusica::Ninguna) {
        return;
    }
    if (nueva == listaActual) {                  
        if (habilitado && reproductor->playbackState() != QMediaPlayer::PlayingState) {
            reproductor->play();
        }
        return;
    }
    listaActual = nueva;
    indice = 0;
    cargarYReproducir();
}

void ReproductorMusica::cargarYReproducir()
{
    const DatosLista datos = pistasDeLista(listaActual);
    if (datos.cantidad <= 0) {
        return;
    }
    const QString ruta = rutaDePista(datos.pistas[indice]);
    if (ruta.isEmpty()) {
        return;                                  
    }
    QString aviso = "Cargando " + ruta;
    if (!habilitado) { aviso += "  (audio deshabilitado: no va a sonar)"; }
    infoAudio(aviso);

<<<<<<< HEAD
    // Una sola cancion: se repite sola. Varias: al terminar, alCambiarEstado() pone la siguiente.
    if (datos.cantidad == 1) {
        reproductor->setLoops(QMediaPlayer::Infinite);
    } else {
        reproductor->setLoops(1);
    }
    if (ruta.startsWith(":/")) {
        reproductor->setSource(QUrl("qrc" + ruta));
    } else {
        reproductor->setSource(QUrl::fromLocalFile(ruta));
    }
=======
    
    reproductor->setLoops(datos.cantidad == 1 ? QMediaPlayer::Infinite : 1);
    reproductor->setSource(ruta.startsWith(":/") ? QUrl("qrc" + ruta) : QUrl::fromLocalFile(ruta));
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    if (habilitado) {
        reproductor->play();
    }
}


void ReproductorMusica::alCambiarEstado(int estado)
{
    const QMediaPlayer::MediaStatus estadoMedia = static_cast<QMediaPlayer::MediaStatus>(estado);
    if (estadoMedia == QMediaPlayer::InvalidMedia) {
        avisoAudio("Qt no pudo abrir/decodificar este archivo: " + reproductor->source().toString());
        return;
    }
    if (estadoMedia != QMediaPlayer::EndOfMedia) {
        return;
    }
    const DatosLista datos = pistasDeLista(listaActual);
    if (datos.cantidad > 1) {
        indice = (indice + 1) % datos.cantidad;
        cargarYReproducir();
    }
}

void ReproductorMusica::detener()
{
    if (reproductor) {
        reproductor->stop();
    }
    listaActual = ListaMusica::Ninguna;          
}

void ReproductorMusica::pausar()
{
    if (reproductor) {
        reproductor->pause();
    }
}

void ReproductorMusica::reanudar()
{
    if (reproductor && habilitado && !reproductor->source().isEmpty()) {
        reproductor->play();
    }
}

void ReproductorMusica::aplicarVolumen(float volumen, bool silenciado)
{
    volumenActual = volumen;
    silenciadoActual = silenciado;
    if (salida) {
        salida->setVolume(volumenActual);
        salida->setMuted(silenciadoActual);
    }
}

void ReproductorMusica::habilitar(bool activo)
{
    habilitado = activo;
    if (!reproductor) {
        return;
    }
    if (!habilitado) {
        reproductor->pause();
    } else if (!reproductor->source().isEmpty()) {
        reproductor->play();
    } else if (listaActual != ListaMusica::Ninguna) {
        cargarYReproducir();
    }
}





GestorAudio::GestorAudio(QObject *parent)
    : QObject(parent), trabajador(new ReproductorMusica),
      ajustes(nullptr), listaPedida(ListaMusica::Ninguna), habilitado(false)
{
    trabajador->setParent(this);
    trabajador->iniciar();
    
    connect(this, &GestorAudio::pedirLista, trabajador, &ReproductorMusica::reproducirLista);
    connect(this, &GestorAudio::pedirDetener, trabajador, &ReproductorMusica::detener);
    connect(this, &GestorAudio::pedirPausar, trabajador, &ReproductorMusica::pausar);
    connect(this, &GestorAudio::pedirReanudar, trabajador, &ReproductorMusica::reanudar);
    connect(this, &GestorAudio::pedirVolumen, trabajador, &ReproductorMusica::aplicarVolumen);
    connect(this, &GestorAudio::pedirHabilitar, trabajador, &ReproductorMusica::habilitar);

}


GestorAudio::~GestorAudio()
{
    trabajador->detener();
}

void GestorAudio::enlazarAjustes(AjustesSonido *nuevosAjustes)
{
    ajustes = nuevosAjustes;
    if (ajustes) {
        connect(ajustes, &AjustesSonido::cambiado, this, &GestorAudio::aplicarAjustes);
    }
    aplicarAjustes();
}



void GestorAudio::aplicarAjustes()
{
    if (ajustes == nullptr) {
        return;
    }
    const int efectivo = ajustes->volumenMusicaEfectivo();      
    const float v = efectivo / 100.0f;
    if (efectivo == 0) {
        infoAudio(QString("Volumen efectivo de musica: %1% (silencio: %2)").arg(efectivo).arg("si"));
    } else {
        infoAudio(QString("Volumen efectivo de musica: %1% (silencio: %2)").arg(efectivo).arg("no"));
    }
    emit pedirVolumen(v, efectivo == 0);
}

void GestorAudio::setHabilitado(bool activo)
{
    habilitado = activo;
    emit pedirHabilitar(activo);
}

void GestorAudio::reproducirLista(ListaMusica lista)
{
    if (lista == ListaMusica::Ninguna) {
        return;
    }
    listaPedida = lista;
    emit pedirLista(static_cast<int>(lista));
}

void GestorAudio::detenerMusica()
{
    listaPedida = ListaMusica::Ninguna;
    emit pedirDetener();
}

void GestorAudio::pausarMusica()
{
    emit pedirPausar();
}

void GestorAudio::reanudarMusica()
{
    emit pedirReanudar();
}



ListaMusica GestorAudio::listaDeNivel(int nivel)
{
    if (nivel >= Config::NIVEL_6) {            
        return ListaMusica::Nivel6;
    }
    if (nivel >= Config::NIVEL_4) {            
        return ListaMusica::Nivel4;
    }
    return ListaMusica::Niveles1a3;
}
