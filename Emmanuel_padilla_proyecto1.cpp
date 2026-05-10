#include <iostream>
#include <string>
#include <cctype>
#include <thread>
#include <chrono>
#include <iomanip>
#include <conio.h>
#include <vector>
#include <fstream>
#include <sstream>


using namespace std;

// CONSTANTES
const int max_pasajeros = 4, max_maletas = 2, totaldestinos = 5;
// VARIABLES GENERALES
int opcion = 0, selec_aero = 0, cantidad_pasajeros = 0, posicion_destino = 0;
// VARIABLES DE FECHAS
int dia_s, mes_s, ano_s;
int dia_r, mes_r, ano_r;
//VARIABLES AUXILIARES
int i, j, k, p;
bool gendestino = false, reserva_activa = false, valido = false, regis_aero = false;
char confirmacion, salir;
//================ STRINGS =================
string nombre, solicitud_codigo, asiento, fecha_salida, fecha_regreso;
string usuario_ing, password_ing = "";
//================ ARREGLOS =================

vector<string> pasajeros;
vector<string> documentos;
vector<string> asientos;
vector<int> maletas;

// DATOS DE DESTINOS
const string codigos[totaldestinos] = {"MIA","CUN","MDE","ESP","LAX"};
const string ciudades[totaldestinos] = {"Miami","Cancun","Medellin","Madrid","Los Angeles"};
const string paises[totaldestinos] = {"EE.UU.","Mexico","Colombia","Espana","EE.UU."};
// VARIABLES DE COSTOS
double subtotal = 0;
double iva = 0;
double total = 0;
double precio_pasajero = 0;

using std::ifstream;
using std::ios;
using std::cerr;

void cargarUsuarios(vector<string>& usuarios, vector<string>& passwords, vector<int>& perfiles)
{
    ifstream archivo("usuarios.txt");

    if (!archivo)
        throw "Error al abrir archivo";

    string linea;

    while (getline(archivo, linea))
    {
        stringstream ss(linea);
        string user, pass, per;

        getline(ss, user, ',');
        getline(ss, pass, ',');
        getline(ss, per, ',');

        usuarios.push_back(user);
        passwords.push_back(pass);
        perfiles.push_back(stoi(per));
    }

    archivo.close();
}

string leerPasswordOculta()
{
    string pass = "";
    char c;

    while ((c = _getch()) != '\r')  // Enter termina ('\r')
    {
        if (c == '\b') // Backspace
        {
            if (!pass.empty())
            {
                pass.pop_back();
                cout << "\b \b"; // borra el * en pantalla
            }
        }
        else
        {
            pass += c;
            cout << '*'; // muestra *
        }
    }

    cout << endl;
    return pass;
}


int realizarLogin(const vector<string>& usuarios,
                  const vector<string>& passwords,
                  const vector<int>& perfiles)
{
    string user, pass;
    int perfilUser;
    int captchaNum, captchaUser;
    int intentos = 0;

    srand(time(0));

    while (intentos < 3)
    {
        system("cls");
        cout << "=== DREAM FLIGHTS LOGIN ===\n";

        cout << "Usuario: ";
        cin >> user;

        cout << "Contrasena: ";
        pass = leerPasswordOculta();

        cout << "Perfil (1. Admin / 2. Pasajero): ";
        cin >> perfilUser;

        if (cin.fail() || (perfilUser != 1 && perfilUser != 2))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Perfil invalido\n";
            system("pause");
            continue;
        }

        // CAPTCHA
        captchaNum = rand() % 900 + 100;
        cout << "Ingrese el numero " << captchaNum << ": ";
        cin >> captchaUser;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Captcha invalido\n";
            system("pause");
            continue;
        }

        // VALIDACIÓN
        for (size_t i = 0; i < usuarios.size(); i++)
        {
            if (user == usuarios[i] &&
                pass == passwords[i] &&
                perfilUser == perfiles[i] &&
                captchaUser == captchaNum)
            {
                return perfiles[i]; // LOGIN EXITOSO
            }
        }

        intentos++;
        cout << "\nDatos incorrectos. Intentos restantes: "
             << (3 - intentos) << endl;
        system("pause");
    }

    throw "Maximo de intentos alcanzado";
}

void cargarAerolineas(vector<string>& aerolineas)
{
    aerolineas.clear();

    ifstream archivo("aerolineas.txt");
    string linea;

    while (getline(archivo, linea))
    {
        if (!linea.empty())
            aerolineas.push_back(linea);
    }
}


void guardarAerolineas(const vector<string>& aerolineas)
{
    ofstream archivo("aerolineas.txt");

    for (size_t i = 0; i < aerolineas.size(); i++)
    {
        archivo << aerolineas[i] << endl;
    }

    archivo.close();
}

void registrarAerolineas()
{
    vector<string> aerolineas;
    cargarAerolineas(aerolineas);

    string nombre;
    char opcion;
    regis_aero = false;
    do
    {
        system("cls");
        cout << "== REGISTRO DE AEROLINEAS ==\n\n";

        cout << "Ingrese nombre de la aerolinea: ";
        getline(cin, nombre);

        if (nombre.empty())
        {
            cout << "El campo no puede estar vacio\n";
            system("pause");
            continue;
        }

        bool repetida = false;
        int posicion = -1;

        for (size_t i = 0; i < aerolineas.size(); i++)
        {
            if (aerolineas[i] == nombre)
            {
                repetida = true;
                posicion = i;
                break;
            }
        }

        if (repetida)
        {
            char accion;
            cout << "\nLa aerolinea ya existe.\n";
            cout << "Desea Modificar (m), Eliminar (e) o Regresar (r): ";
            cin >> accion;
            accion = tolower(accion);
            cin.ignore();

            if (accion == 'm')
            {
                string nuevo;
                cout << "Ingrese nuevo nombre: ";
                getline(cin, nuevo);

                if (!nuevo.empty())
                {
                    aerolineas[posicion] = nuevo;
                    guardarAerolineas(aerolineas);
                    cout << "Aerolínea modificada exitosamente\n";
                }
                else
                {
                    cout << "Nombre invalido\n";
                }
            }
            else if (accion == 'e')
            {
                char confirmar;
                cout << "Seguro que desea eliminar: " << aerolineas[posicion] << " (s/n): ";
                cin >> confirmar;
                confirmar = tolower(confirmar);
                cin.ignore();

                if (confirmar == 's')
                {
                    aerolineas.erase(aerolineas.begin() + posicion);
                    guardarAerolineas(aerolineas);
                    cout << "Aerolínea eliminada\n";
                }
            }
            else
            {
                cout << "Regresando al menu...\n";
                system("pause");
                return;
            }
        }
        else
        {
            aerolineas.push_back(nombre);
            guardarAerolineas(aerolineas);
            cout << "Aerolinea registrada exitosamente\n";
        }

        for (size_t i = 0; i < aerolineas.size(); i++)
        {
            cout << right << setw(50) << "- " << aerolineas[i] << endl;
        }

        cout << "\nDesea agregar otra aerolinea? (s/n): ";
        cin >> opcion;
        opcion = tolower(opcion);
        cin.ignore();

    } while (opcion == 's');

    cout << "Regresa al menu principal\n";
    system("pause");
}

void destinos() {

if (!regis_aero)
            {
                cout << "No se ha ingresado a la opcion 1\n";
                system("pause");
                return;
            }

            system("cls");
            cout << "== DESTINOS DISPONIBLES ==" << endl;
            cout << "" << endl;

            // tabla de codigos
            cout << "+------------------------------------+\n";
            cout << "|  Codigo  |    Ciudad    |   Pais   |\n";
            cout << "+------------------------------------+\n";

            for (i = 0; i < totaldestinos; i++)
                {
                if (codigos[i].length() == 3)
                    {
                    cout << "|   " << codigos[i] << "    ";
                    }
                if (ciudades[i].length() == 5)
                    {
                    cout << "|    " << ciudades[i] << "     ";
                    }
                    else if (ciudades[i].length() == 6)
                        {
                        cout << "|    " << ciudades[i] << "    ";
                        }
                        else if (ciudades[i].length() == 8)
                            {
                            cout << "|   " << ciudades[i] << "   ";
                            }
                            else if (ciudades[i].length() == 11)
                                {
                                cout << "| " << ciudades[i] << "  ";
                                }
                if (paises[i].length() == 6)
                    {
                    cout << "|  " << paises[i] << "  |\n";
                    }
                    else if (paises[i].length() == 8)
                        {
                        cout << "| " << paises[i] << " |\n";
                        }
                }
                cout << "+------------------------------------+\n";
                cout << "\n";
                cout << "Puedes seleccionar un destino usando su codigo\n";
                cout << "Presiona cualquier tecla para continuar";

                gendestino = true;

                cin.get();
}


void reservarVueloCompleto(vector<string>& aerolineas, const string codigos[], int totaldestinos)
{

    if (!gendestino)
    {
        cout << "No hay destinos disponibles.";
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }

    if (!regis_aero)
    {
        cout << "Debe registrar las aerolineas.\n";
        system("pause");
        return;
    }

    char confirmacion;

    while (true)
    {
        system("cls");
        cout << "== RESERVA DE VUELO ==\n\n";
        cout << "Estas apunto de iniciar una nueva reserva, estas seguro? (S/N): ";
        cin >> confirmacion;
        confirmacion = toupper(confirmacion);

        if (confirmacion == 'N') return;

        if (confirmacion != 'S')
        {
            cout << "Dato no valido.\n";
            system("pause");
            continue;
        }

        cin.ignore();
        cargarAerolineas(aerolineas);
        int contador = aerolineas.size();

        while (!valido)
        {
            system("cls");
            cout << "== RESERVA DE VUELO ==\n\n";

            cout << "Seleccione una aerolinea:\n";
            for (size_t i = 0; i < aerolineas.size(); i++)
                cout << i + 1 << ". " << aerolineas[i] << endl;

            cout << "\nSeleccione (1-" << contador << "): ";
            cin >> selec_aero;

            if (cin.fail() || selec_aero < 1 || selec_aero > contador)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Opcion invalida.\n";
                system("pause");
            }
            else
            {
                valido = true;
            }
        }

        cin.ignore();

        string aerolinea = aerolineas[selec_aero - 1];

        string solicitud_codigo;
        bool encontrado = false;

        while (!encontrado)
        {
            system("cls");
            cout << "== RESERVA DE VUELO ==\n\n";
            cout << right << setw(60) << "DREAM FLIGHTS\n\n";
            cout << right << setw(60) << ("Aerolinea : " + aerolineas[selec_aero-1]) << endl;
            cout << "Seleccione destino por codigo: ";

            for (int i = 0; i < totaldestinos; i++)
            {
                cout << codigos[i];
                if (i < totaldestinos - 1) cout << ", ";
            }

            cout << "\nCodigo: ";
            cin >> solicitud_codigo;

            for (char &c : solicitud_codigo)
                c = toupper(c);

            for (int i = 0; i < totaldestinos; i++)
            {
                if (solicitud_codigo == codigos[i])
                {
                    encontrado = true;
                    break;
                }
            }

            if (!encontrado)
            {
                cout << "Destino no valido.\n";
                system("pause");
            }
        }

        bool fecha_valida = false;

        while (!fecha_valida)
        {
            system("cls");
            cout << "== RESERVA DE VUELO ==\n\n";
            cout << "== SELECCION DE FECHAS ==\n";

            cout << right << setw(60) << "DREAM FLIGHTS\n\n";
            cout << right << setw(60) << ("Aerolinea : " + aerolineas[selec_aero-1]) << endl;
            cout << right << setw(60) << ("Destino   : " + solicitud_codigo) << endl;

            cout << "\nFecha de salida (dd/mm/yyyy): ";
            cin >> fecha_salida;

            cout << "Fecha de regreso (dd/mm/yyyy): ";
            cin >> fecha_regreso;


            if (fecha_salida.length() != 10 || fecha_regreso.length() != 10 ||
                fecha_salida[2] != '/' || fecha_salida[5] != '/' ||
                fecha_regreso[2] != '/' || fecha_regreso[5] != '/')
            {
                cout << "\nFormato invalido. Use dd/mm/yyyy\n";
                system("pause");
                continue;
            }

            try
            {
                dia_s = stoi(fecha_salida.substr(0,2));
                mes_s = stoi(fecha_salida.substr(3,2));
                ano_s = stoi(fecha_salida.substr(6,4));

                dia_r = stoi(fecha_regreso.substr(0,2));
                mes_r = stoi(fecha_regreso.substr(3,2));
                ano_r = stoi(fecha_regreso.substr(6,4));
            }
            catch (...)
            {
                cout << "\nFecha invalida (solo numeros)\n";
                system("pause");
                continue;
            }


            if (dia_s < 1 || dia_s > 31 || mes_s < 1 || mes_s > 12 ||
                dia_r < 1 || dia_r > 31 || mes_r < 1 || mes_r > 12)
            {
                cout << "\nFecha fuera de rango\n";
                system("pause");
                continue;
            }

            if (ano_r < ano_s ||
               (ano_r == ano_s && mes_r < mes_s) ||
               (ano_r == ano_s && mes_r == mes_s && dia_r <= dia_s))
            {
                cout << "\nLa fecha de regreso debe ser posterior\n";
                system("pause");
                continue;
            }

            fecha_valida = true;
        }


        system("cls");
        cout << "== RESERVA DE VUELO ==\n\n";

        do {
            cout << "\nCantidad pasajeros (1-4): ";
            cin >> cantidad_pasajeros;

            if (cin.fail() || cantidad_pasajeros < 1 || cantidad_pasajeros > 4)
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Debe ser entre 1 y 4\n";
                system("pause");
            }

        } while (cantidad_pasajeros < 1 || cantidad_pasajeros > 4);

        cin.ignore();

        pasajeros.clear();
        documentos.clear();
        maletas.clear();
        asientos.clear();

        pasajeros.resize(cantidad_pasajeros);
        documentos.resize(cantidad_pasajeros);
        maletas.resize(cantidad_pasajeros);
        asientos.resize(cantidad_pasajeros);

        for (int i = 0; i < cantidad_pasajeros; i++)
        {
            bool soloEspacios;

            system("cls");

            cout << "== DATOS DE PASAJEROS ==\n\n";
            cout << right << setw(50) << ("Aerolinea : " + aerolinea) << endl;
            cout << right << setw(50) << ("Destino   : " + solicitud_codigo) << endl;
            cout << right << setw(50) << ("Salida    : " + fecha_salida) << endl;
            cout << right << setw(50) << ("Regreso   : " + fecha_regreso) << endl;

            // NOMBRE
            do {
                cout << "Nombre pasajero " << i+1 << ": ";
                getline(cin, pasajeros[i]);

                soloEspacios = true;
                for (char c : pasajeros[i])
                {
                    if (c != ' ')
                    {
                        soloEspacios = false;
                        break;
                    }
                }

                if (pasajeros[i].empty() || soloEspacios)
                    cout << "Campo obligatorio\n";

            } while (pasajeros[i].empty() || soloEspacios);

            // DOCUMENTO
            do {
                cout << "Documento (9 digitos): ";
                cin >> documentos[i];

            } while (documentos[i].length() != 9);

            // MALETAS
            do {
                cout << "Maletas (0-2): ";
                cin >> maletas[i];

            } while (maletas[i] < 0 || maletas[i] > 2);

            cin.ignore();
        }

        system("cls");
        cout << "=== SELECCION DE ASIENTO ===\n\n";

        cout << "PRIMERA CLASE\n";
        cout << "Fila 1: " << right << setw(50) << "[1A][1B][1C]   |   [1D][1E][1F]\n\n";

        cout << "Clase Economica\n";
        cout << "Fila 10: " << right << setw(50) << "[10A][10B][10C] | [10D][10E][10F]\n";
        cout << "Fila 11: " << right << setw(50) <<  "[11A][11B][11C] | [11D][11E][11F]\n";
        cout << "Fila 12: " << right << setw(50) <<  "[12A][12B][12C] | [12D][12E][12F]\n";
        cout << "Fila 13: " << right << setw(50) <<  "[13A][13B][13C] | [13D][13E][13F]\n";

        vector<string> asientosValidos = {
            "1A","1B","1C","1D","1E","1F",
            "10A","10B","10C","10D","10E","10F",
            "11A","11B","11C","11D","11E","11F",
            "12A","12B","12C","12D","12E","12F",
            "13A","13B","13C","13D","13E","13F"
        };

        for (int p = 0; p < cantidad_pasajeros; p++)
        {
            bool valido = false;

            while (!valido)
            {
                cout << "\nPasajero: " << p+1 << " *** Asiento (ej.: 1A, 1C) *** : ";
                cin >> asiento;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Entrada invalida\n";
                    continue;
                }

                for (char &c : asiento)
                    c = toupper(c);

                valido = false;
                for (string s : asientosValidos)
                {
                    if (asiento == s)
                    {
                        valido = true;
                        break;
                    }
                }

                if (!valido)
                {
                    cout << "Asiento invalido.\n";
                    system("pause");
                }
            }

            asientos[p] = asiento;
            reserva_activa = true;

            }
    break;
    }
}

void generarETicket(const vector<string>& aerolineas,
                    int selec_aero,
                    const string& solicitud_codigo,
                    const string ciudades[],
                    int posicion_destino,
                    const string& fecha_salida,
                    const string& fecha_regreso,
                    const vector<string>& pasajeros,
                    const vector<string>& documentos,
                    const vector<string>& asientos,
                    const vector<int>& maletas,
                    int cantidad_pasajeros,
                    bool reserva_activa)
{
    system("cls");

    if (!reserva_activa)
    {
        cout << "Debe ingresar a reservar el vuelo\n";
        system("pause");
        return;
    }

    system("cls");
    cout << right << setw(20) << "------------------\n";
    cout << right << setw(20) << "|| DREAM FLIGHTS ||" << endl;
    cout << right << setw(20) << "||               ||"<< endl;
    cout << right << setw(20) << "------------------"<< endl;
    cout << "=============================="<< endl;
    cout << right << setw(20) << "TIQUETE ELECTRONICO"<< endl;
    cout << "==============================" << endl;

    cout << "Aerolinea : " << aerolineas[selec_aero-1] << endl;
    cout << "Ruta : " << solicitud_codigo << ciudades[posicion_destino] << endl;
    cout << "Salida : " << fecha_salida << endl;
    cout << "Regreso : " << fecha_regreso << endl;
    cout << "Pasajeros:\n";

    for (int i = 0; i < cantidad_pasajeros; i++)
    {
        cout << i+1 << ". " << pasajeros[i];
        cout << " - ID: " << documentos[i];
        cout << " - Asiento: " << asientos[i] << endl;
    }

    cout << endl;

    for (int i = 0; i < cantidad_pasajeros; i++)
    {
        cout << "Maletas pasajero " << i+1 << " = " << maletas[i] << endl;
    }

    srand(time(0));
    int numero = rand() % 10 + 1;

    cout << "\nCodigo de eTicket: "
         << aerolineas[selec_aero-1] << numero << endl;

    cout << "Gracias por elegir "
         << aerolineas[selec_aero-1]
         << ". Presione cualquier tecla para continuar";

    system("pause");
}

void mostrarFactura(const vector<string>& aerolineas,
                    int selec_aero,
                    string solicitud_codigo,
                    const string ciudades[],
                    int posicion_destino,
                    string fecha_salida,
                    string fecha_regreso,
                    int dia_s, int mes_s, int ano_s,
                    int dia_r, int mes_r, int ano_r,
                    int cantidad_pasajeros,
                    const vector<string>& pasajeros,
                    const vector<string>& documentos,
                    const vector<int>& maletas,
                    const vector<string>& asientos,
                    bool reserva_activa)
{
    system("cls");

    if (!reserva_activa)
    {
        cout << "Debe ingresar a reservar el vuelo.\n";
        system("pause");
        return;
    }

    double subtotal = 0, iva = 0, total = 0;
    double precio_pasajero;

    // CALCULO DE DIAS
    int dias = (ano_r - ano_s) * 365 +
               (mes_r - mes_s) * 30 +
               (dia_r - dia_s);

    double recargo = 0;
    if (dias <= 3) recargo = 0.20;
    else if (dias <= 7) recargo = 0.10;
    else recargo = 0.05;

    // CALCULO POR PASAJERO
    for (int i = 0; i < cantidad_pasajeros; i++)
    {
        precio_pasajero = 0;

        // PRECIOS BASE
        if (solicitud_codigo == "MIA")
        {
            if (selec_aero == 1) precio_pasajero = 250;
            else if (selec_aero == 2) precio_pasajero = 275;
            else precio_pasajero = 325;
        }
        else if (solicitud_codigo == "LAX")
        {
            if (selec_aero == 1) precio_pasajero = 650;
            else if (selec_aero == 2) precio_pasajero = 700;
            else precio_pasajero = 725;
        }
        else if (solicitud_codigo == "CUN")
        {
            if (selec_aero == 1) precio_pasajero = 500;
            else if (selec_aero == 2) precio_pasajero = 450;
            else precio_pasajero = 600;
        }
        else if (solicitud_codigo == "MDE")
        {
            if (selec_aero == 1) precio_pasajero = 350;
            else if (selec_aero == 2) precio_pasajero = 250;
            else precio_pasajero = 400;
        }
        else if (solicitud_codigo == "ESP")
        {
            if (selec_aero == 1) precio_pasajero = 950;
            else if (selec_aero == 2) precio_pasajero = 1200;
            else precio_pasajero = 820;
        }


        precio_pasajero += maletas[i] * 50;

        // PRIMERA CLASE
        if (asientos[i] == "1A" || asientos[i] == "1B" ||
            asientos[i] == "1D" || asientos[i] == "1E")
        {
            precio_pasajero += 200;
        }

        subtotal += precio_pasajero;
    }

    // RECARGO
    double monto_recargo = subtotal * recargo;
    double subtotal_final = subtotal + monto_recargo;

    // IVA
    iva = subtotal_final * 0.13;
    total = subtotal_final + iva;


    cout << right <<setw(50) << "=========================================\n";
    cout << right <<setw(50) << "             FACTURA ELECTRONICA         \n";
    cout << right <<setw(50) << "=========================================\n";


    cout << "Aerolinea : " << aerolineas[selec_aero-1] << endl;
    cout << "Ruta      : " << solicitud_codigo << " -> " << ciudades[posicion_destino] << endl;
    cout << "Salida    : " << fecha_salida << endl;
    cout << "Regreso   : " << fecha_regreso << endl;
    cout << "Duracion  : " << dias << " dias\n";
    cout << "Pasajeros : " << cantidad_pasajeros << endl;

    cout << "-----------------------------------------\n";

    for (int i = 0; i < cantidad_pasajeros; i++)
    {
        cout << i + 1 << ". " << pasajeros[i]
             << " | ID: " << documentos[i]
             << " | Asiento: " << asientos[i]
             << " | Maletas: " << maletas[i] << endl;
    }

    cout << "-----------------------------------------\n";
    cout << "Subtotal base : $" << subtotal << endl;
    cout << "Recargo (" << recargo * 100 << "%) : $" << monto_recargo << endl;
    cout << "IVA (13%)     : $" << iva << endl;
    cout << "-----------------------------------------\n";
    cout << "TOTAL         : $" << total << endl;
    cout << "=========================================\n";

    cout << "\nGracias por su compra.\n";
    system("pause");
}

vector<vector<string>> leerUsuarios()
{
    ifstream archivo("usuarios.txt");
    vector<vector<string>> usuarios;

    if (!archivo)
        throw runtime_error("Error al abrir el archivo");

    string linea;
    while (getline(archivo, linea))
    {
        stringstream ss(linea);
        string usuario, pass, perfil;

        getline(ss, usuario, ',');
        getline(ss, pass, ',');
        getline(ss, perfil, ',');

        usuarios.push_back({usuario, pass, perfil});
    }

    return usuarios;
}

void guardarUsuarios(const vector<vector<string>>& usuarios)
{
    ofstream archivo("usuarios.txt");

    if (!archivo)
        throw runtime_error("Error al escribir en el archivo");

    for (auto u : usuarios)
    {
        archivo << u[0] << "," << u[1] << "," << u[2] << endl;
    }
}

void agregarUsuario()
{
    try
    {
        vector<vector<string>> usuarios = leerUsuarios();

        string usuario, pass;
        int perfil;

        cout << "Usuario: ";
        cin >> usuario;

        for (auto u : usuarios)
        {
            if (u[0] == usuario)
            {
                cout << "El usuario ya existe\n";
                return;
            }
        }

        cout << "Contrasena: ";
        cin >> pass;

        cout << "Perfil (1=Admin, 2=Pasajero): ";
        cin >> perfil;

        if (perfil != 1 && perfil != 2)
        {
            cout << "Solo se permite el perfil 1 o 2\n";
            return;
        }

        usuarios.push_back({usuario, pass, to_string(perfil)});
        guardarUsuarios(usuarios);

        cout << "Usuario registrado exitosamente\n";
    }
    catch (...)
    {
        cout << "Error al escribir en el archivo de usuarios\n";
    }
}

void modificarUsuario()
{
    try
    {
        vector<vector<string>> usuarios = leerUsuarios();

        string usuario;
        cout << "Usuario a modificar: ";
        cin >> usuario;

        bool encontrado = false;
        int admins = 0;

        for (auto u : usuarios)
            if (u[2] == "1") admins++;

        for (auto& u : usuarios)
        {
            if (u[0] == usuario)
            {
                encontrado = true;

                string pass;
                int perfil;

                cout << "Nueva contrasena: ";
                cin >> pass;

                cout << "Nuevo perfil (1=Admin, 2=Pasajero): ";
                cin >> perfil;

                if (perfil != 1 && perfil != 2)
                {
                    cout << "Solo se permite el perfil 1 o 2\n";
                    return;
                }

                // validar ultimo admin
                if (u[2] == "1" && perfil == 2 && admins == 1)
                {
                    cout << "Debe existir al menos un administrador\n";
                    return;
                }

                u[1] = pass;
                u[2] = to_string(perfil);
            }
        }

        if (!encontrado)
        {
            cout << "Usuario no encontrado\n";
            return;
        }

        guardarUsuarios(usuarios);
        cout << "Usuario modificado exitosamente\n";
    }
    catch (...)
    {
        cout << "Error en archivo\n";
    }
}

void eliminarUsuario()
{
    try
    {
        vector<vector<string>> usuarios = leerUsuarios();

        string usuario;
        cout << "Usuario a eliminar: ";
        cin >> usuario;

        bool encontrado = false;
        int admins = 0;

        for (auto u : usuarios)
            if (u[2] == "1") admins++;

        vector<vector<string>> nuevos;

        for (auto u : usuarios)
        {
            if (u[0] == usuario)
            {
                encontrado = true;

                if (u[2] == "1" && admins == 1)
                {
                    cout << "Debe existir al menos un administrador\n";
                    return;
                }
                continue;
            }
            nuevos.push_back(u);
        }

        if (!encontrado)
        {
            cout << "Usuario no encontrado\n";
            return;
        }

        guardarUsuarios(nuevos);
        cout << "Usuario eliminado exitosamente\n";
    }
    catch (...)
    {
        cout << "Error en archivo\n";
    }
}

void consultarUsuarios()
{
    try
    {
        vector<vector<string>> usuarios = leerUsuarios();

        if (usuarios.empty())
        {
            cout << "No hay usuarios registrados\n";
            return;
        }

        for (auto u : usuarios)
        {
            cout << "Usuario: " << u[0] << " | Perfil: ";
            if (u[2] == "1") cout << "Administrador";
            else cout << "Pasajero";
            cout << endl;
        }
    }
    catch (...)
    {
        cout << "Error al leer archivo\n";
    }
}

bool volverMenu()
{
    char op;
    cout << "Desea volver al menu principal? (S/N): ";
    cin >> op;

    op = toupper(op);

    if (op == 'S') return true;
    return false;
}

void menuPerfiles(int perfil_logueado)
{
    if (perfil_logueado != 1)
    {
        cout << "Acceso denegado. Solo administradores.\n";
        system("pause");
        return;
    }

    int op;

    do
    {
        system("cls");
        cout << "=== ADMINISTRAR PERFILES ===\n";
        cout << "1. Agregar usuario\n";
        cout << "2. Modificar usuario\n";
        cout << "3. Eliminar usuario\n";
        cout << "4. Consultar usuarios\n";
        cout << "5. Volver\n";
        cin >> op;

        switch (op)
        {
            case 1: agregarUsuario(); break;
            case 2: modificarUsuario(); break;
            case 3: eliminarUsuario(); break;
            case 4: consultarUsuarios(); break;
        }

        if (op != 5 && volverMenu())
            break;

    } while (op != 5);
}



int main ()
{

    vector<string> usuarios;
    vector<string> passwords;
    vector<int> perfiles;
    vector<string> aerolineas;
    cargarAerolineas(aerolineas);

    try
    {
        cargarUsuarios(usuarios, passwords, perfiles);

        int perfilActivo = realizarLogin(usuarios, passwords, perfiles);

        cout << "\nAcceso concedido como "
             << (perfilActivo == 1 ? "Administrador" : "Pasajero") << endl;
        cout << "Bienvenido a Dream flights" << endl;
        this_thread::sleep_for(chrono::seconds(3));

        do
        {

        system("cls");
        cout << "Bienvenid@s" << endl;
        cout << "" << endl;
        cout << "1. Registrar Aerolineas." << endl;
        cout << "2. Ver destinos" << endl;
        cout << "3. Reservar vuelo (Roundtrip)" << endl;
        cout << "4. Generar Tiquete Electronico (eTicket)" << endl;
        cout << "5. Calcular costo y emitir factura" << endl;
        cout << "6. Administrar perfiles" << endl;
        cout << "7. Salir" << endl;
        cin >> opcion;

        if (cin.fail())
            {
           cin.clear(); // limpia el error
           cin.ignore(1000, '\n'); //Borra lo escrito por el usuario
           cout << "Solo se aceptan valores numericos.\n";
           system("pause");
           continue;
            }

            else if (opcion < 1 || opcion >7)
                {
                cout << "Numero invalido" << endl;
                system("pause");
                continue;
                }

        cin.ignore();
        switch (opcion)
        {
            case 1:
                registrarAerolineas();
                regis_aero = true;
                break;
            case 2:
                destinos();

                break;
            case 3:
                {

                if (aerolineas.empty())
                {
                    cout << "Debe registrar aerolineas primero.\n";
                    this_thread::sleep_for(chrono::seconds(2));
                    break;
                }

                reservarVueloCompleto(aerolineas, codigos, totaldestinos);
                break;
                }

                case 4:
                    {

                    generarETicket(aerolineas,
                                   selec_aero,
                                   solicitud_codigo,
                                   ciudades,
                                   posicion_destino,
                                   fecha_salida,
                                   fecha_regreso,
                                   pasajeros,
                                   documentos,
                                   asientos,
                                   maletas,
                                   cantidad_pasajeros,
                                   reserva_activa);
                    break;
                    }
            case 5:
                {
                    mostrarFactura(aerolineas,
                                   selec_aero,
                                   solicitud_codigo,
                                   ciudades,
                                   posicion_destino,
                                   fecha_salida,
                                   fecha_regreso,
                                   dia_s, mes_s, ano_s,
                                   dia_r, mes_r, ano_r,
                                   cantidad_pasajeros,
                                   pasajeros,
                                   documentos,
                                   maletas,
                                   asientos,
                                   reserva_activa);
                break;
                }
            case 6:
                {
                    if (perfilActivo == 1)
                    {
                        menuPerfiles(perfilActivo);
                    }
                    else
                    {
                        cout << "Acceso denegado. Solo administradores pueden gestionar perfiles.\n";
                        system("pause");
                    }
                    break;
                }
            case 7:
                {
                char salir;

                while (true)
                {
                    cout << "Desea salir? (S/N): ";
                    cin >> salir;
                    salir = toupper(salir);

                    if (salir == 'S')
                    {
                        cout << "Programa finalizado.\n";
                        return 0;
                    }
                    else if (salir == 'N')
                    {
                        break;
                    }
                    else
                    {
                        cout << "Opcion invalida\n";
                    }
                }
                break;
                }
        }
      }

    while (opcion !=7);
    }
    catch (const char* msg)
    {
        cout << "ERROR: " << msg << endl;
    }



return 0;
}



/*

INTRODUCCION A LA PROGRAMACION
codigo: 00831
proyecto 1
Estudiante: Emmanuel jose padilla espinoza
cedula: 504370237
grupo: 14

*/
