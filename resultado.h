#ifndef RESULTADO_H
#define RESULTADO_H

#include <QString>
#include "configjuego.h"



enum class RazonDerrota {
    SinVidas,
    TiempoAgotado
};

inline QString textoRazon(RazonDerrota razon)
{
    switch (razon) {
    case RazonDerrota::SinVidas:      return "Te quedaste sin vidas.";
    case RazonDerrota::TiempoAgotado: return "Se acabó el tiempo.";
    }
    return "";
}


struct DesgloseNivel {
    int puntosBloques;   
    int bonoTiempo;      
    int bonoVidas;       
    int total;           
    int perfecto;        
    int estrellas;       
};


inline DesgloseNivel calcularDesglose(int nivel, int puntosBloques, int tiempoUsadoS, int vidasRestantes)
{
    const Config::DatosNivel datos = Config::datosNivel(nivel);

    int segundosSobrantes = datos.tiempoS - tiempoUsadoS;
    if (segundosSobrantes < 0) {
        segundosSobrantes = 0;
    }
    if (vidasRestantes < 0) {
        vidasRestantes = 0;
    }
<<<<<<< HEAD
    // Las vidas de mas (power-up Bola extra) no suben el bono por encima del maximo
    int vidasContadas = vidasRestantes;
    if ((vidasRestantes > datos.vidas)) {
        vidasContadas = datos.vidas;
    }
=======
    
    const int vidasContadas = (vidasRestantes > datos.vidas) ? datos.vidas : vidasRestantes;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

    
    const int maxBloques = Config::bloquesDestructibles(nivel) * Config::PUNTOS_POR_BLOQUE;
    const int segundosPerfectos = static_cast<int>(datos.tiempoS * Config::ESTRELLAS_FRACCION_TIEMPO_PERFECTO);
    const int maxTiempo = segundosPerfectos * Config::PUNTOS_POR_SEGUNDO_SOBRANTE;
    const int maxVidas = datos.vidas * Config::PUNTOS_POR_VIDA_RESTANTE;

    DesgloseNivel d;
    d.puntosBloques = puntosBloques;
    d.bonoTiempo = segundosSobrantes * Config::PUNTOS_POR_SEGUNDO_SOBRANTE;
    d.bonoVidas = vidasContadas * Config::PUNTOS_POR_VIDA_RESTANTE;
    d.total = d.puntosBloques + d.bonoTiempo + d.bonoVidas;
    d.perfecto = maxBloques + maxTiempo + maxVidas;

<<<<<<< HEAD
    // Para las estrellas cada parte cuenta como maximo su valor perfecto
    int bloquesCont = d.puntosBloques;
    if ((d.puntosBloques > maxBloques)) {
        bloquesCont = maxBloques;
    }
    int tiempoCont = d.bonoTiempo;
    if ((d.bonoTiempo > maxTiempo)) {
        tiempoCont = maxTiempo;
    }
=======
    
    const int bloquesCont = (d.puntosBloques > maxBloques) ? maxBloques : d.puntosBloques;
    const int tiempoCont = (d.bonoTiempo > maxTiempo) ? maxTiempo : d.bonoTiempo;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    const int contado = bloquesCont + tiempoCont + d.bonoVidas;

    if (d.perfecto > 0 && contado >= d.perfecto) {
        d.estrellas = 3;
    } else if (d.perfecto > 0 && contado >= d.perfecto * Config::ESTRELLAS_UMBRAL_2) {
        d.estrellas = 2;
    } else {
        d.estrellas = 1;     
    }
    return d;
}


inline QString formatearTiempo(int segundos)
{
    if (segundos < 0) {
        segundos = 0;
    }
    return QString("%1:%2")
        .arg(segundos / 60, 2, 10, QChar('0'))
        .arg(segundos % 60, 2, 10, QChar('0'));
}


inline QString nombreDeNivel(int nivel)
{
    return QString::fromUtf8(Config::nombreNivel(nivel));
}

#endif 
