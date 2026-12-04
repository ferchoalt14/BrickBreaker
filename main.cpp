#include "efectossonido.h"
#include <QApplication>
#include <QStackedWidget>
#include "startscreen.h"
#include "loginscreen.h"
#include "storyscreen.h"
#include "libretutscreen.h"
#include "menuscreen.h"
#include "mapscreen.h"
#include "winscreen.h"
#include "losescreen.h"
#include "endingscreen.h"
#include "creditosscreen.h"
#include <QTimer>
#include "configscreen.h"
#include "tutorialscreen.h"
#include "rankscreen.h"
#include "perfilscreen.h"
#include "bolasscreen.h"
#include "galeriascreen.h"
#include "pruebamotor.h"
#include "gestorusuarios.h"
#include "ajustessonido.h"
#include "gestoraudio.h"
#include "configjuego.h"
#include "resultado.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Se crean antes que la ventana: se destruyen despues de ella.
    GestorUsuarios gestor;
    AjustesSonido ajustes;      // volumen y silencio (se guardan en un archivo)
    EfectosSonido efectos(&ajustes); // efectos independientes, con interruptores
    GestorAudio audio;          // musica en el hilo principal de Qt
    audio.enlazarAjustes(&ajustes);                    // el volumen de Configuracion mueve la musica
    audio.setHabilitado(Config::AUDIO_HABILITADO);
    audio.reproducirMusicaMenu();                      // suena desde que se abre el juego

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
    ConfigScreen *configScreen = new ConfigScreen(&gestor, &ajustes, &stack);
    TutorialScreen *tutorialScreen = new TutorialScreen(&stack);
    RankScreen *rankScreen = new RankScreen(&stack);
    PerfilScreen *perfilScreen = new PerfilScreen(&gestor, &stack);
    BolasScreen *bolasScreen = new BolasScreen(&gestor, &stack);   // tienda de bolas: compra y equipa con la cuenta
    GaleriaScreen *galeriaScreen = new GaleriaScreen(&stack);   // arte de los 6 niveles (se desbloquea al pasarlos)
    pruebaMotor *gameView = new pruebaMotor(&stack);
    WinScreen *winScreen = new WinScreen(&stack);
    LoseScreen *loseScreen = new LoseScreen(&stack);
    EndingScreen *endingScreen = new EndingScreen(&stack);   // final del juego (al ganar el ultimo nivel)

    auto *isaFinalScreen = new IsaFinalScreen(endingScreen);
    auto *creditosScreen = new CreditosScreen(&stack);
    auto *libreTut = new LibreTutScreen(&stack);
    stack.addWidget(startScreen);
    stack.addWidget(libreTut);
    stack.addWidget(loginScreen);
    stack.addWidget(storyScreen);
    stack.addWidget(menuScreen);
    stack.addWidget(mapScreen);
    stack.addWidget(configScreen);
    stack.addWidget(tutorialScreen);
    stack.addWidget(rankScreen);
    stack.addWidget(perfilScreen);
    stack.addWidget(bolasScreen);
    stack.addWidget(galeriaScreen);
    stack.addWidget(gameView);
    stack.addWidget(winScreen);
    stack.addWidget(loseScreen);
    stack.addWidget(endingScreen);
    stack.addWidget(creditosScreen);
    stack.setCurrentWidget(startScreen);
    QObject::connect(&stack, &QStackedWidget::currentChanged, &stack, [&](int) {
        QWidget *actual = stack.currentWidget();
        if (actual != storyScreen && actual != tutorialScreen && actual != libreTut && actual != bolasScreen && actual != endingScreen)
            EfectosSonido::detenerDialogo();
    });

    QString usuarioActual;
    int nivelActual = Config::NIVEL_1;
    bool devModo = false;     // modo desarrollador (maniobra secreta en Configuracion)
    bool modoLibre = false;   // true mientras se juega el modo libre (boton del mapa)
    int rachaLibre = 0;       // escenarios completados seguidos en el modo libre

    // ---- Atajos reutilizables (una funcion por accion) ----

    // Muestra el mapa con los niveles bloqueados/abiertos segun el usuario.
    auto irAlMapa = [&]() {
        EfectosSonido::detenerJackpot();
        audio.reproducirMusicaMenu();      // si ya suena la musica del menu, no se reinicia
        mapScreen->actualizar(gestor.nivelesCompletados(usuarioActual), gestor.estrellasTotales(usuarioActual), devModo);
        stack.setCurrentWidget(mapScreen);
    };

    auto irAlMenu = [&]() {
        audio.reproducirMusicaMenu();      // The Rain -> Unique by Design -> The Rain ...
        stack.setCurrentWidget(menuScreen);
    };

    // Bola (skin) que se ve en el juego: la equipada de la cuenta, que es la Basica mientras no se
    // equipe otra. En modo desarrollador manda la bola de pruebas, si se eligio una (no se guarda).
    auto bolaParaJugar = [&]() {
        if (Config::DEV_MODO_DISPONIBLE && devModo && SkinBola::indiceValido(bolasScreen->bolaDev())) {
            return bolasScreen->bolaDev();
        }
        return gestor.bolaEquipada(usuarioActual);
    };

    // Empieza (o reinicia) un nivel.
    // En modo libre, "libre" es true y "racha" es la cuenta actual de escenarios seguidos.
    auto jugarNivel = [&](int nivel, bool libre = false, int racha = 0) {
        if (libre) audio.reproducirLista(ListaMusica::Libre);
        else audio.reproducirMusicaNivel(nivel);
        nivelActual = nivel;
        modoLibre = libre;
        gameView->setEsquemaControles(gestor.esquemaControles(usuarioActual));   // flechas o A / D
        gameView->setSkinBola(bolaParaJugar());                                   // la misma bola en TODOS los niveles
        stack.setCurrentWidget(gameView);
        gameView->iniciar(nivel, libre, racha);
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

    // Al terminar o saltar la historia se recuerda para no mostrarla otra vez
    // y la primera vez sigue el tutorial con Isa.
    QObject::connect(storyScreen, &StoryScreen::historiaTerminada, [&]() {
        gestor.marcarHistoriaVista(usuarioActual);
        tutorialScreen->iniciar();
        stack.setCurrentWidget(tutorialScreen);
    });
    QObject::connect(tutorialScreen, &TutorialScreen::tutorialTerminado, [&]() {
        irAlMenu();
    });

    // ---- Menu principal ----
    QObject::connect(menuScreen, &MenuScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    // Tabla de posiciones: se recalcula cada vez que se abre
    QObject::connect(menuScreen, &MenuScreen::rankingClicked, [&]() {
        int cuantos = 0;
        EntradaRanking *ranking = gestor.obtenerRanking(cuantos);   // arreglo con new[]
        rankScreen->actualizar(ranking, cuantos, usuarioActual);
        delete[] ranking;
        stack.setCurrentWidget(rankScreen);
    });
    QObject::connect(rankScreen, &RankScreen::volverClicked, [&]() {
        irAlMenu();
    });

    QObject::connect(menuScreen, &MenuScreen::configuracionClicked, [&]() {
        configScreen->setUsuario(usuarioActual);
        configScreen->setEsquema(gestor.esquemaControles(usuarioActual));
        stack.setCurrentWidget(configScreen);
    });
    QObject::connect(configScreen, &ConfigScreen::esquemaElegido, [&](int esquema) {
        gestor.setEsquemaControles(usuarioActual, esquema);
    });
    QObject::connect(configScreen, &ConfigScreen::restablecerConfirmado, [&]() {
        gestor.restablecerDatos(usuarioActual);     // niveles, EuroDolares, bolas compradas, puntajes y tiempos
    });
    QObject::connect(configScreen, &ConfigScreen::devModoCambiado, [&](bool activo) {
        devModo = activo;
        gameView->setModoDev(activo);
        bolasScreen->setModoDev(activo);     // en modo dev la tienda deja probar todas las bolas
    });
    QObject::connect(gameView, &pruebaMotor::bolaDevCambiada, [&](int indice) {
        bolasScreen->setBolaDev(indice);     // la bola de pruebas (tecla B) tambien queda en la tienda
    });
    QObject::connect(configScreen, &ConfigScreen::volverClicked, [&]() {
        irAlMenu();
    });
    QObject::connect(configScreen, &ConfigScreen::tutorialClicked, [&]() {
        tutorialScreen->iniciar();
        stack.setCurrentWidget(tutorialScreen);
    });

    // Eliminar la cuenta (confirmada dos veces en Configuracion): se borra y se vuelve al inicio
    QObject::connect(configScreen, &ConfigScreen::eliminarCuentaConfirmado, [&]() {
        gestor.eliminarCuenta(usuarioActual);
        usuarioActual.clear();
        audio.reproducirMusicaMenu();      // la musica del menu sigue en la pantalla de inicio
        stack.setCurrentWidget(startScreen);
    });

    QObject::connect(menuScreen, &MenuScreen::cerrarSesionClicked, [&]() {
        usuarioActual.clear();
        audio.reproducirMusicaMenu();      // la musica del menu sigue en la pantalla de inicio
        stack.setCurrentWidget(startScreen);
    });

    // ---- Perfil y personalizacion de bolas ----
    QObject::connect(menuScreen, &MenuScreen::perfilClicked, [&]() {
        perfilScreen->actualizar(usuarioActual);
        stack.setCurrentWidget(perfilScreen);
    });
    QObject::connect(perfilScreen, &PerfilScreen::volverClicked, [&]() {
        irAlMenu();
    });
    QObject::connect(perfilScreen, &PerfilScreen::usuarioCambiado, [&](const QString &nuevo) {
        usuarioActual = nuevo;             // el resto del juego usa el nombre nuevo
        menuScreen->setUsuario(nuevo);
    });
    QObject::connect(perfilScreen, &PerfilScreen::bolasClicked, [&]() {
        bolasScreen->actualizar(usuarioActual);
        stack.setCurrentWidget(bolasScreen);
    });
    QObject::connect(bolasScreen, &BolasScreen::volverClicked, [&]() {
        perfilScreen->actualizar(usuarioActual);
        stack.setCurrentWidget(perfilScreen);
    });

    // ---- Galeria de Arte ----
    QObject::connect(menuScreen, &MenuScreen::galeriaClicked, [&]() {
        galeriaScreen->actualizar(gestor.nivelesCompletados(usuarioActual), devModo);
        stack.setCurrentWidget(galeriaScreen);
        galeriaScreen->setFocus();
    });
    QObject::connect(galeriaScreen, &GaleriaScreen::volverClicked, [&]() {
        irAlMenu();
    });

    // ---- Mapa de misiones ----
    QObject::connect(mapScreen, &MapScreen::volverClicked, [&]() {
        irAlMenu();
    });

    QObject::connect(mapScreen, &MapScreen::jugarNivelClicked, [&](int nivel) {
        jugarNivel(nivel);
    });

    // Modo libre: empieza en el nivel 1 con racha 0 y sigue en ciclo hasta salir por la pausa.
    auto iniciarLibre = [&]() {
        rachaLibre = 0;
        gameView->nuevaSesionLibre();
        jugarNivel(1, true, 0);
    };
    QObject::connect(mapScreen, &MapScreen::modoLibreClicked, [&]() {
        if (gestor.introLibreVista(usuarioActual)) iniciarLibre();
        else { libreTut->iniciar(); stack.setCurrentWidget(libreTut); }
    });
    QObject::connect(libreTut, &LibreTutScreen::terminada, [&]() {
        gestor.marcarIntroLibreVista(usuarioActual);
        iniciarLibre();
    });

    // Escenario del modo libre completado: +EuroDolares y se carga el siguiente del ciclo.
    QObject::connect(gameView, &pruebaMotor::escenarioLibreCompletado, gameView, [&](int) {
        // La musica libre sigue en bucle sin reiniciarse entre escenarios.
        const bool guardar = !(Config::DEV_MODO_DISPONIBLE && devModo) || Config::DEV_GUARDA_PROGRESO;
        if (guardar) {
            gestor.sumarEuroDolares(usuarioActual, Config::LIBRE_EURODOLARES_POR_ESCENARIO);
        }
        ++rachaLibre;
        // La racha controla el tablero; la musica libre no cambia.
        jugarNivel(qMin(rachaLibre + 1, Config::NIVELES_DISPONIBLES), true, rachaLibre);
    }, Qt::QueuedConnection);

    QObject::connect(gameView, &pruebaMotor::pausaCambiada, &audio, [&](bool pausado) {
        if (pausado) audio.pausarMusica();
        else audio.reanudarMusica();
    });

    // ---- Partida ----
    // Menu de pausa (Escape): "Volver al mapa" y "Reiniciar nivel"
    QObject::connect(gameView, &pruebaMotor::salirPresionado, [&]() {
        irAlMapa();
    });
    QObject::connect(gameView, &pruebaMotor::reiniciarPresionado, [&]() {
        jugarNivel(nivelActual, modoLibre, rachaLibre);
    });

    // Victoria: se guarda el progreso del usuario, se suman los EuroDolares del nivel
    // a su cuenta y se muestra el resultado.
    // En modo desarrollador NO se guarda nada (a menos que Config::DEV_GUARDA_PROGRESO sea true):
    // asi pasar niveles con la tecla P no ensucia la cuenta ni el ranking.
    QObject::connect(gameView, &pruebaMotor::nivelGanado,
                     [&](int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas) {
                         audio.pausarMusica();
                         const bool guardar = !(Config::DEV_MODO_DISPONIBLE && devModo) || Config::DEV_GUARDA_PROGRESO;
                         int premio = 0;
                         if (guardar) {
                             gestor.marcarNivelCompletado(usuarioActual, nivel);
                             gestor.registrarResultado(usuarioActual, nivel, puntos, tiempoUsadoS, estrellas);   // records y estrellas del perfil
                             premio = Config::datosNivel(nivel).eurodolares;
                             gestor.sumarEuroDolares(usuarioActual, premio);
                         }
                         // Ultimo nivel: en vez de la pantalla de victoria normal sale el ENDING
                         if (nivel == Config::NIVEL_6) {
                             isaFinalScreen->hide();
                             endingScreen->mostrarResultado(nivel, puntos, tiempoUsadoS,
                                                            premio, gestor.euroDolares(usuarioActual));
                             stack.setCurrentWidget(endingScreen);
                             QTimer::singleShot(CreditosScreen::ESPERA_VICTORIA_MS, endingScreen, [&]() {
                                 if (stack.currentWidget() != endingScreen) return;
                                 isaFinalScreen->show();
                                 isaFinalScreen->raise();
                                 EfectosSonido::dialogo();
                             });
                             return;
                         }
                         winScreen->mostrarResultado(nivel, puntos, tiempoUsadoS,
                                                     nivel < Config::NIVELES_DISPONIBLES,
                                                     premio, gestor.euroDolares(usuarioActual),
                                                     estrellas, bonoTiempo, bonoVidas);
                         stack.setCurrentWidget(winScreen);
                     });

    // Derrota: sin vidas o sin tiempo.
    QObject::connect(gameView, &pruebaMotor::nivelPerdido,
                     [&](int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos) {
                         audio.pausarMusica();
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

    // ---- Epilogo de Isa: el jugador decide si quiere ver los creditos ----
    QObject::connect(isaFinalScreen, &IsaFinalScreen::verCreditos, &stack, [&]() {
        isaFinalScreen->hide();
        stack.setCurrentWidget(creditosScreen);
        audio.reproducirLista(ListaMusica::Creditos);
        creditosScreen->iniciar();
    });
    QObject::connect(isaFinalScreen, &IsaFinalScreen::continuarJugando, &stack, [&]() {
        isaFinalScreen->hide();
        EfectosSonido::detenerDialogo();
        irAlMenu();
    });

    // ---- Creditos: al confirmar, vuelve al menu y restaura su musica ----
    QObject::connect(creditosScreen, &CreditosScreen::finalizados, &stack, [&]() {
        irAlMenu();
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
