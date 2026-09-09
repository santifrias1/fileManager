#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include <string>
#include <filesystem>
#include <vector>

class FileManager
{
private:
    std::filesystem::path currentPath;

public:
    FileManager();

    std::filesystem::path getCurrentPath() const;

    void listarArchivos();
    void crearArchivo(const std::string& nombre);
    void eliminarArchivo(const std::string& nombre);
    void cambiarDirectorio(const std::string& ruta);
    void crearCarpeta(const std::string& nombre);
    void renombrar(const std::string& viejoNombre, const std::string& nuevoNombre);
    void copiarArchivo(const std::string& origen, const std::string& destino);
    void moverArchivo(const std::string& origen, const std::string& destino);
    void mostrarTamanio(const std::string& nombre);
    void ejecutarComando(const std::string& comando);
    void mostrarInterfaz() const;
    void mostrarAyuda() const;
    void limpiarPantalla() const;
    void mostrarInfo(const std::string& nombre);
    void mostrarArbol() const;
    std::vector<std::filesystem::directory_entry> obtenerContenido() const;
    uintmax_t obtenerTamanio(const std::filesystem::path& ruta) const;
};

#endif