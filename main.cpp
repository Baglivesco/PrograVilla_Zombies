#include <iostream>
#include "Grafo.h"

using namespace std;

int main() {
    Ciudad prograVilla;

    // Tarea 5: Leer mapa
    prograVilla.cargarMapa("mapa.txt");

    cout << "\n--- ESTADO DE PROGRA-VILLA ---\n" << endl;

    // Tarea 3: Conectividad
    prograVilla.verificarConectividad();

    // Tarea 1: BFS
    // Asegúrate que estos nombres existan en tu mapa.txt
    prograVilla.buscarSuministrosBFS("Refugio_Inicial", "Hospital");

    // Tarea 2: DFS (Norte a Sur evitando Zonas Rojas)
    prograVilla.marcarZonaRoja("Zona_Infectada");
    map<string, bool> visitadoDFS;
    if (prograVilla.esRutaSeguraDFS("Norte", "Sur", visitadoDFS)) {
        cout << "[DFS] Ruta segura encontrada desde el Norte hasta el Sur." << endl;
    } else {
        cout << "[DFS] No hay paso seguro al Sur. Las Zonas Rojas bloquean el camino." << endl;
    }

    // Tarea 4: Dijkstra (Menor numero de zombies)
    prograVilla.buscarRutaDijkstra("Refugio_Inicial", "Hospital");

    return 0;
}