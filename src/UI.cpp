#include "UI.hpp"

#include <ncurses.h>

#include <algorithm>
#include <string>
#include <vector>

//==========================================
// Constructor
//==========================================

UI::UI(FileManager& fm)
    : fileManager(fm)
{
}

//==========================================
// Pedir texto
//==========================================

std::string UI::pedirTexto(const std::string& titulo)
{
    int altura = 8;
    int ancho = 60;

    // Ajustar el tamaño de la ventana si la terminal es pequeña.
    if (COLS < ancho + 4)
    {
        ancho = COLS - 4;
    }

    if (LINES < altura + 2)
    {
        altura = LINES - 2;
    }

    if (ancho < 30 || altura < 6)
    {
        return "";
    }

    int inicioY = (LINES - altura) / 2;
    int inicioX = (COLS - ancho) / 2;

    WINDOW* ventana = newwin(
        altura,
        ancho,
        inicioY,
        inicioX
    );

    if (ventana == nullptr)
    {
        return "";
    }

    keypad(ventana, TRUE);

    box(ventana, 0, 0);

    //==========================================
    // Titulo
    //==========================================

    wattron(ventana, COLOR_PAIR(1) | A_BOLD);

    mvwprintw(
        ventana,
        1,
        2,
        "%s",
        titulo.c_str()
    );

    wattroff(ventana, COLOR_PAIR(1) | A_BOLD);

    //==========================================
    // Campo de texto
    //==========================================

    mvwprintw(
        ventana,
        3,
        2,
        "Nombre: "
    );

    // Posicion inicial del cursor.
    int posicionX = 10;
    int posicionY = 3;

    wmove(
        ventana,
        posicionY,
        posicionX
    );

    // El maximo depende del ancho disponible.
    int maxCaracteres = ancho - posicionX - 3;

    if (maxCaracteres < 1)
    {
        maxCaracteres = 1;
    }

    //==========================================
    // Ayuda
    //==========================================

    wattron(ventana, COLOR_PAIR(5));

    mvwprintw(
        ventana,
        5,
        2,
        "ENTER Confirmar | ESC Cancelar"
    );

    wattroff(ventana, COLOR_PAIR(5));

    wrefresh(ventana);

    // Mostrar cursor.
    curs_set(1);

    // Volver a colocar el cursor en el campo de texto.
    // El mvwprintw() de la ayuda lo había movido.
    wmove(
        ventana,
        posicionY,
        posicionX
    );

    wrefresh(ventana);

    std::string texto;

    while (true)
    {
        int tecla = wgetch(ventana);

        //======================================
        // ESC -> cancelar
        //======================================

        if (tecla == 27)
        {
            texto.clear();
            break;
        }

        //======================================
        // ENTER -> confirmar
        //======================================

        if (tecla == 10 || tecla == KEY_ENTER)
        {
            break;
        }

        //======================================
        // BACKSPACE
        //======================================

        if (
            tecla == KEY_BACKSPACE ||
            tecla == 127 ||
            tecla == 8
        )
        {
            if (!texto.empty())
            {
                texto.pop_back();

                int nuevaPosicionX =
                    posicionX + static_cast<int>(texto.length());

                mvwaddch(
                    ventana,
                    posicionY,
                    nuevaPosicionX,
                    ' '
                );

                wmove(
                    ventana,
                    posicionY,
                    nuevaPosicionX
                );

                wrefresh(ventana);
            }

            continue;
        }

        //======================================
        // Caracteres normales
        //======================================

        if (
            tecla >= 32 &&
            tecla <= 126 &&
            static_cast<int>(texto.length()) < maxCaracteres
        )
        {
            texto += static_cast<char>(tecla);

            waddch(
                ventana,
                tecla
            );

            wrefresh(ventana);
        }
    }

    // Ocultar cursor nuevamente.
    curs_set(0);

    delwin(ventana);

    // Forzar redibujado de la pantalla principal.
    touchwin(stdscr);
    refresh();

    return texto;
}

//==========================================
// Mostrar mensaje
//==========================================

void UI::mostrarMensaje(const std::string& mensaje)
{
    int altura = 7;
    int ancho = 60;

    // Ajustar ancho según el tamaño de la terminal.
    if (COLS < ancho + 4)
    {
        ancho = COLS - 4;
    }

    if (ancho < 30)
    {
        ancho = 30;
    }

    if (COLS < ancho + 2)
    {
        ancho = COLS - 2;
    }

    if (ancho < 20 || LINES < altura + 2)
    {
        return;
    }

    int inicioY = (LINES - altura) / 2;
    int inicioX = (COLS - ancho) / 2;

    WINDOW* ventana = newwin(
        altura,
        ancho,
        inicioY,
        inicioX
    );

    if (ventana == nullptr)
    {
        return;
    }

    keypad(ventana, TRUE);

    box(ventana, 0, 0);

    //==========================================
    // Mensaje
    //==========================================

    wattron(ventana, COLOR_PAIR(6) | A_BOLD);

    mvwprintw(
        ventana,
        1,
        2,
        "Mensaje"
    );

    wattroff(ventana, COLOR_PAIR(6) | A_BOLD);

    mvwprintw(
        ventana,
        3,
        2,
        "%s",
        mensaje.c_str()
    );

    //==========================================
    // Ayuda
    //==========================================

    wattron(ventana, COLOR_PAIR(5));

    mvwprintw(
        ventana,
        5,
        2,
        "Presione una tecla para continuar..."
    );

    wattroff(ventana, COLOR_PAIR(5));

    wrefresh(ventana);

    wgetch(ventana);

    delwin(ventana);

    touchwin(stdscr);
    refresh();
}

//==========================================
// Iniciar interfaz
//==========================================

void UI::iniciar()
{
    //==========================================
    // Inicializar ncurses
    //==========================================

    initscr();

    cbreak();
    noecho();

    keypad(stdscr, TRUE);

    curs_set(0);

    //==========================================
    // Inicializar colores
    //==========================================

    if (has_colors())
    {
        start_color();

        // Titulo
        init_pair(
            1,
            COLOR_CYAN,
            COLOR_BLACK
        );

        // Ruta actual
        init_pair(
            2,
            COLOR_YELLOW,
            COLOR_BLACK
        );

        // Directorios
        init_pair(
            3,
            COLOR_BLUE,
            COLOR_BLACK
        );

        // Archivos
        init_pair(
            4,
            COLOR_WHITE,
            COLOR_BLACK
        );

        // Ayuda / controles
        init_pair(
            5,
            COLOR_GREEN,
            COLOR_BLACK
        );

        // Informacion seleccionada
        init_pair(
            6,
            COLOR_MAGENTA,
            COLOR_BLACK
        );

        // Elemento seleccionado
        init_pair(
            7,
            COLOR_BLACK,
            COLOR_WHITE
        );
    }

    //==========================================
    // Variables de navegacion
    //==========================================

    bool ejecutando = true;

    int seleccion = 0;
    int inicioLista = 0;

    while (ejecutando)
    {
        clear();

        //======================================
        // Obtener contenido actual
        //======================================

        auto contenido =
            fileManager.obtenerContenido();

        int cantidadElementos =
            static_cast<int>(contenido.size());

        //======================================
        // Ajustar seleccion
        //======================================

        if (cantidadElementos == 0)
        {
            seleccion = 0;
            inicioLista = 0;
        }
        else
        {
            if (seleccion >= cantidadElementos)
            {
                seleccion = cantidadElementos - 1;
            }

            if (seleccion < 0)
            {
                seleccion = 0;
            }
        }

        //======================================
        // Cantidad de filas disponibles
        //======================================

        int filasDisponibles = LINES - 15;

        if (filasDisponibles < 1)
        {
            filasDisponibles = 1;
        }

        //======================================
        // Ajustar scroll
        //======================================

        if (seleccion < inicioLista)
        {
            inicioLista = seleccion;
        }

        if (
            seleccion >=
            inicioLista + filasDisponibles
        )
        {
            inicioLista =
                seleccion - filasDisponibles + 1;
        }

        if (inicioLista < 0)
        {
            inicioLista = 0;
        }

        //======================================
        // Titulo
        //======================================

        attron(COLOR_PAIR(1) | A_BOLD);

        mvprintw(
            1,
            2,
            "Mini File Manager v0.7.0"
        );

        attroff(COLOR_PAIR(1) | A_BOLD);

        //======================================
        // Ruta actual
        //======================================

        attron(COLOR_PAIR(2));

        mvprintw(
            3,
            2,
            "Ruta: %s",
            fileManager.getCurrentPath().c_str()
        );

        attroff(COLOR_PAIR(2));

        //======================================
        // Lista
        //======================================

        if (cantidadElementos == 0)
        {
            mvprintw(
                7,
                4,
                "(Directorio vacio)"
            );
        }
        else
        {
            // Indicador superior.
            if (inicioLista > 0)
            {
                attron(COLOR_PAIR(5));

                mvprintw(
                    6,
                    4,
                    "[^] More items above..."
                );

                attroff(COLOR_PAIR(5));
            }

            for (
                int i = 0;
                i < filasDisponibles &&
                inicioLista + i < cantidadElementos;
                ++i
            )
            {
                int indice = inicioLista + i;

                const auto& entrada =
                    contenido[indice];

                int fila = 7 + i;

                bool esDirectorio =
                    entrada.is_directory();

                //==================================
                // Elemento seleccionado
                //==================================

                if (indice == seleccion)
                {
                    attron(
                        COLOR_PAIR(7) |
                        A_BOLD
                    );
                }
                else
                {
                    if (esDirectorio)
                    {
                        attron(
                            COLOR_PAIR(3)
                        );
                    }
                    else
                    {
                        attron(
                            COLOR_PAIR(4)
                        );
                    }
                }

                //==================================
                // Mostrar elemento
                //==================================

                if (esDirectorio)
                {
                    mvprintw(
                        fila,
                        4,
                        "[DIR]  %s",
                        entrada.path()
                            .filename()
                            .string()
                            .c_str()
                    );
                }
                else
                {
                    mvprintw(
                        fila,
                        4,
                        "[FILE] %s",
                        entrada.path()
                            .filename()
                            .string()
                            .c_str()
                    );
                }

                //==================================
                // Restaurar atributos
                //==================================

                if (indice == seleccion)
                {
                    attroff(
                        COLOR_PAIR(7) |
                        A_BOLD
                    );
                }
                else
                {
                    if (esDirectorio)
                    {
                        attroff(
                            COLOR_PAIR(3)
                        );
                    }
                    else
                    {
                        attroff(
                            COLOR_PAIR(4)
                        );
                    }
                }
            }

            //======================================
            // Indicador inferior
            //======================================

            if (
                inicioLista + filasDisponibles <
                cantidadElementos
            )
            {
                attron(COLOR_PAIR(5));

                mvprintw(
                    LINES - 9,
                    4,
                    "[v] More items below..."
                );

                attroff(COLOR_PAIR(5));
            }
        }

        //==========================================
        // Panel de informacion
        //==========================================

        if (
            cantidadElementos > 0 &&
            seleccion >= 0 &&
            seleccion < cantidadElementos
        )
        {
            const auto& seleccionActual =
                contenido[seleccion];

            attron(
                COLOR_PAIR(6) |
                A_BOLD
            );

            mvprintw(
                LINES - 7,
                2,
                "Informacion:"
            );

            attroff(
                COLOR_PAIR(6) |
                A_BOLD
            );

            mvprintw(
                LINES - 6,
                4,
                "Nombre: %s",
                seleccionActual.path()
                    .filename()
                    .string()
                    .c_str()
            );

            mvprintw(
                LINES - 5,
                4,
                "Tipo: %s",
                seleccionActual.is_directory()
                    ? "Directorio"
                    : "Archivo"
            );

            if (!seleccionActual.is_directory())
            {
                mvprintw(
                    LINES - 4,
                    4,
                    "Tamano: %lld bytes",
                    static_cast<long long>(
                        fileManager.obtenerTamanio(
                            seleccionActual.path()
                        )
                    )
                );
            }
        }

        //==========================================
        // Controles
        //==========================================

        attron(
            COLOR_PAIR(5) |
            A_BOLD
        );

        mvprintw(
            LINES - 2,
            2,
            "UP/DOWN Seleccionar | Enter Abrir | N Nuevo | D Directorio | R Renombrar | Delete Eliminar | Backspace Atras | Q Salir"
        );

        attroff(
            COLOR_PAIR(5) |
            A_BOLD
        );

        refresh();

        //==========================================
        // Entrada de teclado
        //==========================================

        int tecla = getch();

        switch (tecla)
        {
            //======================================
            // Mover arriba
            //======================================

            case KEY_UP:
            {
                if (cantidadElementos > 0)
                {
                    seleccion--;

                    if (seleccion < 0)
                    {
                        seleccion =
                            cantidadElementos - 1;
                    }
                }

                break;
            }

            //======================================
            // Mover abajo
            //======================================

            case KEY_DOWN:
            {
                if (cantidadElementos > 0)
                {
                    seleccion++;

                    if (
                        seleccion >=
                        cantidadElementos
                    )
                    {
                        seleccion = 0;
                    }
                }

                break;
            }

            //======================================
            // Crear archivo
            //======================================

            case 'n':
            case 'N':
            {
                std::string nombre =
                    pedirTexto("Crear archivo");

                if (!nombre.empty())
                {
                    bool exito =
                        fileManager.crearArchivo(nombre);

                    if (exito)
                    {
                        mostrarMensaje(
                            "Archivo creado correctamente."
                        );
                    }
                    else
                    {
                        mostrarMensaje(
                            "No se pudo crear el archivo."
                        );
                    }

                    seleccion = 0;
                    inicioLista = 0;
                }

                break;
            }

            //======================================
            // Crear directorio
            //======================================

            case 'd':
            case 'D':
            {
                std::string nombre =
                    pedirTexto("Crear directorio");

                if (!nombre.empty())
                {
                    bool exito =
                        fileManager.crearCarpeta(nombre);

                    if (exito)
                    {
                        mostrarMensaje(
                            "Directorio creado correctamente."
                        );
                    }
                    else
                    {
                        mostrarMensaje(
                            "No se pudo crear el directorio."
                        );
                    }

                    seleccion = 0;
                    inicioLista = 0;
                }   

                break;
            }

            //======================================
            // Renombrar elemento
            //======================================

            case 'r':
            case 'R':
            {
                if (!contenido.empty())
                {
                    const auto& seleccionado =
                        contenido[seleccion];

                    std::string nombreActual =
                        seleccionado.path()
                            .filename()
                            .string();

                    std::string nuevoNombre =
                        pedirTexto(
                            "Renombrar: " + nombreActual
                        );

                    if (!nuevoNombre.empty())
                    {
                        bool exito =
                            fileManager.renombrar(
                            nombreActual,
                            nuevoNombre
                            );

                        if (exito)
                        {
                            mostrarMensaje(
                                "Elemento renombrado correctamente."
                            );
                        }
                        else
                        {
                            mostrarMensaje(
                                "No se pudo renombrar el elemento."
                            );
                        }
                    }
                }

                break;
            }

            //======================================
            // Eliminar elemento
            //======================================

            case KEY_DC:
            {
                if (!contenido.empty())
                {
                    const auto& seleccionado =
                        contenido[seleccion];

                    std::string nombre =
                        seleccionado.path()
                            .filename()
                            .string();

                    // Crear ventana de confirmacion.
                    int altura = 7;
                    int ancho = 60;

                    int inicioY =
                        (LINES - altura) / 2;

                    int inicioX =
                        (COLS - ancho) / 2;

                    WINDOW* ventana =
                        newwin(
                            altura,
                            ancho,
                            inicioY,
                            inicioX
                        );

                    if (ventana != nullptr)
                    {
                        keypad(ventana, TRUE);

                        box(ventana, 0, 0);

                        wattron(
                        ventana,
                        COLOR_PAIR(6) | A_BOLD
                        );

                        mvwprintw(
                            ventana,
                            1,
                            2,
                            "Confirmar eliminacion"
                        );

                        wattroff(
                            ventana,
                            COLOR_PAIR(6) | A_BOLD
                        );

                        mvwprintw(
                            ventana,
                            3,
                            2,
                            "Eliminar \"%s\"?",
                            nombre.c_str()
                        );

                        wattron(
                            ventana,
                            COLOR_PAIR(5) | A_BOLD
                        );

                        mvwprintw(
                            ventana,
                            5,
                            2,
                            "Y = Si | N = No"
                        );

                        wattroff(
                            ventana,
                            COLOR_PAIR(5) | A_BOLD
                        );

                        wrefresh(ventana);

                        int respuesta =
                            wgetch(ventana);

                        delwin(ventana);

                        touchwin(stdscr);
                        refresh();

                        //==================================
                        // Confirmar eliminacion
                        //==================================

                        if (
                            respuesta == 'y' ||
                            respuesta == 'Y'
                        )
                        {
                            bool exito =
                                fileManager.eliminarArchivo(
                                    nombre
                                );

                            if (exito)
                            {
                                mostrarMensaje(
                                    "Elemento eliminado correctamente."
                                );

                                // La lista cambio.
                                if (seleccion > 0)
                                {
                                    seleccion--;
                                }

                                inicioLista = 0;
                            }
                            else
                            {
                                mostrarMensaje(
                                    "No se pudo eliminar el elemento."
                                );
                            }
                        }
                    }
                }

                break;
            }

            //======================================
            // Backspace -> directorio anterior
            //======================================

            case KEY_BACKSPACE:
            case 127:
            case 8:
            {
                fileManager.cambiarDirectorio(
                    ".."
                );

                seleccion = 0;
                inicioLista = 0;

                break;
            }

            //======================================
            // Enter -> abrir directorio
            //======================================

            case 10:
            case KEY_ENTER:
            {
                if (
                    cantidadElementos > 0 &&
                    seleccion >= 0 &&
                    seleccion < cantidadElementos
                )
                {
                    const auto& entrada =
                        contenido[seleccion];

                    if (entrada.is_directory())
                    {
                        fileManager.cambiarDirectorio(
                            entrada.path().filename().string()
                        );

                        seleccion = 0;
                        inicioLista = 0;
                    }
                }

                break;
            }

            //======================================
            // F5 -> actualizar
            //======================================

            case KEY_F(5):
            {
                // El contenido se vuelve a obtener
                // automaticamente en la siguiente
                // iteracion del bucle.
                break;
            }

            //======================================
            // Salir
            //======================================

            case 'q':
            case 'Q':
            {
                ejecutando = false;

                break;
            }

            default:
            {
                break;
            }
        }
    }

    //==========================================
    // Finalizar ncurses
    //==========================================

    endwin();
}