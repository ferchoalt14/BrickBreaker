#include <QApplication>
#include <QStackedWidget>
#include "startscreen.h"
#include "loginscreen.h"
#include "storyscreen.h"
#include "menuscreen.h"
#include "mapscreen.h"
#include "winscreen.h"
#include "losescreen.h"
#include "pruebamotor.h"
#include "gestorusuarios.h"
#include "configjuego.h"
#include "resultado.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Se crea antes que la ventana: se destruye despues de ella.
    GestorUsuarios gestor;

    QStackedWidget stack;
    stack.setWindowTitle("Brick Breaker");
    stack.setFixedSize(820, 620);
    // Sin boton de cerrar (X): el programa se cierra con el boton "Salir" de la pantalla de inicio.
    stack.setWindowFlags(Qt::Window | Qt::CustomizeWindowHint |
                         Qt::WindowTitleHint | Qt::WindowMinimizeButtonHint);

    StartScreen *startScreen = new StartScreen(&stack);
    LoginScreen *loginScreen = new LoginScreen(&gestor, &stack);
    StoryScreen *storyScreen = new StoryScreen(&stack);
    MenuScreen *menuScreen = new MenuScreen(&stack);
    MapScreen *mapScreen = new MapScreen(&stack);
    pruebaMotor *gameView = new pruebaMotor(&stack);
    WinScreen *winScreen = new WinScreen(&stack);
    LoseScreen *loseScreen = new LoseScreen(&stack);

    stack.addWidget(startScreen);
    stack.addWidget(loginScreen);
    stack.addWidget(storyScreen);
    stack.addWidget(menuScreen);
    stack.addWidget(mapScreen);
    stack.addWidget(gameView);
    stack.addWidget(winScreen);
    stack.addWidget(loseScreen);
    stack.setCurrentWidget(startScreen);

    QString usuarioActual;
    int nivelActual = Config::NIVEL_1;

    // ---- Atajos reutilizables (una funcion por accion) ----

    // Muestra el mapa con los niveles bloqueados/abiertos segun el usuario.
    auto irAlMapa = [&]() {
        mapScreen->actualizar(gestor.nivelesCompletados(usuarioActual));
        stack.setCurrentWidget(mapScreen);
    };

    // Muestra el menu principal con el saldo de EuroDolares al dia.
    auto irAlMenu = [&]() {
        menuScreen->setEuroDolares(gestor.euroDolares(usuarioActual));
        stack.setCurrentWidget(menuScreen);
    };

    // Empieza (o reinicia) un nivel.
    auto jugarNivel = [&](int nivel) {
        nivelActual = nivel;
        stack.setCurrentWidget(gameView);
        gameView->iniciar(nivel);
        gameView->setFocus();
    };

    // ---- Inicio y cuentas ----

    // "Iniciar sesion" y "Crear cuenta" van a la misma pantalla, en distinto modo.
    QObject::connect(startScreen, &StartScreen::loginClicked, [&stack, loginScreen]() {
        loginScreen->setModo(LoginScreen::Modo::IniciarSesion);
        stack.setCurrentWidget(loginScreen);
    });

    QObject::connect(startScreen, &StartScreen::createAccountClicked, [&stack, loginScreen]() {
        loginScreen->setModo(LoginScreen::Modo::CrearCuenta);
        stack.setCurrentWidget(loginScreen);
    });

    QObject::connect(loginScreen, &LoginScreen::volverClicked, [&stack, startScreen]() {
        stack.setCurrentWidget(startScreen);
    });

    // Primera vez de la cuenta -> historia; si ya la vio -> menu principal.
    QObject::connect(loginScreen, &LoginScreen::loginExitoso,
                     [&](const QString &usuario) {
        usuarioActual = usuario;
        menuScreen->setUsuario(usuario);
        if (gestor.historiaVista(usuario)) {
            irAlMenu();
        } else {
            storyScreen->iniciar();
            stack.setCurrentWidget(storyScreen);
        }
    });

    // Al terminar o saltar la historia se recuerda para no mostrarla otra vez.
    QObject::connect(storyScreen, &StoryScreen::historiaTerminada, [&]() {
        gestor.marcarHistoriaVista(usuarioActual);
        irAlMenu();
    });

    // ---- Menu principal ----
    QObject::connect(menuScreen, &MenuScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    QObject::connect(menuScreen, &MenuScreen::cerrarSesionClicked, [&]() {
        usuarioActual.clear();
        stack.setCurrentWidget(startScreen);
    });

    // ---- Mapa de misiones ----
    QObject::connect(mapScreen, &MapScreen::volverClicked, [&]() {
        irAlMenu();
    });

    QObject::connect(mapScreen, &MapScreen::jugarNivelClicked, [&](int nivel) {
        jugarNivel(nivel);
    });

    // ---- Partida ----
    // Menu de pausa (Escape): "Volver al mapa" y "Reiniciar nivel"
    QObject::connect(gameView, &pruebaMotor::salirPresionado, [&]() {
        irAlMapa();
    });
    QObject::connect(gameView, &pruebaMotor::reiniciarPresionado, [&]() {
        jugarNivel(nivelActual);
    });

    // Victoria: se guarda el progreso del usuario, se suman los EuroDolares del nivel
    // a su cuenta y se muestra el resultado.
    QObject::connect(gameView, &pruebaMotor::nivelGanado,
                     [&](int nivel, int puntos, int tiempoUsadoS) {
        gestor.marcarNivelCompletado(usuarioActual, nivel);
        int premio = Config::datosNivel(nivel).eurodolares;
        gestor.sumarEuroDolares(usuarioActual, premio);
        winScreen->mostrarResultado(nivel, puntos, tiempoUsadoS,
                                    nivel < Config::NIVELES_DISPONIBLES,
                                    premio, gestor.euroDolares(usuarioActual));
        stack.setCurrentWidget(winScreen);
    });

    // Derrota: sin vidas o sin tiempo.
    QObject::connect(gameView, &pruebaMotor::nivelPerdido,
                     [&](int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos) {
        loseScreen->mostrarResultado(nivel, razon, bloquesFaltantes, puntos);
        stack.setCurrentWidget(loseScreen);
    });

    // ---- Pantalla de victoria ----
    QObject::connect(winScreen, &WinScreen::siguienteNivelClicked, [&]() {
        jugarNivel(nivelActual + 1);
    });
    QObject::connect(winScreen, &WinScreen::repetirClicked, [&]() {
        jugarNivel(nivelActual);
    });
    QObject::connect(winScreen, &WinScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    // ---- Pantalla de derrota ----
    QObject::connect(loseScreen, &LoseScreen::reintentarClicked, [&]() {
        jugarNivel(nivelActual);
    });
    QObject::connect(loseScreen, &LoseScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    stack.show();
    return app.exec();
}
