#ifndef CONFIGJUEGO_H
#define CONFIGJUEGO_H

// ============================================================
//  PANEL DE CONTROL DEL JUEGO
//  Todos los numeros "magicos" estan aqui. Para cambiar tamanos,
//  velocidades, vidas, puntos o tiempos, se cambia SOLO este archivo.
// ============================================================
#include "catalogobloques.h"
#include "configfisicas.h"

namespace Config {

// ---- Escena ----
constexpr int    ESCENA_ANCHO = 800;
constexpr int    ESCENA_ALTO  = 600;
constexpr int    FRAME_MS     = 16;          // ~60 cuadros por segundo

// ---- Ladrillos ----
// La grilla ocupa SIEMPRE el mismo ancho (CAMPO_ANCHO). Cada nivel decide cuantas
// filas y columnas tiene y que tan alto es cada ladrillo (ver DatosNivel mas abajo);
// el ancho de cada ladrillo se calcula solo con anchoBloque().
constexpr int    MAX_FILAS           = 9;      // tope de filas de cualquier nivel
constexpr int    MAX_COLUMNAS        = 18;     // tope de columnas de cualquier nivel
constexpr double BLOQUE_SEPARACION   = 4.0;
constexpr int    EXPLOSION_RADIO     = 1;      // ladrillo explosivo: alcance en celdas (1 = los 8 ladrillos pegados a el)
constexpr int    EXPLOSION_GOLPES    = 2;      // dano de la explosion a cada vecino, en golpes (2: rompe normales y reforzados; a un morado le deja 1)
constexpr int    EXPLOSION_VISIBLE_MS = 220;   // cuanto dura dibujado el destello de la explosion
constexpr double BLOQUES_INICIO_Y    = 60.0;
constexpr double CAMPO_ANCHO         = 680.0;  // ancho total de la grilla de ladrillos
// Centra la grilla horizontalmente
constexpr double BLOQUES_INICIO_X    = (ESCENA_ANCHO - CAMPO_ANCHO) / 2.0;

// Ancho de cada ladrillo para que N columnas llenen exactamente CAMPO_ANCHO
inline double anchoBloque(int columnas)
{
    return (CAMPO_ANCHO + BLOQUE_SEPARACION) / columnas - BLOQUE_SEPARACION;
}

// ---- Campo de juego: la pelota y la paleta solo se mueven entre los muros laterales.
// Los muros coinciden con los bordes de la grilla, asi la pelota no puede colarse
// por los costados hacia la parte de atras de los ladrillos.
constexpr double CAMPO_X_MIN         = BLOQUES_INICIO_X;
constexpr double CAMPO_X_MAX         = ESCENA_ANCHO - BLOQUES_INICIO_X;

// ---- Paleta ----
constexpr double PALETA_ANCHO        = 100.0;
constexpr double PALETA_ALTO         = 14.0;
constexpr double PALETA_Y            = 540.0;
constexpr double PALETA_VELOCIDAD    = 12.0;  // pixeles por cuadro (mas alto = mas agil)

// ---- Pelota ----
constexpr double PELOTA_DIAMETRO       = 16.0;   // tamano de la CAJA DE COLISION (hitbox): no tocar para no alterar la fisica
// >>> REPISA: tamano con el que se DIBUJA la skin. Solo es visual: la colision sigue usando PELOTA_DIAMETRO
// y la imagen se centra sobre el hitbox. Para agrandar o achicar la bola en pantalla, cambiar solo este numero.
constexpr double PELOTA_DIAMETRO_VISUAL = 30.0;
constexpr double PELOTA_VELOCIDAD      = 6.0;   // velocidad por defecto (cada nivel puede cambiarla)
constexpr double PELOTA_ANGULO_INICIAL = FisicasConfig::ANGULO_INICIAL;  // grados respecto a la vertical
constexpr double PELOTA_ANGULO_MAX     = FisicasConfig::ANGULO_MAX_PALETA;  // angulo maximo al rebotar en el borde de la paleta
constexpr double PELOTA_INICIO_X       = ESCENA_ANCHO / 2.0 - PELOTA_DIAMETRO / 2.0;
constexpr double PELOTA_INICIO_Y       = 350.0;

// ---- Power-ups (REPISA: tiempos, probabilidades y tamanos) ----
constexpr int    POWERUP_DURACION_S      = 30;    // duracion de los power-ups con tiempo
constexpr double POWERUP_PROBABILIDAD    = 0.12;  // probabilidad de soltar uno al romper un ladrillo
constexpr int    POWERUP_ENFRIAMIENTO_MS = 5000;  // minimo entre una caida y la siguiente
constexpr int    MENSAJE_MS              = 2200;  // cuanto dura el aviso "power-up obtenido"
constexpr double MENSAJE_X               = 12.0;  // esquina superior izquierda, bajo el HUD
constexpr double MENSAJE_Y               = 38.0;
constexpr double POWERUP_VELOCIDAD_CAIDA = 3.0;   // pixeles por cuadro
constexpr double POWERUP_ANCHO           = 44.0;
constexpr double POWERUP_ALTO            = 26.0;
constexpr int    MULTIPLICADOR_PUNTOS    = 2;     // power-up de puntos dobles
constexpr double PALETA_FACTOR_GRANDE    = 2.0;   // paleta grande = doble
constexpr double PALETA_FACTOR_CHICA     = 0.5;   // paleta chica = mitad
constexpr int    MULTIPELOTA_EXTRAS      = 4;     // pelotas extra (4 + la original = 5)
constexpr int    LASER_GOLPES            = 2;     // dano de un impacto de laser (en golpes): rompe normales y reforzados; a un blindado (3) le deja 1
constexpr int    LASER_VISIBLE_MS        = 120;   // cuanto dura dibujado el rayo rojo
// Iconos del HUD (fila bajo la barra superior, alineados a la derecha)
constexpr double ICONO_ANCHO             = 72.0;
constexpr double ICONO_ALTO              = 22.0;
constexpr double ICONO_SEPARACION        = 4.0;
constexpr double ICONO_BORDE_DERECHO     = 792.0;
constexpr double ICONO_Y                 = 38.0;   // debajo de la barra del HUD, encima de los ladrillos

// ---- Reglas de la partida ----
constexpr int    VIDAS_INICIALES    = 3;
constexpr int    PUNTOS_POR_BLOQUE  = 100;   // puntos al DESTRUIR un ladrillo

// ---- Calificacion por ESTRELLAS (REPISA) ----
// Puntaje final del nivel = puntos de ladrillos + bono de tiempo + bono de vidas.
//   bono de tiempo = segundos que SOBRAN al ganar x PUNTOS_POR_SEGUNDO_SOBRANTE
//   bono de vidas  = vidas que quedan al ganar (maximo las iniciales) x PUNTOS_POR_VIDA_RESTANTE
// PUNTUACION PERFECTA (3 estrellas) = todos los ladrillos + que sobre al menos
// ESTRELLAS_FRACCION_TIEMPO_PERFECTO del tiempo del nivel + ninguna vida perdida.
// Para las estrellas cada parte cuenta como maximo su valor perfecto (asi ser muy rapido
// o usar puntos dobles no compensa una vida perdida).
//   3 estrellas: puntuacion perfecta (100%)
//   2 estrellas: al menos ESTRELLAS_UMBRAL_2 de la perfecta
//   1 estrella:  cualquier victoria
constexpr int    PUNTOS_POR_SEGUNDO_SOBRANTE     = 10;
constexpr int    PUNTOS_POR_VIDA_RESTANTE        = 1000;
constexpr double ESTRELLAS_FRACCION_TIEMPO_PERFECTO = 0.25;   // 1/4 del tiempo del nivel
constexpr double ESTRELLAS_UMBRAL_2              = 0.85;
constexpr int    ESTRELLAS_MAX                   = 3;
// INTERRUPTOR DE IMAGEN: false = estrellas dibujadas con formas basicas (poligono);
// true = usa las dos imagenes de abajo (agregarlas a resources.qrc).
constexpr bool        ESTRELLAS_USAR_IMAGEN      = false;
constexpr const char* ESTRELLA_LLENA_RUTA        = ":/images/starFull.png";
constexpr const char* ESTRELLA_VACIA_RUTA        = ":/images/starEmpty.png";

// ---- INTERRUPTORES (activar/desactivar funciones) ----
constexpr bool   PALETA_SIGUE_MOUSE = false; // true: la paleta tambien sigue al mouse

// ---- EuroDolares (moneda del juego, para la futura tienda de cosmeticos) ----
// INTERRUPTOR DEL ICONO: true = la pantalla de victoria muestra el logo (images/euroDollar.png,
// ya esta en resources.qrc); false = muestra solo el texto "EuroDolares".
constexpr bool        EURODOLARES_USAR_ICONO = true;
constexpr const char* EURODOLARES_ICONO_RUTA = ":/images/euroDollar.png";
constexpr int         EURODOLARES_ICONO_ALTO = 76;     // alto del icono en pixeles (pantalla de victoria)
constexpr const char* EURODOLARES_NOMBRE     = "EuroDolares";
// MODO LIBRE (boton del mapa): partida sin fin, vidas y tiempo infinitos, para farmear.
// Cada escenario completado en racha suma esta cantidad.
// REPISA: dificultad y bloques especiales (solo aparecen automaticamente en libre).
constexpr double LIBRE_VELOCIDAD_INICIAL = 10.5;
constexpr double LIBRE_VELOCIDAD_POR_RACHA = 0.20;
constexpr double LIBRE_VELOCIDAD_MAXIMA = 14.0;
constexpr double LIBRE_ACELERACION = 1.045;
constexpr int LIBRE_PROB_REGENERADOR = 20; // porcentaje por celda normal
constexpr int LIBRE_PROB_REFORZADOR = 15;
constexpr int REGENERADOR_VIDA = 3;
constexpr int REGENERADOR_INTERVALO_MS = 2500;
constexpr int REFORZADOR_VIDA = 2;
constexpr int REFORZADOR_RADIO = 1;
constexpr int REFORZADOR_TOPE = 3;
constexpr int         LIBRE_EURODOLARES_POR_ESCENARIO = 50;
// >>> REPISA DE MIGRACION: version del formato de datos del usuario (columna 12 de usuarios.txt).
// Los usuarios guardados con una version menor reciben UNA sola vez, al abrir el juego, los EuroDolares
// de los premios actuales de todos los niveles que ya tenian completados (ver GestorUsuarios::migrarDatos).
// Para volver a dar un bono retroactivo en el futuro: subir este numero y ajustar migrarDatos().
constexpr int         VERSION_DATOS = 2;

// ---- Controles de la paleta (se elige en Configuracion, por usuario) ----
constexpr int ESQUEMA_FLECHAS = 0;     // flechas izquierda / derecha
constexpr int ESQUEMA_WASD    = 1;     // teclas A / D

// ---- Audio ----
constexpr bool AUDIO_HABILITADO = true;   // false: el juego no reproduce musica (sin tocar nada mas)
// true: el audio escribe mensajes "[Audio] ..." en la ventana "Salida de la aplicacion" de Qt Creator
// (que carpeta de sounds encontro, que cancion carga, errores del reproductor, dispositivo de salida).
// Es lo primero que hay que mirar si "no suena nada". Los ERRORES siempre se escriben, esto solo agrega el detalle.
constexpr bool AUDIO_DEPURAR = true;

// ---- Idioma (por ahora solo se elige en Configuracion; el juego aun no se traduce) ----
constexpr int IDIOMA_ESPANOL = 0;
constexpr int IDIOMA_INGLES  = 1;

// ---- MODO DESARROLLADOR (solo para pruebas) ----
// Se activa con una maniobra secreta en la pantalla de Configuracion (ver
// ConfigScreen::mousePressEvent). >>> PONER EN false ANTES DE ENTREGAR: asi el modo
// no existe en el programa final y ningun usuario puede activarlo.
// Que hace el modo cuando esta activo:
//   - todos los niveles hechos quedan abiertos en el mapa
//   - los niveles se juegan COMPLETOS (con todos sus ladrillos)
//   - tecla P = pasar el nivel al instante
constexpr bool DEV_MODO_DISPONIBLE = true;
constexpr int  DEV_CLICS_TITULO    = 7;      // clics seguidos sobre el titulo para activarlo
constexpr bool DEV_VIDAS_INFINITAS = true;   // true: al caer la pelota no se pierde ninguna vida
constexpr bool DEV_TIEMPO_INFINITO = true;   // true: el cronometro llega a 00:00 y NO se pierde
constexpr bool DEV_GUARDA_PROGRESO = false;  // false: en modo dev no se guardan niveles, records ni EuroDolares

// ---- Niveles ----
constexpr int NIVEL_1 = 1;
constexpr int NIVEL_2 = 2;
constexpr int NIVEL_3 = 3;
constexpr int NIVEL_4 = 4;
constexpr int NIVEL_5 = 5;
constexpr int NIVEL_6 = 6;                   // nivel FINAL: al ganarlo sale la pantalla de ending
constexpr int TOTAL_NIVELES       = 6;       // los que aparecen en el mapa
constexpr int NIVELES_DISPONIBLES = 6;       // cuantos niveles estan hechos (el mapa bloquea el resto)

constexpr int ACELERACION_CADA_S  = 15;      // nivel con aceleracion: cada cuantos segundos sube la velocidad

// Nombre de cada nivel (se muestra en el mapa, el HUD, la pausa y la victoria)
inline const char* nombreNivel(int nivel)
{
    switch (nivel) {
    case 1:  return "Barrios bajos";
    case 2:  return "Alcantarillas";
    case 3:  return "Neo Jaragua";
    case 4:  return "Centro de la ciudad";
    case 5:  return "Corpo Plaza";
    case 6:  return "Torre Idi\xC3\xA1quez";   // UTF-8: "Torre Idiáquez"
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

// >>> REPISA DE FONDOS: imagen de fondo de cada nivel durante la partida
// (las imagenes estan en resources.qrc). Para cambiar el fondo de un nivel, se cambia su linea.
inline const char* fondoNivel(int nivel)
{
    switch (nivel) {
    case 1:  return ":/images/level1Screen.jpg";
    case 2:  return ":/images/level2Screen.jpg";
    case 3:  return ":/images/level3Screen.jpg";
    case 4:  return ":/images/level4Screen.jpg";
    case 5:  return ":/images/level5Screen.jpg";
    case 6:  return ":/images/level6Screen.jpg";
    default: return "";                      // sin imagen: se usa el color liso oscuro
    }
}
// Fondo del MODO LIBRE (el mismo para todos los escenarios del ciclo). Para cambiarlo, cambiar esta linea.
constexpr const char* FONDO_MODO_LIBRE = ":/images/libreScreen.jpg";
// Que tanto se oscurece el fondo para que ladrillos y pelota se vean bien (0 = nada, 255 = negro)
constexpr int FONDO_OSCURECER = 90;

// ============================================================
//  >>> REPISA DE NIVELES
//  Cada nivel es un DIBUJO de ladrillos (una letra por ladrillo) + unos numeros.
//  Para modificar un nivel: se cambian letras del dibujo o numeros de datosNivel().
//  Para crear el nivel 5: un dibujo nuevo, su case en datosNivel() y subir
//  NIVELES_DISPONIBLES. No hay que tocar motorjuego.cpp.
//
//  LEYENDA DEL DIBUJO
//     N = normal (1 golpe)        R = reforzado (2 golpes)
//     B = blindado (3 golpes)     X = indestructible (metal)
//     E = explosivo (2 golpes; al romperse le da 2 golpes de dano a los ladrillos pegados a el)
//     . = vacio (no hay ladrillo)
//  El dibujo debe tener tantas filas como "filas" y tantas letras por fila como "columnas".
//
//  FILAS MOVILES: un texto con un caracter por fila: '1' = esa fila se desplaza, '0' = quieta.
//  Una fila movil debe tener '.' en su primera y ultima columna (por ahi se desliza).
// ============================================================

// Nivel 1: muro estandar, 9 x 9, todo normal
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

// Nivel 2: muro blindado, 9 x 12. Pocos reforzados: el techo y un nucleo en el centro.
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

// Nivel 3: Neo Jaragua, 8 x 12. Filas 1, 3 y 5 moviles.
inline constexpr const char* MAPA_NIVEL_3[8] = {
    "RRRRRRRRRRRR",
    ".NNNNNNNNNN.",    // movil
    "NNXNNNNNNXNN",
    ".RRRRRRRRRR.",    // movil
    "NNNNBBBBNNNN",
    ".NNNNNNNNNN.",    // movil
    "RNRNRNRNRNRN",
    "XNNNNNNNNNNX",
};
inline constexpr const char* MOVIL_NIVEL_3 = "01010100";

// Nivel 4: Centro de la ciudad, 9 x 12. 4 filas moviles (mas rapidas) y MUCHOS ladrillos
// blindados (morados, 3 golpes): casi la mitad del muro. La pelota acelera mas que en el 3.
inline constexpr const char* MAPA_NIVEL_4[9] = {
    "BBBBBBBBBBBB",
    ".NBBBBBBBBN.",    // movil
    "NNXBBBBBBXNN",
    ".RBBRRRRBBR.",    // movil
    "NNBBBBBBBBNN",
    ".NRBRBBRBRN.",    // movil
    "RNRNBBBBNRNR",
    ".RNBBBBBBNR.",    // movil
    "XRNNNNNNNNRX",
};
inline constexpr const char* MOVIL_NIVEL_4 = "010101010";

// Nivel 5: Corpo Plaza, 9 x 12. Dos NIDOS pequenos de indestructibles (X), cada uno con 3 entradas
// (arriba, de costado y abajo) y ladrillos adentro. Filas 1, 2, 6 y 7 moviles (solo con ladrillos
// destructibles, asi los nidos quedan quietos). Los explosivos (E) rompen los ladrillos pegados a ellos.
// Sin ladrillos grises (N): solo azules (R, 2 golpes) y morados (B, 3 golpes), igual que el nivel 6.
inline constexpr const char* MAPA_NIVEL_5[9] = {
    "RBEBBRRBBEBR",
    ".RBRBRRBRBR.",    // movil
    ".BRRBRRBRRB.",    // movil
    "RX.XXRRXX.XR",
    "R.BBXEEXBB.R",
    "BXX.XRRX.XXB",
    ".RBRREERBRR.",    // movil
    ".BRRRBBRRRB.",    // movil
    "RBRRBBBBRRBR",
};
inline constexpr const char* MOVIL_NIVEL_5 = "011000110";

// Nivel 6: Torre Idiaquez (final), 9 x 16. Un nido grande de indestructibles (X) con 6 entradas y
// un nucleo de morados con explosivos en el centro. Filas 1, 2, 6 y 7 moviles, mas rapidas.
inline constexpr const char* MAPA_NIVEL_6[9] = {
    "BBEBBRRBBRRBBEBB",
    ".BRBBRBBBBRBBRB.",    // movil
    ".RBBRBBRRBBRBBR.",    // movil
    "RBBRXX.XX.XXRBBR",
    "BRRB.BBEEBB.BRRB",
    "RBBRX.XXXX.XRBBR",
    ".BRBRBBBBBBRBRB.",    // movil
    ".RBBRBBRRBBRBBR.",    // movil
    "XRBBBRBEEBRBBBRX",
};
inline constexpr const char* MOVIL_NIVEL_6 = "011000110";

struct DatosNivel {
    int    tiempoS          = 360;               // segundos que tiene el jugador
    int    vidas            = VIDAS_INICIALES;   // vidas al empezar
    double velocidadPelota  = PELOTA_VELOCIDAD;  // pixeles por cuadro
    int    filas            = MAX_FILAS;         // tamano de la grilla de ladrillos
    int    columnas         = MAX_COLUMNAS;
    double bloqueAlto       = 14.0;              // alto de cada ladrillo (el ancho sale de columnas)
    int    eurodolares      = 0;                 // premio por ganar el nivel
    double velocidadFilas   = 0.0;               // px por cuadro de las filas moviles (0 = ladrillos quietos)
    double aceleracion      = 1.0;               // multiplicador de la pelota cada ACELERACION_CADA_S (1 = nunca)
    double velocidadMaxima  = 0.0;               // tope de velocidad al acelerar
    int    pesoMultipelota  = 0;                 // peso EXTRA del power-up Multipelota (mas = cae mas seguido)
    const char* const *mapa = nullptr;           // dibujo de ladrillos (ver leyenda arriba)
    const char* filasMoviles = "";               // '1' = fila movil (ver arriba)
};

// >>> REPISA DE NIVELES (numeros): tiempo, velocidades, tamano y premio de cada nivel.
inline DatosNivel datosNivel(int nivel)
{
    DatosNivel d;
    switch (nivel) {
    case NIVEL_1:   // Barrios bajos: 9 x 9 = 81 ladrillos grandes
        d.tiempoS = 360;  d.velocidadPelota = 7.0;
        d.filas = 9;      d.columnas = 9;       d.bloqueAlto = 22.0;
        d.eurodolares = 1000;
        d.mapa = MAPA_NIVEL_1;
        break;
    case NIVEL_2:   // Alcantarillas: muro blindado, 12 x 9 = 108 ladrillos (pocos reforzados)
        d.tiempoS = 450;  d.velocidadPelota = 7.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 2000;
        d.mapa = MAPA_NIVEL_2;
        break;
    case NIVEL_3:   // Neo Jaragua: filas moviles + aceleracion + mas multipelota
        d.tiempoS = 480;  d.velocidadPelota = 8.0;
        d.filas = 8;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 3000;
        d.velocidadFilas = 1.2;
        d.aceleracion = 1.06;  d.velocidadMaxima = 11.0;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_3;  d.filasMoviles = MOVIL_NIVEL_3;
        break;
    case NIVEL_4:   // Centro de la ciudad: 4 filas moviles + muchos blindados (morados), mas rapido que el 3
        d.tiempoS = 600;  d.velocidadPelota = 8.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 4000;
        d.velocidadFilas = 1.8;
        d.aceleracion = 1.07;  d.velocidadMaxima = 12.0;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_4;  d.filasMoviles = MOVIL_NIVEL_4;
        break;
    case NIVEL_5:   // Corpo Plaza: dos nidos de metal con varias entradas + explosivos + filas moviles
        d.tiempoS = 600;  d.velocidadPelota = 8.5;
        d.filas = 9;      d.columnas = 12;      d.bloqueAlto = 22.0;
        d.eurodolares = 5000;
        d.velocidadFilas = 1.8;
        d.aceleracion = 1.06;  d.velocidadMaxima = 11.5;
        d.pesoMultipelota = 4;
        d.mapa = MAPA_NIVEL_5;  d.filasMoviles = MOVIL_NIVEL_5;
        break;
    case NIVEL_6:   // Torre Idiaquez (final): nido de metal con 6 entradas + filas moviles, la mas rapida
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

// Letra del dibujo en esa celda ('.' si la celda esta fuera del dibujo o no tiene ladrillo)
inline char celdaDeMapa(int nivel, int fila, int columna)
{
    DatosNivel d = datosNivel(nivel);
    if (!d.mapa || fila < 0 || fila >= d.filas || columna < 0 || columna >= d.columnas) {
        return '.';
    }
    const char *linea = d.mapa[fila];
    for (int i = 0; linea && i <= columna; ++i) {
        if (linea[i] == '\0') {
            return '.';              // la fila del dibujo es mas corta que "columnas"
        }
    }
    if (linea) { return linea[columna]; }
    return '.';
}

// Modo libre: la dificultad depende de la racha, no de la campaña.
// Racha 0 = ronda 1. Los topes mantienen la fisica dentro de velocidades jugables.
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

// Patron reproducible por ronda: no usa contenedores ni cambia al reintentar.
inline char celdaLibre(int racha, int fila, int columna)
{
    int etapa = racha;
    if (etapa < 0) { etapa = 0; }
    if (etapa > 20) { etapa = 20; }
    const bool movil = filaMovilLibre(racha, fila);
    if (movil && (columna == 0 || columna == 11)) return '.';
    // Obstaculos aislados, nunca una pared cerrada ni una fila movil.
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

// Cuantos ladrillos hay que romper para ganar el nivel (todos menos los indestructibles 'X')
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

// true si esa fila se desplaza de lado a lado en ese nivel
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

#endif // CONFIGJUEGO_H
