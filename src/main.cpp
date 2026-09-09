#include "FileManager.hpp"
#include "UI.hpp"

int main()
{
    FileManager fm;

    UI ui(fm);

    ui.iniciar();

    return 0;
}