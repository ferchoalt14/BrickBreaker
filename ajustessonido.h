#ifndef AJUSTESSONIDO_H
#define AJUSTESSONIDO_H

#include <QObject>

// Ajustes de sonido del juego: volumen y silencio de la MUSICA y de los EFECTOS,
// y un silencio general. Se guardan en un archivo (ajustes.ini) para que se recuerden.
//
// Todavia no hay audio en el juego: cuando se agregue, quien reproduce la musica
// pregunta volumenMusicaEfectivo() y quien reproduce efectos, volumenEfectosEfectivo().
// Ambos ya devuelven 0 si esta silenciado. Para reaccionar a los cambios en vivo:
//     connect(ajustes, &AjustesSonido::cambiado, this, &MiClase::alCambiarSonido);
// >>> REPISA: para otro canal (voces, por ejemplo) se copian los 3 datos de "efectos".
class AjustesSonido : public QObject
{
    Q_OBJECT

private:
    int volMusica;           // 0 a 100
    int volEfectos;          // 0 a 100
    bool muteMusica;
    bool muteEfectos;
    bool muteTodo;

    void cargar();
    void guardar() const;

public:
    explicit AjustesSonido(QObject *padre = nullptr);

    int volumenMusica() const { return volMusica; }
    int volumenEfectos() const { return volEfectos; }
    bool musicaSilenciada() const { return muteMusica; }
    bool efectosSilenciados() const { return muteEfectos; }
    bool todoSilenciado() const { return muteTodo; }

    // Lo que realmente debe sonar: 0 si ese canal o todo el juego esta silenciado
    int volumenMusicaEfectivo() const { return (muteTodo || muteMusica) ? 0 : volMusica; }
    int volumenEfectosEfectivo() const { return (muteTodo || muteEfectos) ? 0 : volEfectos; }

    void setVolumenMusica(int volumen);
    void setVolumenEfectos(int volumen);
    void setMusicaSilenciada(bool silenciada);
    void setEfectosSilenciados(bool silenciados);
    void setTodoSilenciado(bool silenciado);

signals:
    void cambiado();         // algo de los ajustes cambio
};

#endif // AJUSTESSONIDO_H
