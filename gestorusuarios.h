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

// Resultado de cambiar la contrasena (>>> REPISA: un caso nuevo aqui, en cambiarClave() y en
// ConfigScreen::procesarCambioClave() para agregar otra regla)
enum class ResultadoCambioClave {
    Ok,
    UsuarioNoExiste,
    ClaveActualIncorrecta,
    ClaveNuevaInvalida,
    ClaveIgualALaActual,
    ErrorGuardado
};

// Resultado de cambiar el nombre de usuario
enum class ResultadoCambioNombre {
    Ok,
    UsuarioNoExiste,
    ClaveIncorrecta,
    NombreInvalido,
    IgualAlActual,
    NombreEnUso,
    ErrorGuardado
};

// Resultado de comprar una bola en la tienda
enum class ResultadoCompraBola {
    Ok,
    UsuarioNoExiste,
    BolaInvalida,
    YaLaTiene,
    SaldoInsuficiente,
    ErrorGuardado
};

// Una fila de la tabla de posiciones (ya ordenada por GestorUsuarios::obtenerRanking)
struct EntradaRanking {
    QString nombre;
    int niveles;        // niveles completados
    int puntos;         // suma de los mejores puntajes
    int tiempoS;        // suma de los mejores tiempos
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
    bool migrarDatos();     // bono retroactivo de EuroDolares para cuentas viejas; true si cambio algo
    enum class TipoLista { Puntajes, Tiempos, Estrellas };
    static void leerLista(const std::string &texto, Usuario *u, TipoLista tipo);
    bool guardar() const;

    static QString calcularHash(const QString &nombre, const QString &clave);
    static QString rutaPorDefecto();

public:
    GestorUsuarios();
    ~GestorUsuarios();


    GestorUsuarios(const GestorUsuarios&) = delete;
    GestorUsuarios& operator=(const GestorUsuarios&) = delete;

    ResultadoRegistro registrar(const QString &nombre, const QString &clave);
    bool validar(const QString &nombre, const QString &clave) const;

    // Cambia la contrasena del usuario (pide la actual para confirmar que es el dueno)
    ResultadoCambioClave cambiarClave(const QString &nombre, const QString &claveActual,
                                      const QString &claveNueva);

    // Cambia el nombre de usuario (pide la clave: el hash de la clave depende del nombre)
    ResultadoCambioNombre cambiarNombre(const QString &nombreActual, const QString &nombreNuevo,
                                        const QString &clave);

    // Elimina la cuenta por completo (nodo de la lista enlazada y linea del archivo)
    bool eliminarCuenta(const QString &nombre);

    // Suma de los mejores puntajes de todos los niveles (la "puntuacion" del perfil)
    int puntosTotales(const QString &nombre) const;

    bool existe(const QString &nombre) const;
    bool introLibreVista(const QString &nombre) const;
    bool marcarIntroLibreVista(const QString &nombre);
    bool historiaVista(const QString &nombre) const;
    bool marcarHistoriaVista(const QString &nombre);

    // Progreso por niveles (se guarda en el archivo de cada usuario)
    int nivelesCompletados(const QString &nombre) const;
    bool marcarNivelCompletado(const QString &nombre, int nivel);
    bool nivelDesbloqueado(const QString &nombre, int nivel) const;

    // EuroDolares del perfil (moneda del juego)
    int euroDolares(const QString &nombre) const;
    bool sumarEuroDolares(const QString &nombre, int cantidad);

    // Bolas (skins) de la tienda: compradas y equipada (se guardan en el archivo del usuario).
    // El precio sale de SkinBola::precio(). La Basica es gratis, siempre es suya y es la equipada por defecto.
    bool tieneBola(const QString &nombre, int indice) const;
    int bolaEquipada(const QString &nombre) const;                       // 0 = basica
    ResultadoCompraBola comprarBola(const QString &nombre, int indice);  // descuenta los EuroDolares; NO la equipa
    bool equiparBola(const QString &nombre, int indice);                 // solo si la tiene; equipar la 0 = "desequipar"

    // Controles de la paleta: Config::ESQUEMA_FLECHAS o Config::ESQUEMA_WASD
    int esquemaControles(const QString &nombre) const;
    bool setEsquemaControles(const QString &nombre, int esquema);

    // Records: guarda el puntaje, el tiempo y las estrellas (1 a 3) de un nivel ganado si mejoran los anteriores
    bool registrarResultado(const QString &nombre, int nivel, int puntos, int tiempoS, int estrellas = 0);

    // Estrellas del perfil: las mejores de cada nivel y la suma de todas
    int estrellasNivel(const QString &nombre, int nivel) const;
    int estrellasTotales(const QString &nombre) const;

    // Borra niveles, EuroDolares, puntajes, tiempos y bolas compradas del usuario (la cuenta se conserva)
    bool restablecerDatos(const QString &nombre);

    // Tabla de posiciones de TODOS los usuarios registrados, de mejor a peor.
    // Devuelve un arreglo creado con new[] (quien llama debe hacer delete[]); cuantos = tamano.
    EntradaRanking* obtenerRanking(int &cuantos) const;

    int cantidad() const { return total; }

    static bool nombreValido(const QString &nombre);
    static bool claveValida(const QString &clave);
};

#endif
