#ifndef USUARIO_H
#define USUARIO_H

#include <QString>
#include "configjuego.h"
#include "skinbola.h"





class Usuario
{
private:
    QString nombre;
    QString clave;              
    bool historiaVista;
    bool introLibreVista = false;
    int nivelesCompletados;     
    int euroDolares;            
    int esquemaControles;       
    bool bolas[SkinBola::TOTAL];    
    int bolaEquipada;           
    int versionDatos;           
    int mejorPuntaje[Config::TOTAL_NIVELES];    
    int mejorTiempoS[Config::TOTAL_NIVELES];    
    int mejoresEstrellas[Config::TOTAL_NIVELES]; 
    Usuario *siguiente;

public:
    Usuario(const QString &nombre, const QString &clave,
            bool historiaVista = false, int nivelesCompletados = 0,
            int euroDolares = 0);

    QString getNombre() const { return nombre; }
    void setNombre(const QString &n) { nombre = n; }
    QString getClave() const { return clave; }
    void setClave(const QString &c) { clave = c; }
    bool getHistoriaVista() const { return historiaVista; }
    void setHistoriaVista(bool v) { historiaVista = v; }
    bool getIntroLibreVista() const { return introLibreVista; }
    void setIntroLibreVista(bool v) { introLibreVista = v; }
    int getNivelesCompletados() const { return nivelesCompletados; }
    void setNivelesCompletados(int n) { nivelesCompletados = n; }
    int getEuroDolares() const { return euroDolares; }
    void setEuroDolares(int e) { euroDolares = e; }
    int getEsquemaControles() const { return esquemaControles; }
    void setEsquemaControles(int e) { esquemaControles = e; }
    int getVersionDatos() const { return versionDatos; }
    void setVersionDatos(int v) { versionDatos = v; }

    
    bool tieneBola(int indice) const;
    void agregarBola(int indice);
    void quitarBola(int indice);                              
    int getBolaEquipada() const { return bolaEquipada; }
    void setBolaEquipada(int indice);                         

    
    int getMejorPuntaje(int nivel) const;
    int getMejorTiempoS(int nivel) const;
    void setMejorPuntaje(int nivel, int puntaje);
    void setMejorTiempoS(int nivel, int segundos);
    int getMejoresEstrellas(int nivel) const;
    void setMejoresEstrellas(int nivel, int estrellas);
    int estrellasTotales() const;   
    int puntosTotales() const;      
    int tiempoTotalS() const;       

    
    void reiniciarProgreso();

    Usuario* getSiguiente() const { return siguiente; }
    void setSiguiente(Usuario *s) { siguiente = s; }
};

#endif
