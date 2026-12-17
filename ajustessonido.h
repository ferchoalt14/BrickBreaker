#ifndef AJUSTESSONIDO_H
#define AJUSTESSONIDO_H

#include <QObject>









class AjustesSonido : public QObject
{
    Q_OBJECT

private:
    int volMusica;           
    int volEfectos;          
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

<<<<<<< HEAD
    // Lo que realmente debe sonar: 0 si ese canal o todo el juego esta silenciado
    int volumenMusicaEfectivo() const { if (muteTodo || muteMusica) { return 0; } return volMusica; }
    int volumenEfectosEfectivo() const { if (muteTodo || muteEfectos) { return 0; } return volEfectos; }
=======
    
    int volumenMusicaEfectivo() const { return (muteTodo || muteMusica) ? 0 : volMusica; }
    int volumenEfectosEfectivo() const { return (muteTodo || muteEfectos) ? 0 : volEfectos; }
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

    void setVolumenMusica(int volumen);
    void setVolumenEfectos(int volumen);
    void setMusicaSilenciada(bool silenciada);
    void setEfectosSilenciados(bool silenciados);
    void setTodoSilenciado(bool silenciado);

signals:
    void cambiado();         
};

#endif 
