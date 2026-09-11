#ifndef UI_HPP
#define UI_HPP

#include "FileManager.hpp"
#include <string>

class UI
{
private:
    FileManager& fileManager;

    int seleccion = 0;

    //==========================================
    // Dialogos
    //==========================================

    // Solicita texto al usuario mediante
    // una ventana de ncurses.
    std::string pedirTexto(
        const std::string& titulo
    );

    // Muestra un mensaje en una ventana
    // y espera a que el usuario presione una tecla.
    void mostrarMensaje(
        const std::string& mensaje
    );

public:
    UI(FileManager& fm);

    void iniciar();
};

#endif