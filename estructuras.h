#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H










template <typename T>
class Cola
{
private:
    struct Nodo {
        T dato;
        Nodo *siguiente;
    };
    Nodo *frente;      
    Nodo *ultimo;      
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
            frente = nuevo;            
        }
        ultimo = nuevo;
        ++cantidad;
    }

    
    bool desencolar(T &salida)
    {
        if (!frente) {
            return false;
        }
        Nodo *viejo = frente;
        salida = viejo->dato;
        frente = viejo->siguiente;
        if (!frente) {
            ultimo = nullptr;          
        }
        delete viejo;
        --cantidad;
        return true;
    }

    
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

#endif 
