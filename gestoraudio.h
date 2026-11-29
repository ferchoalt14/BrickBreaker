#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QString>

// ============================================================
//  GESTOR DE AUDIO DEL JUEGO
//  Centraliza la musica de fondo y los efectos de sonido.
//  De momento esta listo y conectado, pero silenciado/en pausa
//  hasta que decidas activarlo.
// ============================================================
class GestorAudio : public QObject
{
    Q_OBJECT

public:
    explicit GestorAudio(QObject *parent = nullptr);

    // Pistas disponibles en la carpeta sounds/
    enum class Pista {
        AnotherParadox,
        FightAgainstTime,
        IReallyWantToStayAtYourHouse,
        TheRain,
        UniqueByDesign
    };

    // Prepara o reproduce una pista (si audioHabilitado es true)
    void reproducirMusica(Pista pista, bool enBucle = true);
    void detenerMusica();
    void pausarMusica();
    void reanudarMusica();

    // Control de estado y volumen (0.0 a 1.0)
    void setHabilitado(bool activo);
    bool estaHabilitado() const;
    void setVolumen(float volumen);
    float volumen() const;

private:
    QString rutaDePista(Pista pista) const;

    QMediaPlayer *reproductorMusica;
    QAudioOutput *salidaMusica;
    bool habilitado;
    float volumenActual;
};

#endif // GESTORAUDIO_H
