#include "ajustessonido.h"
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <QtGlobal>

namespace {
    const int VOLUMEN_INICIAL = 70;      // volumen con el que empieza el juego la primera vez

    QString rutaArchivo()
    {
        QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        return carpeta + "/ajustes.ini";
    }
}

AjustesSonido::AjustesSonido(QObject *padre)
    : QObject(padre), volMusica(VOLUMEN_INICIAL), volEfectos(VOLUMEN_INICIAL),
      muteMusica(false), muteEfectos(false), muteTodo(false)
{
    cargar();
}

void AjustesSonido::cargar()
{
    QSettings archivo(rutaArchivo(), QSettings::IniFormat);
    volMusica = qBound(0, archivo.value("sonido/volumenMusica", VOLUMEN_INICIAL).toInt(), 100);
    volEfectos = qBound(0, archivo.value("sonido/volumenEfectos", VOLUMEN_INICIAL).toInt(), 100);
    muteMusica = archivo.value("sonido/muteMusica", false).toBool();
    muteEfectos = archivo.value("sonido/muteEfectos", false).toBool();
    muteTodo = archivo.value("sonido/muteTodo", false).toBool();
}

void AjustesSonido::guardar() const
{
    QDir().mkpath(QFileInfo(rutaArchivo()).absolutePath());
    QSettings archivo(rutaArchivo(), QSettings::IniFormat);
    archivo.setValue("sonido/volumenMusica", volMusica);
    archivo.setValue("sonido/volumenEfectos", volEfectos);
    archivo.setValue("sonido/muteMusica", muteMusica);
    archivo.setValue("sonido/muteEfectos", muteEfectos);
    archivo.setValue("sonido/muteTodo", muteTodo);
    archivo.sync();
}

void AjustesSonido::setVolumenMusica(int volumen)
{
    volMusica = qBound(0, volumen, 100);
    guardar();
    emit cambiado();
}

void AjustesSonido::setVolumenEfectos(int volumen)
{
    volEfectos = qBound(0, volumen, 100);
    guardar();
    emit cambiado();
}

void AjustesSonido::setMusicaSilenciada(bool silenciada)
{
    muteMusica = silenciada;
    guardar();
    emit cambiado();
}

void AjustesSonido::setEfectosSilenciados(bool silenciados)
{
    muteEfectos = silenciados;
    guardar();
    emit cambiado();
}

void AjustesSonido::setTodoSilenciado(bool silenciado)
{
    muteTodo = silenciado;
    guardar();
    emit cambiado();
}
