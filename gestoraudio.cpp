#include "gestoraudio.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QUrl>

GestorAudio::GestorAudio(QObject *parent)
    : QObject(parent),
      reproductorMusica(new QMediaPlayer(this)),
      salidaMusica(new QAudioOutput(this)),
      habilitado(false),      // >>> CAMBIAR A true CUANDO QUIERAS QUE YA SUENE
      volumenActual(0.5f)
{
    reproductorMusica->setAudioOutput(salidaMusica);
    salidaMusica->setVolume(volumenActual);
    salidaMusica->setMuted(!habilitado);
}

QString GestorAudio::rutaDePista(Pista pista) const
{
    QString nombreArchivo;
    switch (pista) {
    case Pista::AnotherParadox:
        nombreArchivo = "Another Paradox.mp3";
        break;
    case Pista::FightAgainstTime:
        nombreArchivo = "Fight Against Time.mp3";
        break;
    case Pista::IReallyWantToStayAtYourHouse:
        nombreArchivo = "I Really Want to Stay at Your House.mp3";
        break;
    case Pista::TheRain:
        nombreArchivo = "The Rain.mp3";
        break;
    case Pista::UniqueByDesign:
        nombreArchivo = "Unique by Design.mp3";
        break;
    }

    // 1) Busca junto al ejecutable (build/.../sounds/)
    QString rutaBuild = QCoreApplication::applicationDirPath() + "/sounds/" + nombreArchivo;
    if (QFileInfo::exists(rutaBuild)) {
        return rutaBuild;
    }

    // 2) Respaldo: busca un nivel arriba por si el ejecutable esta en subcarpeta Debug/Release
    QString rutaSuperior = QCoreApplication::applicationDirPath() + "/../sounds/" + nombreArchivo;
    if (QFileInfo::exists(rutaSuperior)) {
        return QDir::cleanPath(rutaSuperior);
    }

    return rutaBuild;
}

void GestorAudio::reproducirMusica(Pista pista, bool enBucle)
{
    const QString ruta = rutaDePista(pista);
    if (!QFileInfo::exists(ruta)) {
        return;
    }

    const QUrl nuevaUrl = QUrl::fromLocalFile(ruta);
    if (reproductorMusica->source() != nuevaUrl) {
        reproductorMusica->setSource(nuevaUrl);
    }

    reproductorMusica->setLoops(enBucle ? QMediaPlayer::Infinite : 1);

    if (habilitado) {
        salidaMusica->setMuted(false);
        reproductorMusica->play();
    }
}

void GestorAudio::detenerMusica()
{
    reproductorMusica->stop();
}

void GestorAudio::pausarMusica()
{
    reproductorMusica->pause();
}

void GestorAudio::reanudarMusica()
{
    if (habilitado) {
        reproductorMusica->play();
    }
}

void GestorAudio::setHabilitado(bool activo)
{
    habilitado = activo;
    salidaMusica->setMuted(!habilitado);
    if (!habilitado) {
        reproductorMusica->pause();
    } else if (!reproductorMusica->source().isEmpty()) {
        reproductorMusica->play();
    }
}

bool GestorAudio::estaHabilitado() const
{
    return habilitado;
}

void GestorAudio::setVolumen(float volumen)
{
    if (volumen < 0.0f) volumen = 0.0f;
    if (volumen > 1.0f) volumen = 1.0f;
    volumenActual = volumen;
    salidaMusica->setVolume(volumenActual);
}

float GestorAudio::volumen() const
{
    return volumenActual;
}
