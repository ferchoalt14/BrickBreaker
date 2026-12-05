#ifndef EFECTOSSONIDO_H
#define EFECTOSSONIDO_H
#include <QObject>
#include <QSoundEffect>
class AjustesSonido;
class QMediaPlayer;
class QAudioOutput;

// REPISA DE INTERRUPTORES: true = suena, false = no suena.
// Cambiar un interruptor no modifica las reglas del juego.
class EfectosSonido : public QObject {
public:
    explicit EfectosSonido(AjustesSonido *ajustes);
    ~EfectosSonido() override;
    static constexpr bool ACTIVAR_REBOTE = true;
    static constexpr bool ACTIVAR_DESTRUCCION = true;
    static constexpr bool ACTIVAR_GOLPE = true;
    static constexpr bool ACTIVAR_EXPLOSION = true;
    static constexpr bool ACTIVAR_PAUSA = true;
    static constexpr bool ACTIVAR_DOWNGRADE = true;
    static constexpr bool ACTIVAR_VICTORIA = true;
    static constexpr bool ACTIVAR_DERROTA = true;
    static constexpr bool ACTIVAR_DIALOGO = true;
    static constexpr bool ACTIVAR_LASER = true;
    static constexpr bool ACTIVAR_POWERUP = true;
    static constexpr bool ACTIVAR_INDESTRUCTIBLE = true;

    static constexpr bool ACTIVAR_JACKPOT = true;
    static void jackpot();
    static void pausarJackpot();
    static void reanudarJackpot();
    static void detenerJackpot();
    static void rebote();
    static void destruccion();
    static void golpe();
    static void explosion();
    static void pausa();
    static void downgrade();
    static void victoria();
    static void derrota();
    static void dialogo();
    static void laser();
    static void powerUp();
    static void indestructible();
    static void detenerDialogo();
private:
    enum Efecto { Rebote, Destruccion, Golpe, Explosion, Pausa, Downgrade, Victoria, Derrota, Dialogo, Laser, PowerUp, Indestructible, Cantidad };
    static EfectosSonido *instancia;
    QSoundEffect *sonidos[Cantidad]{};
    AjustesSonido *ajustes;
    QMediaPlayer *reproductorJackpot = nullptr;
    QAudioOutput *salidaJackpot = nullptr;
    bool jackpotPausado = false;
    static void reproducir(Efecto efecto, bool activo);
    void aplicarVolumen();
};
#endif
