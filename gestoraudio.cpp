#include "gestoraudio.h"
#include "ajustessonido.h"
#include "configjuego.h"
#include <QAudioOutput>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QMediaPlayer>
#include <QUrl>

// =====================================================================
//  ReproductorMusica (corre en el hilo de audio)
// =====================================================================

// >>> REPISA DE LISTAS: las canciones de cada lista, en orden. (Maximo 4 por lista;
// para mas, subir el tamano de "pistas" en gestoraudio.h.)
ReproductorMusica::DatosLista ReproductorMusica::pistasDeLista(ListaMusica lista)
{
    switch (lista) {
    case ListaMusica::Menu:
        return { 2, { Pista::TheRain, Pista::UniqueByDesign } };
    case ListaMusica::Niveles1a3:
        return { 1, { Pista::FightAgainstTime } };
    case ListaMusica::Nivel4:
        return { 1, { Pista::AnotherParadox } };
    case ListaMusica::Nivel6:
        return { 2, { Pista::AnotherParadox, Pista::FightAgainstTime } };
    case ListaMusica::Ninguna:
        break;
    }
    return { 0, { Pista::TheRain } };
}

// Busca el mp3 junto al ejecutable (carpeta sounds/ que CMake copia al compilar).
QString ReproductorMusica::rutaDePista(Pista pista)
{
    QString archivo;
    switch (pista) {
    case Pista::AnotherParadox:               archivo = "Another Paradox.mp3"; break;
    case Pista::FightAgainstTime:             archivo = "Fight Against Time.mp3"; break;
    case Pista::IReallyWantToStayAtYourHouse: archivo = "I Really Want to Stay at Your House.mp3"; break;
    case Pista::TheRain:                      archivo = "The Rain.mp3"; break;
    case Pista::UniqueByDesign:               archivo = "Unique by Design.mp3"; break;
    }

    const QString junto = QCoreApplication::applicationDirPath() + "/sounds/" + archivo;
    if (QFileInfo::exists(junto)) {
        return junto;
    }
    const QString arriba = QCoreApplication::applicationDirPath() + "/../sounds/" + archivo;
    if (QFileInfo::exists(arriba)) {
        return QDir::cleanPath(arriba);
    }
    return junto;
}

// Se ejecuta apenas arranca el hilo: el reproductor se crea AQUI para que pertenezca a este hilo.
void ReproductorMusica::iniciar()
{
    reproductor = new QMediaPlayer(this);
    salida = new QAudioOutput(this);
    reproductor->setAudioOutput(salida);
    salida->setVolume(volumenActual);
    salida->setMuted(silenciadoActual);
    connect(reproductor, &QMediaPlayer::mediaStatusChanged, this,
            [this](QMediaPlayer::MediaStatus estado) { alCambiarEstado(static_cast<int>(estado)); });
}

void ReproductorMusica::reproducirLista(int lista)
{
    const ListaMusica nueva = static_cast<ListaMusica>(lista);
    if (reproductor == nullptr || nueva == ListaMusica::Ninguna) {
        return;
    }
    if (nueva == listaActual) {                  // esa lista ya esta puesta: solo se asegura de que suene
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
    if (!QFileInfo::exists(ruta)) {
        return;                                  // sin archivo no hay musica (pero el juego sigue)
    }

    // Una sola cancion: se repite sola. Varias: al terminar, alCambiarEstado() pone la siguiente.
    reproductor->setLoops(datos.cantidad == 1 ? QMediaPlayer::Infinite : 1);
    reproductor->setSource(QUrl::fromLocalFile(ruta));
    if (habilitado) {
        reproductor->play();
    }
}

// Cuando una cancion termina (EndOfMedia), pasa a la siguiente de la lista (y vuelve a la primera).
void ReproductorMusica::alCambiarEstado(int estado)
{
    if (static_cast<QMediaPlayer::MediaStatus>(estado) != QMediaPlayer::EndOfMedia) {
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
    listaActual = ListaMusica::Ninguna;          // la proxima vez que se pida, arranca de cero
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

// =====================================================================
//  GestorAudio (hilo principal)
// =====================================================================

GestorAudio::GestorAudio(QObject *parent)
    : QObject(parent), hiloAudio(new QThread(this)), trabajador(new ReproductorMusica),
      ajustes(nullptr), listaPedida(ListaMusica::Ninguna), habilitado(false)
{
    // El trabajador se mueve al hilo: desde ahora sus slots corren alli.
    trabajador->moveToThread(hiloAudio);
    connect(hiloAudio, &QThread::started, trabajador, &ReproductorMusica::iniciar);
    connect(hiloAudio, &QThread::finished, trabajador, &QObject::deleteLater);

    // Pedidos: este objeto emite una senal y el trabajador la recibe en su propio hilo.
    connect(this, &GestorAudio::pedirLista, trabajador, &ReproductorMusica::reproducirLista);
    connect(this, &GestorAudio::pedirDetener, trabajador, &ReproductorMusica::detener);
    connect(this, &GestorAudio::pedirPausar, trabajador, &ReproductorMusica::pausar);
    connect(this, &GestorAudio::pedirReanudar, trabajador, &ReproductorMusica::reanudar);
    connect(this, &GestorAudio::pedirVolumen, trabajador, &ReproductorMusica::aplicarVolumen);
    connect(this, &GestorAudio::pedirHabilitar, trabajador, &ReproductorMusica::habilitar);

    hiloAudio->start();
}

// Se cierra el hilo y se espera a que termine antes de destruir nada.
GestorAudio::~GestorAudio()
{
    hiloAudio->quit();
    hiloAudio->wait();
}

void GestorAudio::enlazarAjustes(AjustesSonido *nuevosAjustes)
{
    ajustes = nuevosAjustes;
    if (ajustes) {
        connect(ajustes, &AjustesSonido::cambiado, this, &GestorAudio::aplicarAjustes);
    }
    aplicarAjustes();
}

// Pasa el volumen de Configuracion (0 a 100) al reproductor (0.0 a 1.0).
// >>> REPISA: el volumen se eleva al cuadrado para que la barra se sienta mas natural
// (el oido no percibe el volumen de forma lineal). Para volumen lineal: usar "v" en vez de "v * v".
void GestorAudio::aplicarAjustes()
{
    if (ajustes == nullptr) {
        return;
    }
    const int efectivo = ajustes->volumenMusicaEfectivo();      // 0 si esta silenciado
    const float v = efectivo / 100.0f;
    emit pedirVolumen(v * v, efectivo == 0);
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

// >>> REPISA: niveles 1 a 3 -> Fight Against Time; niveles 4 y 5 -> Another Paradox; nivel 6 -> las dos.
// Para darle musica propia a un nivel: una lista nueva en gestoraudio.h y un "if" aqui.
ListaMusica GestorAudio::listaDeNivel(int nivel)
{
    if (nivel >= Config::NIVEL_6) {            // nivel final: las canciones de los otros niveles, una tras otra
        return ListaMusica::Nivel6;
    }
    if (nivel >= Config::NIVEL_4) {            // el nivel 5 comparte la musica del 4
        return ListaMusica::Nivel4;
    }
    return ListaMusica::Niveles1a3;
}
