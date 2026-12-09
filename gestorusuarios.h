#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <QString>
#include <string>
#include "usuario.h"

enum class ResultadoRegistro {
    Ok,
    NombreInvalido,
    ClaveInvalida,
    UsuarioExistente,
    ErrorGuardado
};



enum class ResultadoCambioClave {
    Ok,
    UsuarioNoExiste,
    ClaveActualIncorrecta,
    ClaveNuevaInvalida,
    ClaveIgualALaActual,
    ErrorGuardado
};


enum class ResultadoCambioNombre {
    Ok,
    UsuarioNoExiste,
    ClaveIncorrecta,
    NombreInvalido,
    IgualAlActual,
    NombreEnUso,
    ErrorGuardado
};


enum class ResultadoCompraBola {
    Ok,
    UsuarioNoExiste,
    BolaInvalida,
    YaLaTiene,
    SaldoInsuficiente,
    ErrorGuardado
};


struct EntradaRanking {
    QString nombre;
    int niveles;        
    int puntos;         
    int tiempoS;        
};

class GestorUsuarios
{
private:
    Usuario *cabeza;
    Usuario *cola;
    int total;
    QString rutaArchivo;

    Usuario* buscar(const QString &nombre) const;
    void agregarAlFinal(Usuario *nuevo);
    void liberar();
    void cargar();
    bool migrarDatos();     
    enum class TipoLista { Puntajes, Tiempos, Estrellas };
    static void leerLista(const std::string &texto, Usuario *u, TipoLista tipo);
    bool guardar() const;

    static QString rutaPorDefecto();

public:
    GestorUsuarios();
    ~GestorUsuarios();


    GestorUsuarios(const GestorUsuarios&) = delete;
    GestorUsuarios& operator=(const GestorUsuarios&) = delete;

    ResultadoRegistro registrar(const QString &nombre, const QString &clave);
    bool validar(const QString &nombre, const QString &clave) const;

    
    ResultadoCambioClave cambiarClave(const QString &nombre, const QString &claveActual,
                                      const QString &claveNueva);

    
    ResultadoCambioNombre cambiarNombre(const QString &nombreActual, const QString &nombreNuevo,
                                        const QString &clave);

    
    bool eliminarCuenta(const QString &nombre);

    
    int puntosTotales(const QString &nombre) const;

    bool existe(const QString &nombre) const;
    bool introLibreVista(const QString &nombre) const;
    bool marcarIntroLibreVista(const QString &nombre);
    bool historiaVista(const QString &nombre) const;
    bool marcarHistoriaVista(const QString &nombre);

    
    int nivelesCompletados(const QString &nombre) const;
    bool marcarNivelCompletado(const QString &nombre, int nivel);
    bool nivelDesbloqueado(const QString &nombre, int nivel) const;

    
    int euroDolares(const QString &nombre) const;
    bool sumarEuroDolares(const QString &nombre, int cantidad);

    
    
    bool tieneBola(const QString &nombre, int indice) const;
    int bolaEquipada(const QString &nombre) const;                       
    ResultadoCompraBola comprarBola(const QString &nombre, int indice);  
    bool equiparBola(const QString &nombre, int indice);                 

    
    int esquemaControles(const QString &nombre) const;
    bool setEsquemaControles(const QString &nombre, int esquema);

    
    bool registrarResultado(const QString &nombre, int nivel, int puntos, int tiempoS, int estrellas = 0);

    
    int estrellasNivel(const QString &nombre, int nivel) const;
    int estrellasTotales(const QString &nombre) const;

    
    bool restablecerDatos(const QString &nombre);

    
    
    EntradaRanking* obtenerRanking(int &cuantos) const;

    int cantidad() const { return total; }

    static bool nombreValido(const QString &nombre);
    static bool claveValida(const QString &clave);
};

#endif
