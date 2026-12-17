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

    
    GestorUsuarios gestor;
    AjustesSonido ajustes;      
    EfectosSonido efectos(&ajustes); 
    GestorAudio audio;          
    audio.enlazarAjustes(&ajustes);                    
    audio.setHabilitado(Config::AUDIO_HABILITADO);
    audio.reproducirMusicaMenu();                      

    QStackedWidget stack;
    stack.setWindowTitle("Brick Breaker");
    stack.setFixedSize(820, 620);
    
    stack.setWindowFlags(Qt::Window | Qt::CustomizeWindowHint |
                         Qt::WindowTitleHint | Qt::WindowMinimizeButtonHint);

    StartScreen *startScreen = new StartScreen(&stack);
    LoginScreen *loginScreen = new LoginScreen(&gestor, &stack);
    StoryScreen *storyScreen = new StoryScreen(&stack);
    MenuScreen *menuScreen = new MenuScreen(&stack);
    MapScreen *mapScreen = new MapScreen(&gestor, &stack);
    ConfigScreen *configScreen = new ConfigScreen(&gestor, &ajustes, &stack);
    TutorialScreen *tutorialScreen = new TutorialScreen(&stack);
    RankScreen *rankScreen = new RankScreen(&stack);
    PerfilScreen *perfilScreen = new PerfilScreen(&gestor, &stack);
    BolasScreen *bolasScreen = new BolasScreen(&gestor, &stack);   
    GaleriaScreen *galeriaScreen = new GaleriaScreen(&stack);   
    pruebaMotor *gameView = new pruebaMotor(&stack);
    gameView->enlazarAjustes(&ajustes);
    WinScreen *winScreen = new WinScreen(&stack);
    LoseScreen *loseScreen = new LoseScreen(&stack);
    EndingScreen *endingScreen = new EndingScreen(&stack);   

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
    bool devModo = false;     
    bool modoLibre = false;   
    int rachaLibre = 0;       

    

    
    auto irAlMapa = [&]() {
        EfectosSonido::detenerJackpot();
        audio.reproducirMusicaMenu();      
        mapScreen->actualizar(usuarioActual, devModo);
        stack.setCurrentWidget(mapScreen);
    };

    auto irAlMenu = [&]() {
        audio.reproducirMusicaMenu();      
        stack.setCurrentWidget(menuScreen);
    };

    
    
    auto bolaParaJugar = [&]() {
        if (Config::DEV_MODO_DISPONIBLE && devModo && SkinBola::indiceValido(bolasScreen->bolaDev())) {
            return bolasScreen->bolaDev();
        }
        return gestor.bolaEquipada(usuarioActual);
    };

    
    
    auto jugarNivel = [&](int nivel, bool libre = false, int racha = 0) {
        if (libre) audio.reproducirLista(ListaMusica::Libre);
        else audio.reproducirMusicaNivel(nivel);
        nivelActual = nivel;
        modoLibre = libre;
        gameView->setEsquemaControles(gestor.esquemaControles(usuarioActual));   
        gameView->setSkinBola(bolaParaJugar());                                   
        stack.setCurrentWidget(gameView);
        gameView->iniciar(nivel, libre, racha);
        gameView->setFocus();
    };

    

    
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

    
    
    QObject::connect(storyScreen, &StoryScreen::historiaTerminada, [&]() {
        gestor.marcarHistoriaVista(usuarioActual);
        tutorialScreen->iniciar();
        stack.setCurrentWidget(tutorialScreen);
    });
    QObject::connect(tutorialScreen, &TutorialScreen::tutorialTerminado, [&]() {
        irAlMenu();
    });

    
    QObject::connect(menuScreen, &MenuScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    
    QObject::connect(menuScreen, &MenuScreen::rankingClicked, [&]() {
        int cuantos = 0;
        EntradaRanking *ranking = gestor.obtenerRanking(cuantos);   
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
        gestor.restablecerDatos(usuarioActual);     
    });
    QObject::connect(configScreen, &ConfigScreen::devModoCambiado, [&](bool activo) {
        devModo = activo;
        gameView->setModoDev(activo);
        bolasScreen->setModoDev(activo);     
    });
    QObject::connect(gameView, &pruebaMotor::bolaDevCambiada, [&](int indice) {
        bolasScreen->setBolaDev(indice);     
    });
    QObject::connect(configScreen, &ConfigScreen::volverClicked, [&]() {
        irAlMenu();
    });
    QObject::connect(configScreen, &ConfigScreen::tutorialClicked, [&]() {
        tutorialScreen->iniciar();
        stack.setCurrentWidget(tutorialScreen);
    });

    
    QObject::connect(configScreen, &ConfigScreen::eliminarCuentaConfirmado, [&]() {
        gestor.eliminarCuenta(usuarioActual);
        usuarioActual.clear();
        audio.reproducirMusicaMenu();      
        stack.setCurrentWidget(startScreen);
    });

    QObject::connect(menuScreen, &MenuScreen::cerrarSesionClicked, [&]() {
        usuarioActual.clear();
        audio.reproducirMusicaMenu();      
        stack.setCurrentWidget(startScreen);
    });

    
    QObject::connect(menuScreen, &MenuScreen::perfilClicked, [&]() {
        perfilScreen->actualizar(usuarioActual);
        stack.setCurrentWidget(perfilScreen);
    });
    QObject::connect(perfilScreen, &PerfilScreen::volverClicked, [&]() {
        irAlMenu();
    });
    QObject::connect(perfilScreen, &PerfilScreen::usuarioCambiado, [&](const QString &nuevo) {
        usuarioActual = nuevo;             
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

    
    QObject::connect(menuScreen, &MenuScreen::galeriaClicked, [&]() {
        galeriaScreen->actualizar(gestor.nivelesCompletados(usuarioActual), devModo);
        stack.setCurrentWidget(galeriaScreen);
        galeriaScreen->setFocus();
    });
    QObject::connect(galeriaScreen, &GaleriaScreen::volverClicked, [&]() {
        irAlMenu();
    });

    
    QObject::connect(mapScreen, &MapScreen::volverClicked, [&]() {
        irAlMenu();
    });

    QObject::connect(mapScreen, &MapScreen::jugarNivelClicked, [&](int nivel) {
        jugarNivel(nivel);
    });

    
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

    
    QObject::connect(gameView, &pruebaMotor::escenarioLibreCompletado, gameView, [&](int) {
        
        const bool guardar = !(Config::DEV_MODO_DISPONIBLE && devModo) || Config::DEV_GUARDA_PROGRESO;
        if (guardar) {
            gestor.sumarEuroDolares(usuarioActual, Config::LIBRE_EURODOLARES_POR_ESCENARIO);
        }
        ++rachaLibre;
        
        jugarNivel(qMin(rachaLibre + 1, Config::NIVELES_DISPONIBLES), true, rachaLibre);
    }, Qt::QueuedConnection);

    QObject::connect(gameView, &pruebaMotor::pausaCambiada, &audio, [&](bool pausado) {
        if (pausado) audio.pausarMusica();
        else audio.reanudarMusica();
    });

    
    
    QObject::connect(gameView, &pruebaMotor::salirPresionado, [&]() {
        irAlMapa();
    });
    QObject::connect(gameView, &pruebaMotor::reiniciarPresionado, [&]() {
        jugarNivel(nivelActual, modoLibre, rachaLibre);
    });

    
    
    
    
    QObject::connect(gameView, &pruebaMotor::nivelGanado,
                     [&](int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas) {
                         audio.pausarMusica();
                         const bool guardar = !(Config::DEV_MODO_DISPONIBLE && devModo) || Config::DEV_GUARDA_PROGRESO;
                         int premio = 0;
                         if (guardar) {
                             gestor.marcarNivelCompletado(usuarioActual, nivel);
                             gestor.registrarResultado(usuarioActual, nivel, puntos, tiempoUsadoS, estrellas);   
                             premio = Config::datosNivel(nivel).eurodolares;
                             gestor.sumarEuroDolares(usuarioActual, premio);
                         }
                         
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

    
    QObject::connect(gameView, &pruebaMotor::nivelPerdido,
                     [&](int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos) {
                         audio.pausarMusica();
                         loseScreen->mostrarResultado(nivel, razon, bloquesFaltantes, puntos);
                         stack.setCurrentWidget(loseScreen);
                     });

    
    QObject::connect(winScreen, &WinScreen::siguienteNivelClicked, [&]() {
        jugarNivel(nivelActual + 1);
    });
    QObject::connect(winScreen, &WinScreen::repetirClicked, [&]() {
        jugarNivel(nivelActual);
    });
    QObject::connect(winScreen, &WinScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    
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

    
    QObject::connect(creditosScreen, &CreditosScreen::finalizados, &stack, [&]() {
        irAlMenu();
    });

    
    QObject::connect(loseScreen, &LoseScreen::reintentarClicked, [&]() {
        jugarNivel(nivelActual);
    });
    QObject::connect(loseScreen, &LoseScreen::mapaClicked, [&]() {
        irAlMapa();
    });

    stack.show();
    return app.exec();
}
