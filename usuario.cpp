#include "usuario.h"

Usuario::Usuario(const QString &nombre, const QString &hashClave,
                 bool historiaVista, int nivelesCompletados, int euroDolares)
    : nombre(nombre), hashClave(hashClave), historiaVista(historiaVista),
      nivelesCompletados(nivelesCompletados), euroDolares(euroDolares), siguiente(nullptr)
{
}
