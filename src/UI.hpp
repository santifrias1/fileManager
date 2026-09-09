#ifndef UI_HPP
#define UI_HPP

#include "FileManager.hpp"

class UI
{
private:
    FileManager& fileManager;

    int seleccion = 0;

public:
    UI(FileManager& fm);

    void iniciar();
};

#endif