#include "hilofisicas.h"

TrabajadorFisicas::TrabajadorFisicas(QObject *padre) : QObject(padre)
{
}

// Un paso de fisica para cada pelota: mover, paredes, paleta y el primer ladrillo que toque.
void TrabajadorFisicas::calcular(EntradaFisica entrada)
{
    SalidaFisica salida;
    salida.numBolas = entrada.numBolas;

    for (int i = 0; i < entrada.numBolas; ++i) {
        BolaDatos bola = entrada.bolas[i];
        int golpe = -1;

        FisicaBola::mover(bola);
        bool reboto = false;
        bool cayo = FisicaBola::rebotarParedes(bola, &reboto);

        if (!cayo) {
            reboto = FisicaBola::rebotarConPaleta(bola, entrada.paleta) || reboto;
            for (int k = 0; k < entrada.numBloques; ++k) {
                if (!entrada.bloqueActivo[k]) {
                    continue;
                }
                if (FisicaBola::rebotarContraRect(bola, entrada.bloque[k])) {
                    golpe = k;                // un ladrillo por pelota por paso
                    break;
                }
            }
        }

        salida.bolas[i] = bola;
        salida.cayo[i] = cayo;
        salida.reboto[i] = reboto;
        salida.bloqueGolpeado[i] = golpe;
    }

    emit calculado(salida);
}
