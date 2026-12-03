#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QThread>
#include <QString>
#include <QStringList>

class QMediaPlayer;
class QAudioOutput;
class AjustesSonido;

// ============================================================
//  MUSICA DEL JUEGO CON HILOS
//  Dos clases:
//   - ReproductorMusica: hace el trabajo pesado (abrir el mp3, decodificar, pasar a la
//     siguiente cancion). VIVE EN UN HILO SECUNDARIO (QThread) para no trabar la interfaz.
//   - GestorAudio: la fachada que usa el resto del juego (hilo principal). Le pide cosas
//     al reproductor SOLO por senales y slots (igual que el motor de fisicas).
//
//  Cada "lista" es una playlist: al terminar una cancion empieza la siguiente.
//  Una lista de una sola cancion se repite sin parar.
// ============================================================

// Canciones que hay en la carpeta sounds/
enum class Pista {
    AnotherParadox,
    FightAgainstTime,
    IReallyWantToStayAtYourHouse,
    TheRain,
    UniqueByDesign
};

// >>> REPISA DE LISTAS: que suena en cada parte del juego.
// Para cambiar las canciones de una lista: ReproductorMusica::pistasDeLista() en gestoraudio.cpp.
// Para cambiar que lista suena en cada nivel: GestorAudio::listaDeNivel() en gestoraudio.cpp.
enum class ListaMusica {
    Ninguna = -1,
    Menu = 0,          // The Rain -> Unique by Design -> The Rain -> ...
    Niveles1a3,        // Fight Against Time (en bucle)
    Nivel4,            // Another Paradox (en bucle): niveles 4 y 5
    Nivel6             // Another Paradox -> Fight Against Time -> ... (nivel final: mezcla de los otros niveles)
};

// ---------------- Trabajador: vive en el hilo de audio ----------------
class ReproductorMusica : public QObject
{
    Q_OBJECT

public slots:
    void iniciar();                              // crea el reproductor (ya dentro del hilo)
    void reproducirLista(int lista);
    void detener();
    void pausar();
    void reanudar();
    void aplicarVolumen(float volumen, bool silenciado);
    void habilitar(bool activo);

private slots:
    void alCambiarEstado(int estado);            // QMediaPlayer::MediaStatus

private:
    struct DatosLista {
        int cantidad;
        Pista pistas[4];
    };
    static DatosLista pistasDeLista(ListaMusica lista);
    static QStringList carpetasDeSonidos();      // donde se busca la carpeta sounds/ (ver REPISA DE CARPETAS)
    static QString rutaDePista(Pista pista);     // ruta completa del mp3, o "" si no se encontro
    void cargarYReproducir();

    QMediaPlayer *reproductor = nullptr;
    QAudioOutput *salida = nullptr;
    ListaMusica listaActual = ListaMusica::Ninguna;
    int indice = 0;                              // cancion actual dentro de la lista
    bool habilitado = false;
    float volumenActual = 0.5f;
    bool silenciadoActual = false;
};

// ---------------- Fachada: la usa el hilo principal ----------------
class GestorAudio : public QObject
{
    Q_OBJECT

public:
    explicit GestorAudio(QObject *parent = nullptr);
    ~GestorAudio() override;

    // Vincula los ajustes de Configuracion: volumen y silencio se aplican en vivo
    void enlazarAjustes(AjustesSonido *ajustes);

    void setHabilitado(bool activo);
    bool estaHabilitado() const { return habilitado; }

    // Empieza una lista (si ya esta sonando, no la reinicia)
    void reproducirLista(ListaMusica lista);
    void reproducirMusicaMenu() { reproducirLista(ListaMusica::Menu); }
    void reproducirMusicaNivel(int nivel) { reproducirLista(listaDeNivel(nivel)); }
    void detenerMusica();
    void pausarMusica();
    void reanudarMusica();

    // >>> REPISA: que lista suena en cada nivel
    static ListaMusica listaDeNivel(int nivel);

signals:
    // Mensajes hacia el hilo de audio (senales -> slots: pasan de un hilo a otro sin bloquear)
    void pedirLista(int lista);
    void pedirDetener();
    void pedirPausar();
    void pedirReanudar();
    void pedirVolumen(float volumen, bool silenciado);
    void pedirHabilitar(bool activo);

private slots:
    void aplicarAjustes();

private:
    QThread *hiloAudio;
    ReproductorMusica *trabajador;
    AjustesSonido *ajustes;
    ListaMusica listaPedida;
    bool habilitado;
};

#endif // GESTORAUDIO_H
