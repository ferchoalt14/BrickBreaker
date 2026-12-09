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

    
    int volumenMusicaEfectivo() const { return (muteTodo || muteMusica) ? 0 : volMusica; }
    int volumenEfectosEfectivo() const { return (muteTodo || muteEfectos) ? 0 : volEfectos; }

    void setVolumenMusica(int volumen);
    void setVolumenEfectos(int volumen);
    void setMusicaSilenciada(bool silenciada);
    void setEfectosSilenciados(bool silenciados);
    void setTodoSilenciado(bool silenciado);

signals:
    void cambiado();         
};

#endif 
