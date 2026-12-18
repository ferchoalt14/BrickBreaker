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
    // REPISA: instante del sonido principal dentro de jackpot.mp3.
    static constexpr Ms ANTICIPACION_JACKPOT_MS = 4500;
    static constexpr int PROBABILIDAD = 50;

    struct Estado {
        bool oleada;
        bool anuncio;
        int segundosRestantes;
        bool anticipacion; // true un solo cuadro, para reproducir el MP3
    };

    template<class Sorteo>
    Estado actualizar(Ms ahora, bool primerEscenario, Sorteo sorteo)
    {
        bool anticipacion = false;
        // Se decide antes del evento, pero no se sueltan capsulas hasta la fecha prevista.
        if (!primeraOportunidad && ahora >= PRIMER_EVENTO_MS - ANTICIPACION_JACKPOT_MS) {
            primeraOportunidad = true;
            if (primerEscenario && ahora < PRIMER_EVENTO_MS + DURACION_MS && ahora >= fin) {
                programado = PRIMER_EVENTO_MS;
                anticipacion = true;
            }
        }
        while (ahora >= proximoSorteo - ANTICIPACION_JACKPOT_MS) {
            const bool ganado = sorteo() < PROBABILIDAD;
            if (ganado && ahora < proximoSorteo + DURACION_MS && ahora >= fin && programado < 0) {
                programado = proximoSorteo;
                anticipacion = true;
            }
            proximoSorteo += INTERVALO_MS;
        }
        if (programado >= 0 && ahora >= programado) {
            inicio = programado;
            fin = inicio + DURACION_MS;
            proximaOleada = inicio;
            programado = -1;
        }
        if (ahora >= fin)
            return {false, false, 0, anticipacion};
        const bool oleada = ahora >= proximaOleada;
        if (oleada)
            proximaOleada = inicio + ((ahora - inicio) / OLEADA_MS + 1) * OLEADA_MS;
        return {oleada, ahora - inicio < ANUNCIO_MS,
                static_cast<int>((fin - ahora + 999) / 1000), anticipacion};
    }
private:
    bool primeraOportunidad = false;
    Ms proximoSorteo = INTERVALO_MS;
    Ms programado = -1;
    Ms inicio = 0;
    Ms fin = 0;
    Ms proximaOleada = 0;
};
#endif
