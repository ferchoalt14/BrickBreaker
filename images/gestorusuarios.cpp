#include "gestorusuarios.h"

#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QStandardPaths>

#include <filesystem>
#include <fstream>
#include <string>

GestorUsuarios::GestorUsuarios()
    : cabeza(nullptr), cola(nullptr), total(0), rutaArchivo(rutaPorDefecto())
{
    cargar();
}

GestorUsuarios::~GestorUsuarios()
{
    liberar();
}


QString GestorUsuarios::rutaPorDefecto()
{
    QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return carpeta + "/usuarios.txt";
}

bool GestorUsuarios::nombreValido(const QString &nombre)
{

    static const QRegularExpression patron("^[A-Za-z0-9_]{3,16}$");
    return patron.match(nombre).hasMatch();
}

bool GestorUsuarios::claveValida(const QString &clave)
{
    // El ';' separa las columnas de usuarios.txt y cada linea es un usuario
    return clave.length() >= 4 && clave.length() <= 32
           && !clave.contains(';') && !clave.contains('\n') && !clave.contains('\r');
}

Usuario* GestorUsuarios::buscar(const QString &nombre) const
{
    Usuario *actual = cabeza;
    while (actual != nullptr) {
        if (QString::compare(actual->getNombre(), nombre, Qt::CaseInsensitive) == 0) {
            return actual;
        }
        actual = actual->getSiguiente();
    }
    return nullptr;
}

void GestorUsuarios::agregarAlFinal(Usuario *nuevo)
{
    if (cabeza == nullptr) {
        cabeza = nuevo;
        cola = nuevo;
    } else {
        cola->setSiguiente(nuevo);
        cola = nuevo;
    }
    ++total;
}

void GestorUsuarios::liberar()
{
    Usuario *actual = cabeza;
    while (actual != nullptr) {
        Usuario *siguiente = actual->getSiguiente();
        delete actual;
        actual = siguiente;
    }
    cabeza = nullptr;
    cola = nullptr;
    total = 0;
}


// Lee una lista "a,b,c,..." (una cifra por nivel) y la guarda en los records del usuario.
// tipo: mejores puntajes, mejores tiempos o mejores estrellas.
void GestorUsuarios::leerLista(const std::string &texto, Usuario *u, TipoLista tipo)
{
    std::size_t inicio = 0;
    for (int nivel = 1; nivel <= Config::TOTAL_NIVELES; ++nivel) {
        std::size_t pos = texto.find(',', inicio);
        std::string cifra = texto.substr(inicio, pos - inicio);
        if ((pos == std::string::npos)) {
            cifra = texto.substr(inicio);
        }
        int valor = QString::fromStdString(cifra).toInt();
        if (valor < 0) {
            valor = 0;
        }
        switch (tipo) {
        case TipoLista::Puntajes:  u->setMejorPuntaje(nivel, valor); break;
        case TipoLista::Tiempos:   u->setMejorTiempoS(nivel, valor); break;
        case TipoLista::Estrellas: u->setMejoresEstrellas(nivel, valor); break;
        }
        if (pos == std::string::npos) {
            break;
        }
        inicio = pos + 1;
    }
}

void GestorUsuarios::cargar()
{
    std::ifstream archivo{std::filesystem::path(rutaArchivo.toStdWString())};
    if (!archivo.is_open()) {
        return;
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        // Formato: nombre;clave;historiaVista;nivelesCompletados;euroDolares;controles;puntajes;tiempos;estrellas;bolasCompradas;bolaEquipada;versionDatos;introLibreVista
        // "puntajes", "tiempos" y "estrellas" son listas separadas por coma (una cifra por nivel).
        // "bolasCompradas" tiene un caracter por bola ('1' = la tiene, '0' = no) y "bolaEquipada" es un indice.
        // (las columnas despues de la clave son opcionales: asi se leen archivos viejos)
        std::string campos[13];
        int cantidadCampos = 0;
        std::size_t inicio = 0;
        while (cantidadCampos < 13) {
            std::size_t pos = linea.find(';', inicio);
            if (pos == std::string::npos) {
                campos[cantidadCampos++] = linea.substr(inicio);
                break;
            }
            campos[cantidadCampos++] = linea.substr(inicio, pos - inicio);
            inicio = pos + 1;
        }
        if (cantidadCampos < 2 || campos[0].empty() || campos[1].empty()) {
            continue;   // linea danada, se ignora
        }

        QString nombre = QString::fromStdString(campos[0]);
        QString clave = QString::fromStdString(campos[1]);
        bool vista = (cantidadCampos >= 3 && campos[2] == "1");
        int niveles = 0;
        if ((cantidadCampos >= 4)) {
            niveles = QString::fromStdString(campos[3]).toInt();
        }
        int euros = 0;
        if ((cantidadCampos >= 5)) {
            euros = QString::fromStdString(campos[4]).toInt();
        }

        if (buscar(nombre) == nullptr) {
            Usuario *nuevo = new Usuario(nombre, clave, vista, niveles, euros);
            if (cantidadCampos >= 6) {
                if (QString::fromStdString(campos[5]).toInt() == Config::ESQUEMA_WASD) {
                    nuevo->setEsquemaControles(Config::ESQUEMA_WASD);
                } else {
                    nuevo->setEsquemaControles(Config::ESQUEMA_FLECHAS);
                }
            }
            if (cantidadCampos >= 7) {
                leerLista(campos[6], nuevo, TipoLista::Puntajes);
            }
            if (cantidadCampos >= 8) {
                leerLista(campos[7], nuevo, TipoLista::Tiempos);
            }
            if (cantidadCampos >= 9) {
                leerLista(campos[8], nuevo, TipoLista::Estrellas);
            }
            if (cantidadCampos >= 10) {
                for (int i = 0; i < SkinBola::TOTAL && i < static_cast<int>(campos[9].size()); ++i) {
                    if (campos[9][i] == '1') {
                        nuevo->agregarBola(i);                                          // primero las compradas...
                    }
                }
            }
            if (cantidadCampos >= 11) {
                nuevo->setBolaEquipada(QString::fromStdString(campos[10]).toInt());     // ...y luego la equipada
            }
            // Archivo viejo (sin la columna de version): version 0, para que migrarDatos() lo ponga al dia
            if (cantidadCampos >= 12) {
                nuevo->setVersionDatos(QString::fromStdString(campos[11]).toInt());
            } else {
                nuevo->setVersionDatos(0);
            }
            nuevo->setIntroLibreVista(cantidadCampos >= 13 && campos[12] == "1");
            agregarAlFinal(nuevo);
        }
    }

    // Cuentas guardadas con un formato anterior: se ponen al dia y, si cambio algo, se vuelve a guardar
    if (migrarDatos()) {
        guardar();
    }
}

// >>> REPISA DE MIGRACION: bono retroactivo de EuroDolares.
// Para cada usuario con version de datos menor a Config::VERSION_DATOS se SUMAN a sus EuroDolares los
// premios actuales (Config::datosNivel(n).eurodolares) de todos los niveles que ya tenia completados
// (del 1 hasta nivelesCompletados: los niveles se desbloquean en orden). Despues se marca la cuenta con
// la version actual, asi el bono se da UNA sola vez. Lo que ya habia ganado antes no se toca.
// Devuelve true si se modifico alguna cuenta (para guardar el archivo).
bool GestorUsuarios::migrarDatos()
{
    bool huboCambios = false;
    for (Usuario *u = cabeza; u != nullptr; u = u->getSiguiente()) {
        if (u->getVersionDatos() >= Config::VERSION_DATOS) {
            continue;
        }
        const int hasta = qMin(u->getNivelesCompletados(), Config::TOTAL_NIVELES);
        int bono = 0;
        for (int nivel = 1; nivel <= hasta; ++nivel) {
            bono += Config::datosNivel(nivel).eurodolares;
        }
        u->setEuroDolares(u->getEuroDolares() + bono);
        u->setVersionDatos(Config::VERSION_DATOS);
        huboCambios = true;
    }
    return huboCambios;
}

bool GestorUsuarios::guardar() const
{
    QDir().mkpath(QFileInfo(rutaArchivo).absolutePath());

    std::ofstream archivo{std::filesystem::path(rutaArchivo.toStdWString()),
                          std::ios::out | std::ios::trunc};
    if (!archivo.is_open()) {
        return false;
    }

    Usuario *actual = cabeza;
    while (actual != nullptr) {
        archivo << actual->getNombre().toStdString() << ';'
                << actual->getClave().toStdString() << ';'
                << static_cast<int>(actual->getHistoriaVista()) << ';'
                << actual->getNivelesCompletados() << ';'
                << actual->getEuroDolares() << ';'
                << actual->getEsquemaControles() << ';';
        for (int nivel = 1; nivel <= Config::TOTAL_NIVELES; ++nivel) {
            archivo << actual->getMejorPuntaje(nivel);
            if (nivel < Config::TOTAL_NIVELES) { archivo << ','; }
            else { archivo << ';'; }
        }
        for (int nivel = 1; nivel <= Config::TOTAL_NIVELES; ++nivel) {
            archivo << actual->getMejorTiempoS(nivel);
            if (nivel < Config::TOTAL_NIVELES) { archivo << ','; }
            else { archivo << ';'; }
        }
        for (int nivel = 1; nivel <= Config::TOTAL_NIVELES; ++nivel) {
            archivo << actual->getMejoresEstrellas(nivel);
            if (nivel < Config::TOTAL_NIVELES) { archivo << ','; }
            else { archivo << ';'; }
        }
        for (int i = 0; i < SkinBola::TOTAL; ++i) {
            archivo << static_cast<int>(actual->tieneBola(i));
        }
        archivo << ';' << actual->getBolaEquipada() << ';'
                << actual->getVersionDatos() << ';' << static_cast<int>(actual->getIntroLibreVista()) << '\n';
        actual = actual->getSiguiente();
    }
    archivo.flush();
    return archivo.good();
}

ResultadoRegistro GestorUsuarios::registrar(const QString &nombre, const QString &clave)
{
    if (!nombreValido(nombre)) {
        return ResultadoRegistro::NombreInvalido;
    }
    if (!claveValida(clave)) {
        return ResultadoRegistro::ClaveInvalida;
    }
    if (buscar(nombre) != nullptr) {
        return ResultadoRegistro::UsuarioExistente;
    }

    Usuario *nuevo = new Usuario(nombre, clave);
    agregarAlFinal(nuevo);

    if (!guardar()) {

        if (cabeza == nuevo) {
            cabeza = nullptr;
            cola = nullptr;
        } else {
            Usuario *previo = cabeza;
            while (previo->getSiguiente() != nuevo) {
                previo = previo->getSiguiente();
            }
            previo->setSiguiente(nullptr);
            cola = previo;
        }
        delete nuevo;
        --total;
        return ResultadoRegistro::ErrorGuardado;
    }
    return ResultadoRegistro::Ok;
}

bool GestorUsuarios::existe(const QString &nombre) const
{
    return buscar(nombre) != nullptr;
}

bool GestorUsuarios::validar(const QString &nombre, const QString &clave) const
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    return u->getClave() == clave;
}

// Pasos: 1) el usuario existe, 2) la clave actual es correcta, 3) la nueva es valida y distinta,
// 4) se cambia la clave y se guarda. Si no se puede guardar, se deja la clave anterior.
ResultadoCambioClave GestorUsuarios::cambiarClave(const QString &nombre, const QString &claveActual,
                                                  const QString &claveNueva)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return ResultadoCambioClave::UsuarioNoExiste;
    }
    if (u->getClave() != claveActual) {
        return ResultadoCambioClave::ClaveActualIncorrecta;
    }
    if (!claveValida(claveNueva)) {
        return ResultadoCambioClave::ClaveNuevaInvalida;
    }
    if (claveNueva == claveActual) {
        return ResultadoCambioClave::ClaveIgualALaActual;
    }

    const QString claveAnterior = u->getClave();
    u->setClave(claveNueva);
    if (!guardar()) {
        u->setClave(claveAnterior);              // no se pudo guardar: todo queda como estaba
        return ResultadoCambioClave::ErrorGuardado;
    }
    return ResultadoCambioClave::Ok;
}

// Pasos: 1) existe, 2) la clave es correcta, 3) el nombre nuevo es valido, distinto y libre,
// 4) se cambia el nombre y se guarda (si falla el guardado, todo vuelve a como estaba).
ResultadoCambioNombre GestorUsuarios::cambiarNombre(const QString &nombreActual,
                                                    const QString &nombreNuevo, const QString &clave)
{
    Usuario *u = buscar(nombreActual);
    if (u == nullptr) {
        return ResultadoCambioNombre::UsuarioNoExiste;
    }
    if (u->getClave() != clave) {
        return ResultadoCambioNombre::ClaveIncorrecta;
    }
    if (!nombreValido(nombreNuevo)) {
        return ResultadoCambioNombre::NombreInvalido;
    }
    if (nombreNuevo == u->getNombre()) {
        return ResultadoCambioNombre::IgualAlActual;
    }
    Usuario *otro = buscar(nombreNuevo);
    if (otro != nullptr && otro != u) {
        return ResultadoCambioNombre::NombreEnUso;     // (cambiar solo mayusculas de TU nombre si se permite)
    }

    const QString nombreAnterior = u->getNombre();
    u->setNombre(nombreNuevo);
    if (!guardar()) {
        u->setNombre(nombreAnterior);
        return ResultadoCambioNombre::ErrorGuardado;
    }
    return ResultadoCambioNombre::Ok;
}

// Se saca el nodo de la lista enlazada, se guarda el archivo y solo entonces se libera.
// Si no se puede guardar, el nodo vuelve a su lugar.
bool GestorUsuarios::eliminarCuenta(const QString &nombre)
{
    Usuario *previo = nullptr;
    Usuario *actual = cabeza;
    while (actual != nullptr &&
           QString::compare(actual->getNombre(), nombre, Qt::CaseInsensitive) != 0) {
        previo = actual;
        actual = actual->getSiguiente();
    }
    if (actual == nullptr) {
        return false;
    }

    Usuario *siguiente = actual->getSiguiente();
    if (previo != nullptr) {
        previo->setSiguiente(siguiente);
    } else {
        cabeza = siguiente;
    }
    if (cola == actual) {
        cola = previo;
    }
    --total;

    if (!guardar()) {                          // deshacer
        if (previo != nullptr) {
            previo->setSiguiente(actual);
        } else {
            cabeza = actual;
        }
        if (siguiente == nullptr) {
            cola = actual;
        }
        ++total;
        return false;
    }
    delete actual;
    return true;
}

int GestorUsuarios::puntosTotales(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->puntosTotales(); }
    return 0;
}

bool GestorUsuarios::introLibreVista(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    return u && u->getIntroLibreVista();
}
bool GestorUsuarios::marcarIntroLibreVista(const QString &nombre)
{
    Usuario *u = buscar(nombre);
    if (!u) return false;
    u->setIntroLibreVista(true);
    if (guardar()) return true;
    u->setIntroLibreVista(false);
    return false;
}

bool GestorUsuarios::historiaVista(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    return u != nullptr && u->getHistoriaVista();
}

bool GestorUsuarios::marcarHistoriaVista(const QString &nombre)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    u->setHistoriaVista(true);
    return guardar();
}

// ---------- Progreso por niveles ----------

int GestorUsuarios::nivelesCompletados(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->getNivelesCompletados(); }
    return 0;
}

// Solo sube el progreso: repetir un nivel viejo no lo borra.
bool GestorUsuarios::marcarNivelCompletado(const QString &nombre, int nivel)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    if (nivel > u->getNivelesCompletados()) {
        u->setNivelesCompletados(nivel);
        return guardar();
    }
    return true;
}

// ---------- EuroDolares ----------

int GestorUsuarios::euroDolares(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->getEuroDolares(); }
    return 0;
}

// Suma (o resta, si es negativo) al saldo del usuario y lo guarda en el archivo.
// El saldo nunca baja de cero.
bool GestorUsuarios::sumarEuroDolares(const QString &nombre, int cantidad)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    int nuevoSaldo = u->getEuroDolares() + cantidad;
    if (nuevoSaldo < 0) {
        u->setEuroDolares(0);
    } else {
        u->setEuroDolares(nuevoSaldo);
    }
    return guardar();
}

// ---------- Bolas (skins) ----------

bool GestorUsuarios::tieneBola(const QString &nombre, int indice) const
{
    Usuario *u = buscar(nombre);
    return (u != nullptr) && u->tieneBola(indice);
}

int GestorUsuarios::bolaEquipada(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->getBolaEquipada(); }
    return SkinBola::BASICA;
}

// Pasos: 1) usuario y bola validos, 2) no la tiene ya, 3) le alcanzan los EuroDolares,
// 4) se descuenta y se guarda. Si no se puede guardar, se deja todo como estaba.
ResultadoCompraBola GestorUsuarios::comprarBola(const QString &nombre, int indice)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return ResultadoCompraBola::UsuarioNoExiste;
    }
    if (!SkinBola::indiceValido(indice)) {
        return ResultadoCompraBola::BolaInvalida;
    }
    if (u->tieneBola(indice)) {
        return ResultadoCompraBola::YaLaTiene;
    }
    const int precio = SkinBola::precio(indice);
    if (u->getEuroDolares() < precio) {
        return ResultadoCompraBola::SaldoInsuficiente;
    }

    const int saldoAnterior = u->getEuroDolares();
    u->setEuroDolares(saldoAnterior - precio);
    u->agregarBola(indice);
    if (!guardar()) {
        u->setEuroDolares(saldoAnterior);
        u->quitarBola(indice);
        return ResultadoCompraBola::ErrorGuardado;
    }
    return ResultadoCompraBola::Ok;
}

// Equipa una bola que el usuario ya tiene. Equipar la 0 (la basica) es lo mismo que "desequipar".
bool GestorUsuarios::equiparBola(const QString &nombre, int indice)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr || !u->tieneBola(indice)) {
        return false;
    }
    u->setBolaEquipada(indice);
    return guardar();
}

// El nivel 1 siempre esta abierto; los demas piden haber superado el anterior.
bool GestorUsuarios::nivelDesbloqueado(const QString &nombre, int nivel) const
{
    return nivel <= 1 || nivelesCompletados(nombre) >= nivel - 1;
}

// ---------- Controles ----------

int GestorUsuarios::esquemaControles(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->getEsquemaControles(); }
    return Config::ESQUEMA_FLECHAS;
}

bool GestorUsuarios::setEsquemaControles(const QString &nombre, int esquema)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    if (esquema == Config::ESQUEMA_WASD) {
        u->setEsquemaControles(Config::ESQUEMA_WASD);
    } else {
        u->setEsquemaControles(Config::ESQUEMA_FLECHAS);
    }
    return guardar();
}

// ---------- Records y ranking ----------

// Solo se guarda si mejora: mas puntos, mas estrellas, o menos tiempo en ese nivel.
bool GestorUsuarios::registrarResultado(const QString &nombre, int nivel, int puntos, int tiempoS, int estrellas)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr || nivel < 1 || nivel > Config::TOTAL_NIVELES) {
        return false;
    }
    if (puntos > u->getMejorPuntaje(nivel)) {
        u->setMejorPuntaje(nivel, puntos);
    }
    if (estrellas > u->getMejoresEstrellas(nivel)) {
        u->setMejoresEstrellas(nivel, estrellas);
    }
    int tiempoViejo = u->getMejorTiempoS(nivel);
    if (tiempoS > 0 && (tiempoViejo == 0 || tiempoS < tiempoViejo)) {
        u->setMejorTiempoS(nivel, tiempoS);
    }
    return guardar();
}

int GestorUsuarios::estrellasNivel(const QString &nombre, int nivel) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->getMejoresEstrellas(nivel); }
    return 0;
}

int GestorUsuarios::estrellasTotales(const QString &nombre) const
{
    Usuario *u = buscar(nombre);
    if ((u != nullptr)) { return u->estrellasTotales(); }
    return 0;
}

bool GestorUsuarios::restablecerDatos(const QString &nombre)
{
    Usuario *u = buscar(nombre);
    if (u == nullptr) {
        return false;
    }
    u->reiniciarProgreso();
    return guardar();
}

// Copia los datos de la lista enlazada a un arreglo dinamico y lo ordena por insercion:
// mas puntos primero; si empatan, mas niveles; si empatan, menos tiempo; luego por nombre.
EntradaRanking* GestorUsuarios::obtenerRanking(int &cuantos) const
{
    cuantos = total;
    if (total == 0) {
        return nullptr;
    }
    EntradaRanking *lista = new EntradaRanking[total];

    auto va_antes = [](const EntradaRanking &a, const EntradaRanking &b) {
        if (a.puntos != b.puntos) {
            return a.puntos > b.puntos;
        }
        if (a.niveles != b.niveles) {
            return a.niveles > b.niveles;
        }
        if (a.tiempoS != b.tiempoS) {
            // sin tiempo (0) cuenta como el peor
            if (a.tiempoS == 0) return false;
            if (b.tiempoS == 0) return true;
            return a.tiempoS < b.tiempoS;
        }
        return QString::compare(a.nombre, b.nombre, Qt::CaseInsensitive) < 0;
    };

    int n = 0;
    Usuario *actual = cabeza;
    while (actual != nullptr) {
        EntradaRanking nueva{ actual->getNombre(), actual->getNivelesCompletados(),
                             actual->puntosTotales(), actual->tiempoTotalS() };
        int i = n - 1;                       // insercion ordenada
        while (i >= 0 && va_antes(nueva, lista[i])) {
            lista[i + 1] = lista[i];
            --i;
        }
        lista[i + 1] = nueva;
        ++n;
        actual = actual->getSiguiente();
    }
    return lista;
}
