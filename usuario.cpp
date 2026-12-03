#include "usuario.h"

Usuario::Usuario(const QString &nombre, const QString &hashClave,
                 bool historiaVista, int nivelesCompletados, int euroDolares)
    : nombre(nombre), hashClave(hashClave), historiaVista(historiaVista),
    nivelesCompletados(nivelesCompletados), euroDolares(euroDolares),
    esquemaControles(Config::ESQUEMA_FLECHAS),
    bolasCompradas(SkinBola::MASCARA_INICIAL), bolaEquipada(SkinBola::BASICA),
    versionDatos(Config::VERSION_DATOS), siguiente(nullptr)
{
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        mejorPuntaje[i] = 0;
        mejorTiempoS[i] = 0;
        mejoresEstrellas[i] = 0;
    }
}

void Usuario::setBolasCompradas(unsigned mascara)
{
    bolasCompradas = (mascara & SkinBola::MASCARA_TODAS) | SkinBola::MASCARA_INICIAL;
    if (!tieneBola(bolaEquipada)) {
        bolaEquipada = SkinBola::BASICA;      // la equipada siempre tiene que ser una que se tiene
    }
}

bool Usuario::tieneBola(int indice) const
{
    return SkinBola::indiceValido(indice) && ((bolasCompradas >> indice) & 1u) != 0;
}

void Usuario::agregarBola(int indice)
{
    if (SkinBola::indiceValido(indice)) {
        bolasCompradas |= (1u << indice);
    }
}

void Usuario::setBolaEquipada(int indice)
{
    bolaEquipada = tieneBola(indice) ? indice : SkinBola::BASICA;
}

int Usuario::getMejorPuntaje(int nivel) const
{
    return (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) ? mejorPuntaje[nivel - 1] : 0;
}

int Usuario::getMejorTiempoS(int nivel) const
{
    return (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) ? mejorTiempoS[nivel - 1] : 0;
}

void Usuario::setMejorPuntaje(int nivel, int puntaje)
{
    if (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) {
        mejorPuntaje[nivel - 1] = puntaje;
    }
}

void Usuario::setMejorTiempoS(int nivel, int segundos)
{
    if (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) {
        mejorTiempoS[nivel - 1] = segundos;
    }
}

int Usuario::getMejoresEstrellas(int nivel) const
{
    return (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) ? mejoresEstrellas[nivel - 1] : 0;
}

void Usuario::setMejoresEstrellas(int nivel, int estrellas)
{
    if (nivel >= 1 && nivel <= Config::TOTAL_NIVELES) {
        if (estrellas < 0) {
            estrellas = 0;
        } else if (estrellas > Config::ESTRELLAS_MAX) {
            estrellas = Config::ESTRELLAS_MAX;
        }
        mejoresEstrellas[nivel - 1] = estrellas;
    }
}

int Usuario::estrellasTotales() const
{
    int suma = 0;
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        suma += mejoresEstrellas[i];
    }
    return suma;
}

int Usuario::puntosTotales() const
{
    int suma = 0;
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        suma += mejorPuntaje[i];
    }
    return suma;
}

int Usuario::tiempoTotalS() const
{
    int suma = 0;
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        suma += mejorTiempoS[i];
    }
    return suma;
}

void Usuario::reiniciarProgreso()
{
    nivelesCompletados = 0;
    euroDolares = 0;
    bolasCompradas = SkinBola::MASCARA_INICIAL;      // se pierden las bolas compradas (los EuroDolares tambien)
    bolaEquipada = SkinBola::BASICA;
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        mejorPuntaje[i] = 0;
        mejorTiempoS[i] = 0;
        mejoresEstrellas[i] = 0;
    }
}
