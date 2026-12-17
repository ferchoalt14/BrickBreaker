#ifndef CONFIGJUEGO_H
#define CONFIGJUEGO_H

<<<<<<< HEAD
// ============================================================
//  PANEL DE CONTROL DEL JUEGO
//  Todos los numeros "magicos" estan aqui. Para cambiar tamanos,
//  velocidades, vidas, puntos o tiempos, se cambia SOLO este archivo.
// ============================================================
#include "catalogobloques.h"
#include "configfisicas.h"
=======




>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

namespace Config {


constexpr int    ESCENA_ANCHO = 800;
constexpr int    ESCENA_ALTO  = 600;
constexpr int    FRAME_MS     = 16;          





constexpr int    MAX_FILAS           = 9;      
constexpr int    MAX_COLUMNAS        = 18;     
constexpr double BLOQUE_SEPARACION   = 4.0;
constexpr int    EXPLOSION_RADIO     = 1;      
constexpr int    EXPLOSION_GOLPES    = 2;      
constexpr int    EXPLOSION_VISIBLE_MS = 220;   
constexpr double BLOQUES_INICIO_Y    = 60.0;
constexpr double CAMPO_ANCHO         = 680.0;  

constexpr double BLOQUES_INICIO_X    = (ESCENA_ANCHO - CAMPO_ANCHO) / 2.0;


inline double anchoBloque(int columnas)
{
    return (CAMPO_ANCHO + BLOQUE_SEPARACION) / columnas - BLOQUE_SEPARACION;
}




constexpr double CAMPO_X_MIN         = BLOQUES_INICIO_X;
constexpr double CAMPO_X_MAX         = ESCENA_ANCHO - BLOQUES_INICIO_X;


constexpr double PALETA_ANCHO        = 100.0;
constexpr double PALETA_ALTO         = 14.0;
constexpr double PALETA_Y            = 540.0;
constexpr double PALETA_VELOCIDAD    = 12.0;  


constexpr double PELOTA_DIAMETRO       = 16.0;   


constexpr double PELOTA_DIAMETRO_VISUAL = 30.0;
<<<<<<< HEAD
constexpr double PELOTA_VELOCIDAD      = 6.0;   // velocidad por defecto (cada nivel puede cambiarla)
constexpr double PELOTA_ANGULO_INICIAL = FisicasConfig::ANGULO_INICIAL;  // grados respecto a la vertical
constexpr double PELOTA_ANGULO_MAX     = FisicasConfig::ANGULO_MAX_PALETA;  // angulo maximo al rebotar en el borde de la paleta
=======
constexpr double PELOTA_VELOCIDAD      = 6.0;   
constexpr double PELOTA_ANGULO_INICIAL = 25.0;  
constexpr double PELOTA_ANGULO_MAX     = 60.0;  
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
constexpr double PELOTA_INICIO_X       = ESCENA_ANCHO / 2.0 - PELOTA_DIAMETRO / 2.0;
constexpr double PELOTA_INICIO_Y       = 350.0;


constexpr int    POWERUP_DURACION_S      = 30;    
constexpr double POWERUP_PROBABILIDAD    = 0.12;  
constexpr int    POWERUP_ENFRIAMIENTO_MS = 5000;  
constexpr int    MENSAJE_MS              = 2200;  
constexpr double MENSAJE_X               = 12.0;  
constexpr double MENSAJE_Y               = 38.0;
constexpr double POWERUP_VELOCIDAD_CAIDA = 3.0;   
constexpr double POWERUP_ANCHO           = 44.0;
constexpr double POWERUP_ALTO            = 26.0;
constexpr int    MULTIPLICADOR_PUNTOS    = 2;     
constexpr double PALETA_FACTOR_GRANDE    = 2.0;   
constexpr double PALETA_FACTOR_CHICA     = 0.5;   
constexpr int    MULTIPELOTA_EXTRAS      = 4;     
constexpr int    LASER_GOLPES            = 2;     
constexpr int    LASER_VISIBLE_MS        = 120;   

constexpr double ICONO_ANCHO             = 72.0;
constexpr double ICONO_ALTO              = 22.0;
constexpr double ICONO_SEPARACION        = 4.0;
constexpr double ICONO_BORDE_DERECHO     = 792.0;
constexpr double ICONO_Y                 = 38.0;   


constexpr int    VIDAS_INICIALES    = 3;
constexpr int    PUNTOS_POR_BLOQUE  = 100;   












constexpr int    PUNTOS_POR_SEGUNDO_SOBRANTE     = 10;
constexpr int    PUNTOS_POR_VIDA_RESTANTE        = 1000;
constexpr double ESTRELLAS_FRACCION_TIEMPO_PERFECTO = 0.25;   
constexpr double ESTRELLAS_UMBRAL_2              = 0.85;
constexpr int    ESTRELLAS_MAX                   = 3;


constexpr bool        ESTRELLAS_USAR_IMAGEN      = false;
constexpr const char* ESTRELLA_LLENA_RUTA        = ":/images/starFull.png";
constexpr const char* ESTRELLA_VACIA_RUTA        = ":/images/starEmpty.png";


constexpr bool   PALETA_SIGUE_MOUSE = false; 




constexpr bool        EURODOLARES_USAR_ICONO = true;
constexpr const char* EURODOLARES_ICONO_RUTA = ":/images/euroDollar.png";
constexpr int         EURODOLARES_ICONO_ALTO = 76;     
constexpr const char* EURODOLARES_NOMBRE     = "EuroDolares";



constexpr double LIBRE_VELOCIDAD_INICIAL = 10.5;
constexpr double LIBRE_VELOCIDAD_POR_RACHA = 0.20;
constexpr double LIBRE_VELOCIDAD_MAXIMA = 14.0;
constexpr double LIBRE_ACELERACION = 1.045;
constexpr int LIBRE_PROB_REGENERADOR = 20; 
constexpr int LIBRE_PROB_REFORZADOR = 15;
constexpr int REGENERADOR_VIDA = 3;
constexpr int REGENERADOR_INTERVALO_MS = 2500;
constexpr int REFORZADOR_VIDA = 2;
constexpr int REFORZADOR_RADIO = 1;
constexpr int REFORZADOR_TOPE = 3;
constexpr int         LIBRE_EURODOLARES_POR_ESCENARIO = 50;




constexpr int         VERSION_DATOS = 2;


constexpr int ESQUEMA_FLECHAS = 0;     
constexpr int ESQUEMA_WASD    = 1;     


constexpr bool AUDIO_HABILITADO = true;   



constexpr bool AUDIO_DEPURAR = true;


constexpr int IDIOMA_ESPANOL = 0;
constexpr int IDIOMA_INGLES  = 1;









constexpr bool DEV_MODO_DISPONIBLE = true;
constexpr int  DEV_CLICS_TITULO    = 7;      
constexpr bool DEV_VIDAS_INFINITAS = true;   
constexpr bool DEV_TIEMPO_INFINITO = true;   
constexpr bool DEV_GUARDA_PROGRESO = false;  


constexpr int NIVEL_1 = 1;
constexpr int NIVEL_2 = 2;
constexpr int NIVEL_3 = 3;
constexpr int NIVEL_4 = 4;
constexpr int NIVEL_5 = 5;
constexpr int NIVEL_6 = 6;                   
constexpr int TOTAL_NIVELES       = 6;       
constexpr int NIVELES_DISPONIBLES = 6;       

constexpr int ACELERACION_CADA_S  = 15;      


inline const char* nombreNivel(int nivel)
{
    switch (nivel) {
    case 1:  return "Barrios bajos";
    case 2:  return "Alcantarillas";
    case 3:  return "Neo Jaragua";
    case 4:  return "Centro de la ciudad";
    case 5:  return "Corpo Plaza";
    case 6:  return "Torre Idi\xC3\xA1quez";   
    default: return "Nivel";
    }
}

inline const int estrellasParaNivel(int nivel){
    switch (nivel) {
    case 1:  return 0;
    case 2:  return 1;
    case 3:  return 3;
    case 4:  return 5;
    case 5:  return 7;
    case 6:  return 9;
    default: return 0;
    }
}



inline const char* fondoNivel(int nivel)
{
    switch (nivel) {
    case 1:  return ":/images/level1Screen.jpg";
    case 2:  return ":/images/level2Screen.jpg";
    case 3:  return ":/images/level3Screen.jpg";
    case 4:  return ":/images/level4Screen.jpg";
    case 5:  return ":/images/level5Screen.jpg";
    case 6:  return ":/images/level6Screen.jpg";
    default: return "";                      
    }
}

constexpr const char* FONDO_MODO_LIBRE = ":/images/libreScreen.jpg";

constexpr int FONDO_OSCURECER = 90;




















inline constexpr const char* MAPA_NIVEL_1[9] = {
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
    "NNNNNNNNN",
};


inline constexpr const char* MAPA_NIVEL_2[9] = {
    "RRRRRRRRRRRR",
    "NNNNNNNNNNNN",
    "NNNNNNNNNNNN",
    "NNNNNNNNNNNN",
    "NNNNRRRRNNNN",
    "NNNNNNNNNNNN",
    "NNNNNNNNNNNN",
    "NNNNNNNNNNNN",
    "RNNNNNNNNNNR",
};


inline constexpr const char* MAPA_NIVEL_3[8] = {
    "RRRRRRRRRRRR",
    ".NNNNNNNNNN.",    
    "NNXNNNNNNXNN",
    ".RRRRRRRRRR.",    
    "NNNNBBBBNNNN",
    ".NNNNNNNNNN.",    
    "RNRNRNRNRNRN",
    "XNNNNNNNNNNX",
};
inline constexpr const char* MOVIL_NIVEL_3 = "01010100";



inline constexpr const char* MAPA_NIVEL_4[9] = {
    "BBBBBBBBBBBB",
    ".NBBBBBBBBN.",    
    "NNXBBBBBBXNN",
    ".RBBRRRRBBR.",    
    "NNBBBBBBBBNN",
    ".NRBRBBRBRN.",    
    "RNRNBBBBNRNR",
    ".RNBBBBBBNR.",    
    "XRNNNNNNNNRX",
};
inline constexpr const char* MOVIL_NIVEL_4 = "010101010";





inline constexpr const char* MAPA_NIVEL_5[9] = {
    "RBEBBRRBBEBR",
    ".RBRBRRBRBR.",    
    ".BRRBRRBRRB.",    
    "RX.XXRRXX.XR",
    "R.BBXEEXBB.R",
    "BXX.XRRX.XXB",
    ".RBRREERBRR.",    
    ".BRRRBBRRRB.",    
    "RBRRBBBBRRBR",
};
inline constexpr const char* MOVIL_NIVEL_5 = "011000110";



inline constexpr const char* MAPA_NIVEL_6[9] = {
    "BBEBBRRBBRRBBEBB",
    ".BRBBRBBBBRBBRB.",    
    ".RBBRBBRRBBRBBR.",    
    "RBBRXX.XX.XXRBBR",
    "BRRB.BBEEBB.BRRB",
    "RBBRX.XXXX.XRBBR",
    ".BRBRBBBBBBRBRB.",    
    ".RBBRBBRRBBRBBR.",    
    "XRBBBRBEEBRBBBRX",
};
inline constexpr const char* MOVIL_NIVEL_6 = "011000110";

struct DatosNivel {
    int    tiempoS          = 360;               
    int    vidas            = VIDAS_INICIALES;   
    double velocidadPelota  = PELOTA_VELOCIDAD;  
    int    filas            = MAX_FILAS;         
    int    columnas         = MAX_COLUMNAS;
    double bloqueAlto       = 14.0;              
    int    eurodolares      = 0;                 
    double velocidadFilas   = 0.0;               
    double aceleracion      = 1.0;               
    double velocidadMaxima  = 0.0;               
    int    pesoMultipelota  = 0;                 
    const char* const *mapa = nullptr;           
    const char* filasMoviles = "";               
};


inline DatosNivel datosNivel(int nivel)
{
    DatosNivel d;
    switch (nivel) {
    case NIVEL_1:   
        d.tiempoS = 360;  d.velocidadPelota = 7.0;
        d.filas = 9;      d.columnas = 9;       d.bloqueAlto = 22.0;
        d.eurodolares = 1000;
        d.mapa = MAPA_NIVEL_1;
        break;
    case NIVEL_2:   
        d.tiempoS = 450;  d.velocidadPelota = 7.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 2000;
        d.mapa = MAPA_NIVEL_2;
        break;
    case NIVEL_3:   
        d.tiempoS = 480;  d.velocidadPelota = 8.0;
        d.filas = 8;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 3000;
        d.velocidadFilas = 1.2;
        d.aceleracion = 1.06;  d.velocidadMaxima = 11.0;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_3;  d.filasMoviles = MOVIL_NIVEL_3;
        break;
    case NIVEL_4:   
        d.tiempoS = 600;  d.velocidadPelota = 8.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 4000;
        d.velocidadFilas = 1.8;
        d.aceleracion = 1.07;  d.velocidadMaxima = 12.0;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_4;  d.filasMoviles = MOVIL_NIVEL_4;
        break;
    case NIVEL_5:   
        d.tiempoS = 600;  d.velocidadPelota = 8.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 5000;
        d.velocidadFilas = 1.8;
        d.aceleracion = 1.06;  d.velocidadMaxima = 11.5;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_5;  d.filasMoviles = MOVIL_NIVEL_5;
        break;
    case NIVEL_6:   
        d.tiempoS = 720;  d.velocidadPelota = 9.5;
        d.filas = 9;      d.columnas = 16;      d.bloqueAlto = 22.0;
        d.eurodolares = 10000;
        d.velocidadFilas = 2.0;
        d.aceleracion = 1.07;  d.velocidadMaxima = 13.0;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_6;  d.filasMoviles = MOVIL_NIVEL_6;
        break;
    default:
        break;
    }
    return d;
}


inline char celdaDeMapa(int nivel, int fila, int columna)
{
    DatosNivel d = datosNivel(nivel);
    if (!d.mapa || fila < 0 || fila >= d.filas || columna < 0 || columna >= d.columnas) {
        return '.';
    }
    const char *linea = d.mapa[fila];
    for (int i = 0; linea && i <= columna; ++i) {
        if (linea[i] == '\0') {
            return '.';              
        }
    }
    if (linea) { return linea[columna]; }
    return '.';
}



inline DatosNivel datosLibre(int racha)
{
    int etapa = racha;
    if (etapa < 0) { etapa = 0; }
    if (etapa > 20) { etapa = 20; }
    DatosNivel d = datosNivel(NIVEL_2);
    d.filas = 9;
    if (etapa == 0) { d.filas = 7; }
    else if (etapa < 3) { d.filas = 8; }
    d.velocidadPelota = LIBRE_VELOCIDAD_INICIAL + LIBRE_VELOCIDAD_POR_RACHA * etapa;
    if (d.velocidadPelota > LIBRE_VELOCIDAD_MAXIMA) d.velocidadPelota = LIBRE_VELOCIDAD_MAXIMA;
    d.velocidadMaxima = LIBRE_VELOCIDAD_MAXIMA;
    d.aceleracion = LIBRE_ACELERACION;
    d.velocidadFilas = 0.0;
    d.pesoMultipelota = 0;
    if (etapa >= 4) {
        d.velocidadFilas = 0.8 + 0.07 * etapa;
        d.pesoMultipelota = 4;
    }
    return d;
}

inline bool filaMovilLibre(int racha, int fila)
{
    return racha >= 4 && (fila == 1 || (racha >= 6 && fila == 5));
}


inline char celdaLibre(int racha, int fila, int columna)
{
    int etapa = racha;
    if (etapa < 0) { etapa = 0; }
    if (etapa > 20) { etapa = 20; }
    const bool movil = filaMovilLibre(racha, fila);
    if (movil && (columna == 0 || columna == 11)) return '.';
    
    if (etapa >= 3 && !movil && (fila == 2 || (etapa >= 7 && fila == 6))
        && (columna == 2 || columna == 9 || (etapa >= 10 && columna == 5))) return 'X';
    const int valor = (fila * 37 + columna * 19 + (racha % 100) * 23) % 100;
    if (etapa >= 5 && valor < 5) return 'E';
    int limiteBlindado = 0;
    if (etapa >= 2) { limiteBlindado = 10 + 2 * etapa; }
    int limiteReforzado = 0;
    if (etapa != 0) { limiteReforzado = 20 + etapa; }
    if (valor < limiteBlindado) return 'B';
    if (valor < limiteBlindado + limiteReforzado) return 'R';
    return 'N';
}


inline int bloquesDestructibles(int nivel)
{
    DatosNivel d = datosNivel(nivel);
    int cuenta = 0;
    for (int f = 0; f < d.filas; ++f) {
        for (int c = 0; c < d.columnas; ++c) {
            char letra = celdaDeMapa(nivel, f, c);
            if (letra != '.' && CatalogoBloques::datos(CatalogoBloques::desdeLetra(letra)).destructible) {
                ++cuenta;
            }
        }
    }
    return cuenta;
}


inline bool filaEsMovil(int nivel, int fila)
{
    DatosNivel d = datosNivel(nivel);
    for (int i = 0; d.filasMoviles && i <= fila; ++i) {
        if (d.filasMoviles[i] == '\0') {
            return false;
        }
    }
    return d.filasMoviles && fila >= 0 && d.filasMoviles[fila] == '1';
}
}

#endif 
