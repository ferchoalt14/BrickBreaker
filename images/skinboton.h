#ifndef SKINBOTON_H
#define SKINBOTON_H
#include <QPushButton>
#include <QString>
namespace SkinBoton {
inline QString estilo(bool conservarRojoActivado = false, bool regreso = false) {
    QString imagen = "boton.png";
    if (regreso) { imagen = "boton2.png"; }
    QString qss = QStringLiteral("QPushButton { border-image: url(:/images/%1) 0 0 0 0 stretch stretch; color: white; }").arg(imagen);
    qss += QStringLiteral("QPushButton:hover { color: #ffffff; } QPushButton:pressed { color: #ffd24a; } QPushButton:disabled { color: #a6a9ba; }");
    if (!regreso) qss += QStringLiteral("QPushButton:hover:enabled { border-image: url(:/images/boton_hover.png) 0 0 0 0 stretch stretch; color: #ffffff; }");
    if (conservarRojoActivado) qss += QStringLiteral("QPushButton:checked { border-image: none; background-color: #d62d75; border: 1px solid #ff3c8e; color: white; }");
    return qss;
}
inline void aplicar(QPushButton *boton, bool conservarRojoActivado = false) {
    boton->setStyleSheet(boton->styleSheet() + estilo(conservarRojoActivado));
}
inline void aplicarRegreso(QPushButton *boton) {
    boton->setStyleSheet(boton->styleSheet() + estilo(false, true));
}
}
#endif
