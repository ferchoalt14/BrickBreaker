#ifndef SKINBOLA_H
#define SKINBOLA_H

#include <QPixmap>








namespace SkinBola {

constexpr int TOTAL  = 15;
constexpr int BASICA = 0;
constexpr int LADO_JUEGO = 48;   

bool indiceValido(int indice);
const char* nombre(int indice);     
const char* ruta(int indice);       
int precio(int indice);             




QPixmap pixmapJuego(int indice);

}

#endif 
