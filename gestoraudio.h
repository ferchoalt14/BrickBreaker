#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QString>
#include <QStringList>

class QMediaPlayer;
class QAudioOutput;
class AjustesSonido;





enum class Pista {
    AnotherParadox,
    FightAgainstTime,
    IReallyWantToStayAtYourHouse,
    TheRain,
    UniqueByDesign,
    TrippingOnLove
};




enum class ListaMusica {
    Ninguna = -1,
    Menu = 0,          
    Niveles1a3,        
    Nivel4,            
    Libre,             
    Creditos,          
    Nivel6             
};


class ReproductorMusica : public QObject
{
    Q_OBJECT

public slots:
    void iniciar();                              
    void reproducirLista(int lista);
    void detener();
    void pausar();
    void reanudar();
    void aplicarVolumen(float volumen, bool silenciado);
    void habilitar(bool activo);

private slots:
    void alCambiarEstado(int estado);            

private:
    struct DatosLista {
        int cantidad;
        Pista pistas[4];
    };
    static DatosLista pistasDeLista(ListaMusica lista);
    static QStringList carpetasDeSonidos();      
    static QString rutaDePista(Pista pista);     
    void cargarYReproducir();

    QMediaPlayer *reproductor = nullptr;
    QAudioOutput *salida = nullptr;
    ListaMusica listaActual = ListaMusica::Ninguna;
    int indice = 0;                              
    bool habilitado = false;
    float volumenActual = 0.5f;
    bool silenciadoActual = false;
};


class GestorAudio : public QObject
{
    Q_OBJECT

public:
    explicit GestorAudio(QObject *parent = nullptr);
    ~GestorAudio() override;

    
    void enlazarAjustes(AjustesSonido *ajustes);

    void setHabilitado(bool activo);
    bool estaHabilitado() const { return habilitado; }

    
    void reproducirLista(ListaMusica lista);
    void reproducirMusicaMenu() { reproducirLista(ListaMusica::Menu); }
    void reproducirMusicaNivel(int nivel) { reproducirLista(listaDeNivel(nivel)); }
    void detenerMusica();
    void pausarMusica();
    void reanudarMusica();

    
    static ListaMusica listaDeNivel(int nivel);

signals:
    
    void pedirLista(int lista);
    void pedirDetener();
    void pedirPausar();
    void pedirReanudar();
    void pedirVolumen(float volumen, bool silenciado);
    void pedirHabilitar(bool activo);

private slots:
    void aplicarAjustes();

private:
    ReproductorMusica *trabajador;
    AjustesSonido *ajustes;
    ListaMusica listaPedida;
    bool habilitado;
};

#endif 
