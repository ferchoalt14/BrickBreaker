cmake_minimum_required(VERSION 3.16)
project(BrickBreaker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia)
qt_standard_project_setup()

set(CMAKE_AUTORCC ON)

qt_add_executable(BrickBreaker
    WIN32 MACOSX_BUNDLE
    main.cpp
    configjuego.h
    eventoslibre.h
    bloque.h bloque.cpp
    catalogobloques.h catalogobloques.cpp
    catalogopowerups.h catalogopowerups.cpp
    configfisicas.h
    paleta.h paleta.cpp
    pelota.h pelota.cpp
    skinbola.h skinbola.cpp
    skinboton.h
    motorjuego.h motorjuego.cpp
    pruebamotor.h pruebamotor.cpp
    startscreen.h startscreen.cpp
    loginscreen.h loginscreen.cpp
    storyscreen.h storyscreen.cpp
    libretutscreen.h libretutscreen.cpp
    menuscreen.h menuscreen.cpp
    mapscreen.h mapscreen.cpp
    winscreen.h winscreen.cpp
    losescreen.h losescreen.cpp
    endingscreen.h endingscreen.cpp
    creditosscreen.h creditosscreen.cpp
    resultado.h
    usuario.h usuario.cpp
    gestorusuarios.h gestorusuarios.cpp
    gestoraudio.h gestoraudio.cpp
    efectossonido.h efectossonido.cpp
    resources.qrc
    powerup.h powerup.cpp
    estructuras.h
    rangocatalogo.h
    fisicabola.h fisicabola.cpp
    hilofisicas.h hilofisicas.cpp
    pausescreen.h pausescreen.cpp
    configscreen.h configscreen.cpp
    dialogointerno.h dialogointerno.cpp
    ajustessonido.h ajustessonido.cpp
    perfilscreen.h perfilscreen.cpp
    bolasscreen.h bolasscreen.cpp
    tutorialscreen.h tutorialscreen.cpp
    rankscreen.h rankscreen.cpp
    galeriascreen.h galeriascreen.cpp
    estrellaswidget.h estrellaswidget.cpp
)

target_link_libraries(BrickBreaker PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Multimedia
)

include(GNUInstallDirs)
install(TARGETS BrickBreaker
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Copia de la carpeta sounds junto al ejecutable en CADA compilacion (antes solo se copiaba al configurar,
# asi que si se borraba la carpeta de build o cambiaba un mp3, la musica dejaba de encontrarse).
add_custom_command(TARGET BrickBreaker POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/sounds" "$<TARGET_FILE_DIR:BrickBreaker>/sounds")

# Respaldo: ruta absoluta de la carpeta sounds del proyecto (el juego la usa si no encuentra la copia junto al ejecutable)
target_compile_definitions(BrickBreaker PRIVATE RUTA_SONIDOS_FUENTE="${CMAKE_CURRENT_SOURCE_DIR}/sounds")

# Instala tambien los archivos externos de audio para los backends que los prefieren.
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/sounds" DESTINATION ${CMAKE_INSTALL_BINDIR})
