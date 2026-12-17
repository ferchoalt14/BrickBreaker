#include "catalogobloques.h"
#include "configjuego.h"
#include "motorjuego.h"
#include <algorithm>

DatosBloque CatalogoBloques::normal()
{
    DatosBloque d;
    d.tipo = TipoBloque::Normal;
    d.vida = 1;
    d.admiteRefuerzo = true;
    d.laserAtraviesa = true;
    d.colores = {{QColor("#9aa7b4"), QColor("#4d5963"), QColor("#262d34")}};
    return d;
}
DatosBloque CatalogoBloques::reforzado()
{
    DatosBloque d;
    d.tipo = TipoBloque::Reforzado;
    d.vida = 2;
    d.admiteRefuerzo = true;
    d.colores = {{QColor("#d08a4a"), QColor("#7a3f1b"), QColor("#3d1d0a")},
                 {QColor("#6f9bc4"), QColor("#2f4f6e"), QColor("#16293b")}};
    return d;
}
DatosBloque CatalogoBloques::blindado()
{
    DatosBloque d = reforzado();
    d.tipo = TipoBloque::Blindado;
    d.vida = 3;
    d.colores.push_back({QColor("#9a86d6"), QColor("#3f2f75"), QColor("#1f1640")});
    return d;
}
DatosBloque CatalogoBloques::indestructible()
{
    DatosBloque d;
    d.tipo = TipoBloque::Indestructible;
    d.destructible = false;
    d.colores = {{QColor("#4a5058"), QColor("#1b1e23"), QColor("#00e5ff")}};
    return d;
}
DatosBloque CatalogoBloques::regenerador()
{
    DatosBloque d;
    d.tipo = TipoBloque::Regenerador;
    d.vida = Config::REGENERADOR_VIDA;
    d.regeneracionMs = Config::REGENERADOR_INTERVALO_MS;
    d.probabilidadLibre = Config::LIBRE_PROB_REGENERADOR;
    d.colores = {{QColor("#48bc78"), QColor("#07552a"), QColor("#39ff88")},
                 {QColor("#48bc78"), QColor("#07552a"), QColor("#39ff88")},
                 {QColor("#a6ff69"), QColor("#07552a"), QColor("#39ff88")}};
    return d;
}
DatosBloque CatalogoBloques::reforzador()
{
    DatosBloque d;
    d.tipo = TipoBloque::Reforzador;
    d.vida = Config::REFORZADOR_VIDA;
    d.radioRefuerzo = Config::REFORZADOR_RADIO;
    d.topeRefuerzo = Config::REFORZADOR_TOPE;
    d.probabilidadLibre = Config::LIBRE_PROB_REFORZADOR;
    d.colores = {{QColor("#2689ad"), QColor("#163572"), QColor("#ffe66a")},
                 {QColor("#55f7ff"), QColor("#163572"), QColor("#ffe66a")}};
    return d;
}
DatosBloque CatalogoBloques::explosivo()
{
    DatosBloque d;
    d.tipo = TipoBloque::Explosivo;
    d.vida = 2;
    d.nivelMinimo = 5;
    d.radioExplosion = Config::EXPLOSION_RADIO;
    d.golpesExplosion = Config::EXPLOSION_GOLPES;
    d.colores = {{QColor("#fff07a"), QColor("#e8590c"), QColor("#ffffff")},
                 {QColor("#ff5a4a"), QColor("#8f1a14"), QColor("#ffb02e")}};
    return d;
}
const std::vector<DatosBloque>& CatalogoBloques::todos()
{
    // Registro: agrega la llamada de tu nueva funcion al final.
    static const std::vector<DatosBloque> lista = {normal(), reforzado(), blindado(),
        indestructible(), regenerador(), reforzador(), explosivo()};
    return lista;
}
const DatosBloque& CatalogoBloques::datos(TipoBloque tipo)
{
    for (const auto &d : todos()) {
        if (d.tipo == tipo) { return d; }
    }
    return todos().front();
}
TipoBloque CatalogoBloques::desdeLetra(char letra)
{
    for (const auto &d : todos()) {
        if (static_cast<char>(d.tipo) == letra) { return d.tipo; }
    }
    return TipoBloque::Normal;
}
TipoBloque CatalogoBloques::elegir(char letra, int nivel, bool libre, int racha, int azar)
{
    TipoBloque base = desdeLetra(letra);
    // Los mapas explicitos tienen prioridad. Solo sustituimos celdas normales.
    if (base != TipoBloque::Normal) { return base; }
    for (const auto &d : todos()) {
        if (d.tipo == TipoBloque::Normal) { continue; }
        int prob = 0;
        if (libre && racha >= d.rachaMinima) {
            prob = d.probabilidadLibre;
        } else if (!libre && nivel >= d.nivelMinimo && nivel <= d.nivelMaximo && d.destructible) {
            prob = d.probabilidad;
        }
        azar -= std::clamp(prob, 0, 100);
        if (azar < 0) { return d.tipo; }
    }
    return base;
}
