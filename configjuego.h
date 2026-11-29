#ifndef CONFIGJUEGO_H
#define CONFIGJUEGO_H

// ============================================================
//  PANEL DE CONTROL DEL JUEGO
//  Todos los numeros "magicos" estan aqui. Para cambiar tamanos,
//  velocidades, vidas, puntos o tiempos, se cambia SOLO este archivo.
// ============================================================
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
    constexpr double PELOTA_DIAMETRO       = 16.0;
    constexpr double PELOTA_VELOCIDAD      = 6.0;   // velocidad por defecto (cada nivel puede cambiarla)
    constexpr double PELOTA_ANGULO_INICIAL = 25.0;  // grados respecto a la vertical
    constexpr double PELOTA_ANGULO_MAX     = 60.0;  // angulo maximo al rebotar en el borde de la paleta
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
    constexpr int    LASER_GOLPES_REFORZADO  = 2;     // golpes que el laser da a un reforzado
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

    // ---- INTERRUPTORES (activar/desactivar funciones) ----
    constexpr bool   PALETA_SIGUE_MOUSE = false; // true: la paleta tambien sigue al mouse

    // ---- EuroDolares (moneda del juego, para la futura tienda de cosmeticos) ----
    // INTERRUPTOR DEL ICONO: de momento no hay imagen, asi que se muestra el texto
    // "EuroDolares". Cuando exista el icono:
    //   1) copiar la imagen a la carpeta images/ (ej. images/eurodolar.png)
    //   2) agregar <file>images/eurodolar.png</file> en resources.qrc
    //   3) poner EURODOLARES_USAR_ICONO = true (y ajustar la ruta si el nombre es otro)
    // Con eso el icono reemplaza al texto en el menu y en la pantalla de victoria.
    constexpr bool        EURODOLARES_USAR_ICONO = false;
    constexpr const char* EURODOLARES_ICONO_RUTA = ":/images/eurodolar.png";
    constexpr int         EURODOLARES_ICONO_ALTO = 22;     // alto del icono en pixeles
    constexpr const char* EURODOLARES_NOMBRE     = "EuroDolares";

    // ---- Niveles ----
    constexpr int NIVEL_1 = 1;
    constexpr int NIVEL_2 = 2;
    constexpr int NIVEL_3 = 3;
    constexpr int TOTAL_NIVELES       = 6;       // los que aparecen en el mapa
    constexpr int NIVELES_DISPONIBLES = 3;       // cuantos niveles estan hechos (el mapa bloquea el resto)

    constexpr int ACELERACION_CADA_S  = 15;      // nivel con aceleracion: cada cuantos segundos sube la velocidad

    // Nombre de cada nivel (se muestra en el mapa, el HUD, la pausa y la victoria)
    inline const char* nombreNivel(int nivel)
    {
        switch (nivel) {
        case 1:  return "Barrios bajos";
        case 2:  return "Alcantarillas";
        case 3:  return "Centro de la ciudad";
        case 4:  return "Neo Jaragua";
        case 5:  return "Corpo Plaza";
        case 6:  return "Torre Idi\xC3\xA1quez";   // UTF-8: "Torre Idiáquez"
        default: return "Nivel";
        }
    }

    // >>> REPISA DE NIVELES: datos que cambian de un nivel a otro.
    // Para agregar el nivel 4: un case nuevo aqui, otro en MotorJuego::tipoParaCelda()
    // (y celdaVacia()/filaMovil() si lo necesita), y subir NIVELES_DISPONIBLES.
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
    };

    inline DatosNivel datosNivel(int nivel)
    {
        DatosNivel d;
        switch (nivel) {
        case NIVEL_1:   // Barrios bajos: 9 x 9 = 81 ladrillos grandes (antes eran 162 pequenos)
            d.tiempoS = 360;  d.velocidadPelota = 7.0;
            d.filas = 9;      d.columnas = 9;       d.bloqueAlto = 22.0;
            d.eurodolares = 50;
            break;
        case NIVEL_2:   // Alcantarillas: muro blindado
            d.tiempoS = 420;  d.velocidadPelota = 8.0;
            d.filas = 9;      d.columnas = 18;      d.bloqueAlto = 14.0;
            d.eurodolares = 100;
            break;
        case NIVEL_3:   // Centro de la ciudad: filas moviles + aceleracion + mas multipelota
            d.tiempoS = 480;  d.velocidadPelota = 8.0;
            d.filas = 8;      d.columnas = 12;      d.bloqueAlto = 22.0;
            d.eurodolares = 150;
            d.velocidadFilas = 1.2;
            d.aceleracion = 1.06;  d.velocidadMaxima = 11.0;
            d.pesoMultipelota = 4;
            break;
        default:
            break;
        }
        return d;
    }
}

#endif // CONFIGJUEGO_H
