#include "usuario.h"

Usuario::Usuario(const QString &nombre, const QString &clave,
                 bool historiaVista, int nivelesCompletados, int euroDolares)
    : nombre(nombre), clave(clave), historiaVista(historiaVista),
    nivelesCompletados(nivelesCompletados), euroDolares(euroDolares),
    esquemaControles(Config::ESQUEMA_FLECHAS),
    bolaEquipada(SkinBola::BASICA),
    versionDatos(Config::VERSION_DATOS), siguiente(nullptr)
{
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        mejorPuntaje[i] = 0;
        mejorTiempoS[i] = 0;
        mejoresEstrellas[i] = 0;
    }
    for (int i = 0; i < SkinBola::TOTAL; ++i) {
        bolas[i] = (i == SkinBola::BASICA);
    }
}

bool Usuario::tieneBola(int indice) const
{
    return SkinBola::indiceValido(indice) && bolas[indice];
}

void Usuario::agregarBola(int indice)
{
    if (SkinBola::indiceValido(indice)) {
        bolas[indice] = true;
    }
}

void Usuario::quitarBola(int indice)
{
    if (SkinBola::indiceValido(indice) && indice != SkinBola::BASICA) {
        bolas[indice] = false;
        if (bolaEquipada == indice) {
            bolaEquipada = SkinBola::BASICA;
        }
    }
}

void Usuario::setBolaEquipada(int indice)
{
    if (tieneBola(indice)) {
        bolaEquipada = indice;
    } else {
        bolaEquipada = SkinBola::BASICA;
    }
}

int Usuario::getMejorPuntaje(int nivel) const
{
    if ((nivel >= 1 && nivel <= Config::TOTAL_NIVELES)) { return mejorPuntaje[nivel - 1]; }
    return 0;
}

int Usuario::getMejorTiempoS(int nivel) const
{
    if ((nivel >= 1 && nivel <= Config::TOTAL_NIVELES)) { return mejorTiempoS[nivel - 1]; }
    return 0;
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
    if ((nivel >= 1 && nivel <= Config::TOTAL_NIVELES)) { return mejoresEstrellas[nivel - 1]; }
    return 0;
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
    for (int i = 0; i < SkinBola::TOTAL; ++i) {
        bolas[i] = (i == SkinBola::BASICA);          // se pierden las bolas compradas (los EuroDolares tambien)
    }
    bolaEquipada = SkinBola::BASICA;
    for (int i = 0; i < Config::TOTAL_NIVELES; ++i) {
        mejorPuntaje[i] = 0;
        mejorTiempoS[i] = 0;
        mejoresEstrellas[i] = 0;
    }
}
