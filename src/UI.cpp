#include "UI.hpp"

#include <ncurses.h>
#include <string>
#include <vector>

UI::UI(FileManager& fm)
    : fileManager(fm)
{
}

void UI::iniciar()
{
    initscr();

    noecho();

    keypad(stdscr, TRUE);

    cbreak();

    //==========================================
    // Colores
    //==========================================

    start_color();
    use_default_colors();

    init_pair(1, COLOR_CYAN, -1);           // Titulo
    init_pair(2, COLOR_YELLOW, -1);         // Ruta
    init_pair(3, COLOR_BLUE, -1);           // Directorios
    init_pair(4, COLOR_WHITE, -1);          // Archivos
    init_pair(5, COLOR_GREEN, -1);          // Barra inferior
    init_pair(6, COLOR_MAGENTA, -1);        // Panel informacion
    init_pair(7, COLOR_BLACK, COLOR_WHITE); // Elemento seleccionado

    bool running = true;

    //==========================================
    // Posicion inicial del scroll
    //==========================================

    int inicioLista = 0;

    while (running)
    {
        clear();

        //==========================================
        // Marco principal
        //==========================================

        box(stdscr, 0, 0);

        //==========================================
        // Titulo
        //==========================================

        attron(COLOR_PAIR(1) | A_BOLD);

        mvprintw(
            1,
            2,
            "Mini File Manager v0.6.6"
        );

        attroff(COLOR_PAIR(1) | A_BOLD);

        //==========================================
        // Ruta actual
        //==========================================

        attron(COLOR_PAIR(2) | A_BOLD);

        mvprintw(
            3,
            2,
            "Ruta Actual:"
        );

        attroff(COLOR_PAIR(2) | A_BOLD);

        std::string ruta =
            fileManager.getCurrentPath().string();

        attron(COLOR_PAIR(2));

        mvprintw(
            4,
            2,
            "%s",
            ruta.c_str()
        );

        attroff(COLOR_PAIR(2));

        //==========================================
        // Separador
        //==========================================

        mvhline(
            6,
            1,
            ACS_HLINE,
            COLS - 2
        );

        //==========================================
        // Contenido del directorio
        //==========================================

        auto contenido =
            fileManager.obtenerContenido();

        //==========================================
        // Ajustar seleccion
        //==========================================

        if (!contenido.empty())
        {
            if (seleccion >= contenido.size())
            {
                seleccion = contenido.size() - 1;
            }
        }
        else
        {
            seleccion = 0;
            inicioLista = 0;
        }

        //==========================================
        // Cantidad de filas disponibles
        //
        // La lista comienza en la fila 7
        // y termina antes del panel inferior.
        //==========================================

        int filasDisponibles = LINES - 15;

        if (filasDisponibles < 1)
        {
            filasDisponibles = 1;
        }

        //==========================================
        // SCROLL
        //==========================================

        if (!contenido.empty())
        {
            // Si la seleccion sube por encima
            // de la zona visible.
            if (static_cast<int>(seleccion) < inicioLista)
            {
                inicioLista =
                    static_cast<int>(seleccion);
            }

            // Si la seleccion baja por debajo
            // de la zona visible.
            if (static_cast<int>(seleccion)
                >= inicioLista + filasDisponibles)
            {
                inicioLista =
                    static_cast<int>(seleccion)
                    - filasDisponibles
                    + 1;
            }

            // Seguridad para no tener un inicio
            // fuera de los limites.
            if (inicioLista < 0)
            {
                inicioLista = 0;
            }
        }

        //==========================================
        // Indicador de elementos anteriores
        //==========================================

        if (inicioLista > 0)
        {
            attron(COLOR_PAIR(5) | A_BOLD);

            mvprintw(
                7,
                4,
                "[^] More items above..."
            );

            attroff(COLOR_PAIR(5) | A_BOLD);
        }

        //==========================================
        // Mostrar contenido visible
        //==========================================

        int fila = 7;

        int ultimoElementoVisible =
            inicioLista + filasDisponibles;

        if (ultimoElementoVisible >
            static_cast<int>(contenido.size()))
        {
            ultimoElementoVisible =
                contenido.size();
        }

        for (
            int i = inicioLista;
            i < ultimoElementoVisible;
            i++
        )
        {
            auto entry = contenido[i];

            std::string nombre =
                entry.path().filename().string();

            //==========================================
            // Identificar tipo de elemento
            //==========================================

            if (entry.is_directory())
            {
                nombre =
                    "[DIR]  " + nombre;
            }
            else
            {
                nombre =
                    "[FILE] " + nombre;
            }

            //==========================================
            // Color de seleccion
            //==========================================

            if (i == static_cast<int>(seleccion))
            {
                attron(COLOR_PAIR(7));
            }
            else
            {
                if (entry.is_directory())
                {
                    attron(COLOR_PAIR(3));
                }
                else
                {
                    attron(COLOR_PAIR(4));
                }
            }

            //==========================================
            // Mostrar elemento
            //==========================================

            mvprintw(
                fila,
                4,
                "%s",
                nombre.c_str()
            );

            //==========================================
            // Quitar color
            //==========================================

            if (i == static_cast<int>(seleccion))
            {
                attroff(COLOR_PAIR(7));
            }
            else
            {
                if (entry.is_directory())
                {
                    attroff(COLOR_PAIR(3));
                }
                else
                {
                    attroff(COLOR_PAIR(4));
                }
            }

            fila++;
        }

        //==========================================
        // Indicador de elementos siguientes
        //==========================================

        if (
            inicioLista + filasDisponibles
            < static_cast<int>(contenido.size())
        )
        {
            attron(COLOR_PAIR(5) | A_BOLD);

            mvprintw(
                LINES - 9,
                4,
                "[v] More items below..."
            );

            attroff(COLOR_PAIR(5) | A_BOLD);
        }

        //==========================================
        // Directorio vacio
        //==========================================

        if (contenido.empty())
        {
            attron(COLOR_PAIR(4));

            mvprintw(
                7,
                4,
                "[Empty directory]"
            );

            attroff(COLOR_PAIR(4));
        }

        //==========================================
        // Panel de informacion
        //==========================================

        mvhline(
            LINES - 8,
            1,
            ACS_HLINE,
            COLS - 2
        );

        if (!contenido.empty())
        {
            const auto& seleccionado =
                contenido[seleccion];

            std::string nombre =
                seleccionado.path().filename().string();

            std::string tipo =
                seleccionado.is_directory()
                ? "Directorio"
                : "Archivo";

            uintmax_t tamanio = 0;

            if (!seleccionado.is_directory())
            {
                tamanio =
                    fileManager.obtenerTamanio(
                        seleccionado.path()
                    );
            }

            attron(
                COLOR_PAIR(6) | A_BOLD
            );

            mvprintw(
                LINES - 7,
                2,
                "Elemento seleccionado"
            );

            mvprintw(
                LINES - 6,
                4,
                "Nombre : %s",
                nombre.c_str()
            );

            mvprintw(
                LINES - 5,
                4,
                "Tipo   : %s",
                tipo.c_str()
            );

            if (seleccionado.is_directory())
            {
                mvprintw(
                    LINES - 4,
                    4,
                    "Tamano : ---"
                );
            }
            else
            {
                mvprintw(
                    LINES - 4,
                    4,
                    "Tamano : %llu bytes",
                    static_cast<unsigned long long>(
                        tamanio
                    )
                );
            }

            attroff(
                COLOR_PAIR(6) | A_BOLD
            );
        }

                //==========================================
        // Barra inferior
        //==========================================

        mvhline(
            LINES - 2,
            1,
            ACS_HLINE,
            COLS - 2
        );

        attron(
            COLOR_PAIR(5) | A_BOLD
        );

        mvprintw(
            LINES - 1,
            2,
            "UP/DOWN Seleccionar | Enter Abrir | Backspace Atras | Q Salir"
        );

        attroff(
            COLOR_PAIR(5) | A_BOLD
        );

        //==========================================
        // Actualizar pantalla
        //==========================================

        refresh();

        int tecla = getch();

        //==========================================
        // Controles
        //==========================================

        switch (tecla)
        {
            //======================================
            // Mover hacia arriba
            //======================================

            case KEY_UP:
            {
                if (seleccion > 0)
                {
                    seleccion--;
                }

                break;
            }

            //======================================
            // Mover hacia abajo
            //======================================

            case KEY_DOWN:
            {
                if (
                    !contenido.empty() &&
                    seleccion <
                    static_cast<int>(contenido.size()) - 1
                )
                {
                    seleccion++;
                }

                break;
            }

            //======================================
            // Volver al directorio anterior
            //======================================

            case KEY_BACKSPACE:
            case 127:
            case 8:
            {
                fileManager.cambiarDirectorio("..");

                seleccion = 0;

                // Al cambiar de directorio
                // volvemos al principio de la lista.
                inicioLista = 0;

                break;
            }

            //======================================
            // Abrir directorio
            //======================================

            case 10:
            {
                if (!contenido.empty())
                {
                    const auto& seleccionado =
                        contenido[seleccion];

                    if (seleccionado.is_directory())
                    {
                        fileManager.cambiarDirectorio(
                            seleccionado.path()
                            .filename()
                            .string()
                        );

                        seleccion = 0;

                        // Comenzar desde el principio
                        // del nuevo directorio.
                        inicioLista = 0;
                    }
                }

                break;
            }

            //======================================
            // Salir
            //======================================

            case 'q':
            case 'Q':
            {
                running = false;

                break;
            }

            //======================================
            // F5 - Refrescar
            //======================================

            case KEY_F(5):
            {
                // El contenido se vuelve a obtener
                // automáticamente en la siguiente
                // iteración del while.
                break;
            }

            //======================================
            // Tecla desconocida
            //======================================

            default:
            {
                break;
            }
        }
    }

    //==============================================
    // Finalizar ncurses
    //==============================================

    endwin();
}