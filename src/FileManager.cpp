#include "FileManager.hpp"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>

namespace fs = std::filesystem;

FileManager::FileManager()
{
    currentPath = fs::current_path();
}

std::filesystem::path FileManager::getCurrentPath() const
{
    return currentPath;
}

void FileManager::listarArchivos()
{
    std::cout << "\n--- ARCHIVOS ---\n";

    for(const auto& entry : fs::directory_iterator(currentPath))
    {
        if(fs::is_directory(entry))
        {
            std::cout << "[DIR] " << entry.path().filename().string() << "\n";
        }
        else
        {
            std::cout << "[FILE] " << entry.path().filename().string() << "\n";
        }
    }
}

bool FileManager::crearArchivo(const std::string& nombre)
{
    fs::path ruta = currentPath / nombre;

    // No sobrescribir un archivo existente.
    if (fs::exists(ruta))
    {
        std::cout
            << "Ya existe un archivo o directorio con ese nombre.\n";

        return false;
    }

    std::ofstream archivo(ruta);

    if (archivo)
    {
        std::cout
            << "Archivo creado: "
            << nombre
            << "\n";

        return true;
    }

    std::cout
        << "Error al crear el archivo.\n";

    return false;
}

bool FileManager::eliminarArchivo(const std::string& nombre)
{
    try
    {
        fs::path ruta = currentPath / nombre;

        if (fs::remove(ruta))
        {
            std::cout << "Elemento eliminado: " << nombre << "\n";
            return true;
        }

        std::cout << "No se pudo eliminar el elemento.\n";
        return false;
    }
    catch (const fs::filesystem_error& e)
    {
        std::cout << "Error al eliminar: " << e.what() << "\n";
        return false;
    }
}

void FileManager::cambiarDirectorio(const std::string& ruta)
{
    fs::path nuevaRuta;

    if(!ruta.empty() && ruta[0] == '~')
    {
        const char* home;

        /* Windows */
    #ifdef _WIN32
        home = std::getenv("USERPROFILE");

        /* Linux */
    #else
        home = std::getenv("HOME");
    #endif

        if(home != nullptr)
        {
            nuevaRuta = fs::path(home) / ruta.substr(2);
        }
    }
    else
    {
        nuevaRuta = currentPath / ruta;
    }

    if(fs::exists(nuevaRuta) && fs::is_directory(nuevaRuta))
    {
        currentPath = fs::canonical(nuevaRuta);
        std::cout << "Directorio cambiado exitosamente!\n";
    }
    else
    {
        std::cout << "La carpeta no existe.\n";
    }
}

bool FileManager::crearCarpeta(const std::string& nombre)
{
    if (fs::create_directory(currentPath / nombre))
    {
        std::cout
            << "Carpeta creada correctamente!\n";

        return true;
    }

    std::cout
        << "No se pudo crear la carpeta.\n";

    return false;
}

bool FileManager::renombrar(
    const std::string& viejoNombre,
    const std::string& nuevoNombre
)
{
    try
    {
        fs::rename(
            currentPath / viejoNombre,
            currentPath / nuevoNombre
        );

        std::cout
            << "Renombrado correctamente!\n";

        return true;
    }
    catch (const fs::filesystem_error& e)
    {
        std::cout
            << "Error: "
            << e.what()
            << '\n';

        return false;
    }
}

void FileManager::copiarArchivo(const std::string& origen, const std::string& destino)
{
    try
    {
        fs::copy_file(currentPath / origen, currentPath / destino, fs::copy_options::overwrite_existing);
        std::cout << "Archivo copiado correctamente!\n";
    }
    catch(const fs::filesystem_error& e)
    {
        std::cout << "Error: " << e.what() << '\n';
    }
    
}

void FileManager::moverArchivo(const std::string& origen, const std::string& destino)
{
    try
    {
        fs::rename(currentPath / origen, currentPath / destino);
        std::cout << "Archivo movido correctamente!\n";
    }
    catch(const fs::filesystem_error& e)
    {
        std::cout << "Error: " << e.what() << '\n';
    }
    
}

void FileManager::mostrarTamanio(const std::string& nombre)
{
    try
    {
        auto ruta = currentPath / nombre;

        if(fs::is_regular_file(ruta))
        {
            std::cout << "Tamanio: " << fs::file_size(ruta) << " bytes.\n";
        }
        else
        {
            std::cout << "No es un archivo regular.\n";
        }
    }
    catch(const fs::filesystem_error& e)
    {
        std::cout << "Error: " << e.what() << '\n';
    }
    
}

void FileManager::ejecutarComando(const std::string& comando)
{
    std::stringstream ss(comando);

    std::string accion;
    ss >> accion;

    if (accion == "ls")
    {
        listarArchivos();
    }
    else if (accion == "help")
    {
        mostrarAyuda();
    }
    else if (accion == "pwd")
    {
        std::cout << currentPath << '\n';
    }
    else if (accion == "cd")
    {
        std::string ruta;
        ss >> ruta;

        cambiarDirectorio(ruta);
    }
    else if (accion == "touch")
    {
        std::string nombre;
        ss >> nombre;

        crearArchivo(nombre);
    }
    else if (accion == "rm")
    {
        std::string nombre;
        ss >> nombre;

        eliminarArchivo(nombre);
    }
    else if (accion == "mkdir")
    {
        std::string nombre;
        ss >> nombre;

        crearCarpeta(nombre);
    }
    else if (accion == "rename")
    {
        std::string viejoNombre;
        std::string nuevoNombre;

        ss >> viejoNombre >> nuevoNombre;

        renombrar(viejoNombre, nuevoNombre);
    }
    else if (accion == "cp")
    {
        std::string origen;
        std::string destino;

        ss >> origen >> destino;

        copiarArchivo(origen, destino);
    }
    else if (accion == "mv")
    {
        std::string origen;
        std::string destino;

        ss >> origen >> destino;

        moverArchivo(origen, destino);
    }
    else if (accion == "size")
    {
        std::string nombre;
        ss >> nombre;

        mostrarTamanio(nombre);
    }
    else if (accion == "clear")
    {
        limpiarPantalla();
    }
    else if (accion == "info")
    {
        std::string nombre;
        ss >> nombre;

        mostrarInfo(nombre);
    }
    else if (accion == "tree")
    {
        mostrarArbol();
    }
    else if (!accion.empty())
    {
        std::cout << "Comando desconocido\n";
    }
}

void FileManager::mostrarInterfaz() const
{
    std::cout << "\n=================================\n";
    std::cout << "OS: ";

    #ifdef _WIN32
    std::cout << "Windows";
    #elif __linux__
    std::cout << "Linux";
    #elif __APPLE__
    std::cout << "macOS";
    #else
    std::cout << "Unknown";
    #endif

    std::cout << "\n=================================\n";
    std::cout << " Mini File Manager v0.5.2\n";
    std::cout << "=================================\n";
    std::cout << currentPath << '\n';
    std::cout << "=================================\n";
}

void FileManager::mostrarAyuda() const
{
    std::cout << "\n========== HELP ==========\n";

    std::cout << "ls                 - Listar archivos y directorios\n";
    std::cout << "pwd                - Mostrar directorio actual\n";
    std::cout << "cd <path>          - Cambiar directorio actual\n";

    std::cout << "touch <file>       - Crear un archivo nuevo\n";
    std::cout << "rm <file>          - Eliminar un archivo\n";

    std::cout << "mkdir <directory>  - Crear un directorio nuevo\n";

    std::cout << "rename <old> <new> - Renombrar archivo o directorio\n";

    std::cout << "cp <src> <dest>    - Copiar un archivo\n";
    std::cout << "mv <src> <dest>    - Mover un archivo\n";

    std::cout << "size <file>        - Mostrar tamaño del archivo\n";

    std::cout << "info <name>        - Mostrar información del archivo\n";
    std::cout << "tree               - Mostrar árbol de directorios\n";

    std::cout << "clear              - Limpiar la pantalla\n";

    std::cout << "help               - Mostrar ayuda\n";
    std::cout << "exit               - Salir del programa\n";

    std::cout << "==========================\n";
}

void FileManager::limpiarPantalla() const
{
#ifdef _WIN32
    /* Windows */
    system("cls");
#else
    /* Linux */
    system("clear");
#endif
}

void FileManager::mostrarInfo(const std::string& nombre)
{
    try
    {
        fs::path ruta = currentPath / nombre;

        if(!fs::exists(ruta))
        {
            std::cout << "No se ha encontrado el archivo o el directorio.\n";
            return;
        }

        std::cout << "\n===== INFO =====\n";
        std::cout << "Nombre: " << ruta.filename().string() << '\n';

        if(fs::is_directory(ruta))
        {
            std::cout << "Tipo: Directorio\n";
        }
        else
        {
            std::cout << "Tipo: Archivo\n";
            std::cout << "Tamaño: " << fs::file_size(ruta) << " bytes\n";
        }

        std::cout << "Ruta: " << fs::canonical(ruta) << '\n';

        std::cout << "================\n";
    }
    catch(const fs::filesystem_error& e)
    {
        std::cout << "Error: " << e.what() << '\n';
    }
}

void FileManager::mostrarArbol() const
{
    std::cout << '\n' << currentPath.filename() << '\n';

    for(const auto& entry : fs::recursive_directory_iterator(currentPath))
    {
        std::cout << entry.path().lexically_relative(currentPath) << '\n';
    }
}

std::vector<fs::directory_entry> FileManager::obtenerContenido() const
{
    std::vector<fs::directory_entry> contenido;

    for (const auto& entry : fs::directory_iterator(currentPath))
    {
        contenido.push_back(entry);
    }

    return contenido;
}

uintmax_t FileManager::obtenerTamanio(const fs::path& ruta) const
{
    if (fs::exists(ruta) && fs::is_regular_file(ruta))
    {
        return fs::file_size(ruta);
    }

    return 0;
}