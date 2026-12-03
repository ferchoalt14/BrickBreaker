#ifndef EVENTOSLIBRE_H
#define EVENTOSLIBRE_H

#include <cstdint>

// Reloj de eventos de una sesion libre (milisegundos de juego, sin pausas).
// Independiente de Qt y de los cambios de escenario.
class EventosLibre
{
public:
    using Ms = std::int64_t;
    static constexpr Ms PRIMER_EVENTO_MS = 20000;
    static constexpr Ms INTERVALO_MS = 60000;
    static constexpr Ms DURACION_MS = 15000;
    static constexpr Ms OLEADA_MS = 1000;
    static constexpr Ms ANUNCIO_MS = 2500;
    static constexpr int PROBABILIDAD = 50;

    struct Estado {
        bool oleada;
        bool anuncio;
        int segundosRestantes;
    };

    template<class Sorteo>
    Estado actualizar(Ms ahora, bool primerEscenario, Sorteo sorteo)
    {
        bool iniciar = false;
        if (!primeraOportunidad && ahora >= PRIMER_EVENTO_MS) {
            primeraOportunidad = true;
            iniciar = primerEscenario;
        }
        while (ahora >= proximoSorteo) {
            const bool ganado = sorteo() < PROBABILIDAD;
            // Nunca acumular eventos ni recuperar oleadas vencidas.
            if (ganado && ahora - proximoSorteo < DURACION_MS && ahora >= fin)
                iniciar = true;
            proximoSorteo += INTERVALO_MS;
        }
        if (iniciar && ahora >= fin) {
            inicio = ahora;
            fin = ahora + DURACION_MS;
            proximaOleada = ahora;
        }
        if (ahora >= fin)
            return {false, false, 0};
        const bool oleada = ahora >= proximaOleada;
        if (oleada)
            proximaOleada = inicio + ((ahora - inicio) / OLEADA_MS + 1) * OLEADA_MS;
        return {oleada, ahora - inicio < ANUNCIO_MS,
                static_cast<int>((fin - ahora + 999) / 1000)};
    }

private:
    bool primeraOportunidad = false;
    Ms proximoSorteo = INTERVALO_MS;
    Ms inicio = 0;
    Ms fin = 0;
    Ms proximaOleada = 0;
};

#endif
