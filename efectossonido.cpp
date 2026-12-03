#include "efectossonido.h"
#include "ajustessonido.h"
#include <QUrl>
#include <QDebug>

EfectosSonido *EfectosSonido::instancia = nullptr;
EfectosSonido::EfectosSonido(AjustesSonido *config) : ajustes(config)
{
    instancia = this;
    // Los WAV se precargan una vez. QObject libera los efectos al cerrar.
    const char *archivos[Cantidad] = {"rebote.wav", "destruir.wav", "golpe.wav", "explosion.wav", "pause.wav", "downgrade.wav", "win.wav", "lose.wav", "dialogs.wav", "laser.wav", "powerUp.wav", "indestructible.wav"};
    for (int i = 0; i < Cantidad; ++i) {
        sonidos[i] = new QSoundEffect(this);
        auto *s = sonidos[i];
        connect(s, &QSoundEffect::statusChanged, this, [s]() {
            if (s->status() == QSoundEffect::Error)
                qWarning() << "[Efectos] Error cargando" << s->source();
        });
        s->setSource(QUrl(QString("qrc:/sounds/") + QString::fromLatin1(archivos[i])));
        s->setLoopCount(1);
    }
    connect(ajustes, &AjustesSonido::cambiado, this, &EfectosSonido::aplicarVolumen);
    aplicarVolumen();
}
EfectosSonido::~EfectosSonido() { instancia = nullptr; }
void EfectosSonido::aplicarVolumen()
{
    const float volumen = ajustes->volumenEfectosEfectivo() / 100.0f;
    for (auto *s : sonidos) {
        s->setVolume(volumen);
        s->setMuted(volumen == 0);
        if (volumen == 0) s->stop();
    }
}
void EfectosSonido::reproducir(Efecto efecto, bool activo)
{
    if (!instancia || !activo || instancia->ajustes->volumenEfectosEfectivo() == 0) return;
    auto *s = instancia->sonidos[efecto];
    if (s->status() != QSoundEffect::Ready) return;
    s->stop(); // reinicia el mismo efecto; otros efectos pueden sonar a la vez
    s->play();
}
void EfectosSonido::rebote() { reproducir(Rebote, ACTIVAR_REBOTE); }
void EfectosSonido::destruccion() { reproducir(Destruccion, ACTIVAR_DESTRUCCION); }
void EfectosSonido::golpe() { reproducir(Golpe, ACTIVAR_GOLPE); }
void EfectosSonido::explosion() { reproducir(Explosion, ACTIVAR_EXPLOSION); }
void EfectosSonido::pausa() { reproducir(Pausa, ACTIVAR_PAUSA); }
void EfectosSonido::downgrade() { reproducir(Downgrade, ACTIVAR_DOWNGRADE); }
void EfectosSonido::victoria() { reproducir(Victoria, ACTIVAR_VICTORIA); }
void EfectosSonido::derrota() { reproducir(Derrota, ACTIVAR_DERROTA); }
void EfectosSonido::dialogo() { reproducir(Dialogo, ACTIVAR_DIALOGO); }
void EfectosSonido::laser() { reproducir(Laser, ACTIVAR_LASER); }
void EfectosSonido::powerUp() { reproducir(PowerUp, ACTIVAR_POWERUP); }
void EfectosSonido::indestructible() { reproducir(Indestructible, ACTIVAR_INDESTRUCTIBLE); }
void EfectosSonido::detenerDialogo() { if (instancia) instancia->sonidos[Dialogo]->stop(); }
