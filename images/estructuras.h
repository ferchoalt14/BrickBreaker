#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

// ============================================================
//  ESTRUCTURAS DE DATOS PROPIAS (implementadas a mano con punteros)
//  No se usa std::queue / std::stack / QList: cada nodo se reserva con
//  new y se libera con delete.
// ============================================================

// ---------------- COLA (FIFO: el primero en entrar es el primero en salir) ----------------
// Uso en el juego: efectos temporales activos (GestorPowerUps). Como todos duran lo
// mismo, el que se activo primero es el primero en vencer.
template <typename T>
class Cola
{
private:
    struct Nodo {
        T dato;
        Nodo *siguiente;
    };
    Nodo *frente;      // por aqui sale
    Nodo *ultimo;      // por aqui entra
    int cantidad;

public:
    Cola() : frente(nullptr), ultimo(nullptr), cantidad(0) {}
    ~Cola() { vaciar(); }
    Cola(const Cola&) = delete;
    Cola& operator=(const Cola&) = delete;

    void encolar(const T &dato)
    {
        Nodo *nuevo = new Nodo{ dato, nullptr };
        if (ultimo) {
            ultimo->siguiente = nuevo;
        } else {
            frente = nuevo;            // la cola estaba vacia
        }
        ultimo = nuevo;
        ++cantidad;
    }

    // Saca el elemento del frente. Devuelve false si la cola estaba vacia.
    bool desencolar(T &salida)
    {
        if (!frente) {
            return false;
        }
        Nodo *viejo = frente;
        salida = viejo->dato;
        frente = viejo->siguiente;
        if (!frente) {
            ultimo = nullptr;          // se vacio: no dejar puntero colgante
        }
        delete viejo;
        --cantidad;
        return true;
    }

    // Mira el frente sin sacarlo.
    bool verFrente(T &salida) const
    {
        if (!frente) {
            return false;
        }
        salida = frente->dato;
        return true;
    }

    bool estaVacia() const { return frente == nullptr; }
    int tamano() const { return cantidad; }

    void vaciar()
    {
        T descarte;
        while (desencolar(descarte)) {
        }
    }
};

// ---------------- PILA (LIFO: el ultimo en entrar es el primero en salir) ----------------
// Uso en el juego: inventario de bolas extra. La ultima bola guardada es la primera que se usa.
template <typename T>
class Pila
{
private:
    struct Nodo {
        T dato;
        Nodo *siguiente;
    };
    Nodo *tope;
    int cantidad;

public:
    Pila() : tope(nullptr), cantidad(0) {}
    ~Pila() { vaciar(); }
    Pila(const Pila&) = delete;
    Pila& operator=(const Pila&) = delete;

    void apilar(const T &dato)
    {
        tope = new Nodo{ dato, tope };
        ++cantidad;
    }

    // Saca el elemento del tope. Devuelve false si la pila estaba vacia.
    bool desapilar(T &salida)
    {
        if (!tope) {
            return false;
        }
        Nodo *viejo = tope;
        salida = viejo->dato;
        tope = viejo->siguiente;
        delete viejo;
        --cantidad;
        return true;
    }

    bool verTope(T &salida) const
    {
        if (!tope) {
            return false;
        }
        salida = tope->dato;
        return true;
    }

    bool estaVacia() const { return tope == nullptr; }
    int tamano() const { return cantidad; }

    void vaciar()
    {
        T descarte;
        while (desapilar(descarte)) {
        }
    }
};

#endif // ESTRUCTURAS_H
