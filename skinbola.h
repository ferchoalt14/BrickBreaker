#ifndef SKINBOLA_H
#define SKINBOLA_H

#include <QPixmap>

// Catalogo de las 15 skins (apariencias) de la bola: nombre, imagen y PRECIO.
// Es la UNICA tabla donde viven esos datos: la tienda (BolasScreen), la bola del juego (Pelota),
// la cuenta del usuario (GestorUsuarios) y el modo desarrollador la consultan por indice.
// El indice 0 es la Bola Basica: es gratis, siempre es del jugador y es la que se usa por defecto.
//
// >>> REPISA DE PRECIOS: para cambiar lo que cuesta una bola, editar la columna "precio" en
// TABLA[] de skinbola.cpp (el orden es el mismo de la repisa de la tienda).
namespace SkinBola {

constexpr int TOTAL  = 15;
constexpr int BASICA = 0;
constexpr int LADO_JUEGO = 48;   // la imagen del juego se guarda a 48 px (3x) y se dibuja a PELOTA_DIAMETRO: queda nitida en pantallas HiDPI

bool indiceValido(int indice);
const char* nombre(int indice);     // por ejemplo "Bola Dragón"
const char* ruta(int indice);       // ruta en resources.qrc
int precio(int indice);             // EuroDolares (0 = gratis)

// Mascara de bits de bolas: el bit N prendido = el jugador tiene la bola N.
constexpr unsigned MASCARA_TODAS = (1u << TOTAL) - 1u;
constexpr unsigned MASCARA_INICIAL = 1u << BASICA;       // solo la basica

// Imagen lista para dibujar en el juego (LADO_JUEGO x LADO_JUEGO): se recorta a lo que SE VE de la
// bola (las imagenes traen margenes distintos y unas se verian mas chicas que otras) y se centra.
// Si la imagen no carga, devuelve una bola de color liso (el juego nunca se queda sin bola).
QPixmap pixmapJuego(int indice);

}

#endif // SKINBOLA_H
