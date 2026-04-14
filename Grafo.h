#ifndef GRAFO_H
#define GRAFO_H

#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>

using namespace std;

// Estructura para representar una calle y su nivel de peligro (zombies)
struct Arista {
    string destino;
    int zombies;
};

class Ciudad {
private:
    // Lista de adyacencia: el mapa usa el nombre del lugar como llave
    map<string, vector<Arista>> adj;
    // Registro de nodos que son completamente infectados
    map<string, bool> zonasRojas;

public:
    // TAREA 5: Leer el mapa de Progra-Villa desde un archivo de texto
    void cargarMapa(string nombreArchivo) {
        ifstream archivo(nombreArchivo);
        string u, v;
        int z;
        if (archivo.is_open()) {
            adj.clear();
            while (archivo >> u >> v >> z) {
                adj[u].push_back({v, z});
                adj[v].push_back({u, z}); // Grafo no dirigido (calles de doble sentido)
            }
            archivo.close();
            cout << ">>> [SISTEMA] Mapa cargado exitosamente." << endl;
        } else {
            cout << ">>> [ERROR] No se pudo leer el archivo: " << nombreArchivo << endl;
        }
    }

    // TAREA 2 (Complemento): Marcar lugares como Zona Roja
    void marcarZonaRoja(string nombre) {
        zonasRojas[nombre] = true;
        cout << ">>> [ALERTA] " << nombre << " ha sido marcada como ZONA ROJA." << endl;
    }

    // TAREA 1: Exploracion de Suministros (BFS)
    // Encuentra el camino con la menor cantidad de calles (saltos)
    void buscarSuministrosBFS(string inicio, string objetivo) {
        if (adj.find(inicio) == adj.end()) return;

        queue<string> q;
        map<string, string> padre;
        map<string, bool> visitado;

        q.push(inicio);
        visitado[inicio] = true;
        padre[inicio] = "";

        bool encontrado = false;
        while (!q.empty()) {
            string actual = q.front();
            q.pop();

            if (actual == objetivo) {
                encontrado = true;
                break;
            }

            for (auto const& calle : adj[actual]) {
                if (!visitado[calle.destino]) {
                    visitado[calle.destino] = true;
                    padre[calle.destino] = actual;
                    q.push(calle.destino);
                }
            }
        }

        if (encontrado) {
            cout << "[TAREA 1 - BFS] Ruta con menos calles para suministros: " << endl;
            imprimirCamino(padre, objetivo);
        } else {
            cout << "[TAREA 1 - BFS] No hay ruta de suministros disponible." << endl;
        }
    }

    // TAREA 2: Ruta de Rescate (DFS)
    // Verifica si se puede llegar evitando nodos bloqueados (Zonas Rojas)
    bool esRutaSeguraDFS(string actual, string destino, map<string, bool>& visitado) {
        if (actual == destino) return true;
        if (zonasRojas[actual]) return false;

        visitado[actual] = true;

        for (auto const& calle : adj[actual]) {
            // Si el vecino no ha sido visitado Y no es zona roja, exploramos
            if (!visitado[calle.destino] && !zonasRojas[calle.destino]) {
                if (esRutaSeguraDFS(calle.destino, destino, visitado)) return true;
            }
        }
        return false;
    }

    // TAREA 3: Mapa de Conectividad
    // Verifica si toda la ciudad sigue conectada (Componentes conexas)
    void verificarConectividad() {
        if (adj.empty()) return;

        map<string, bool> visitado;
        queue<string> q;
        string primerNodo = adj.begin()->first;

        q.push(primerNodo);
        visitado[primerNodo] = true;
        int nodosAlcanzados = 0;

        while (!q.empty()) {
            string u = q.front();
            q.pop();
            nodosAlcanzados++;

            for (auto const& calle : adj[u]) {
                if (!visitado[calle.destino]) {
                    visitado[calle.destino] = true;
                    q.push(calle.destino);
                }
            }
        }

        cout << "[TAREA 3 - CONECTIVIDAD] ";
        if (nodosAlcanzados == adj.size()) {
            cout << "La ciudad sigue conectada en su totalidad." << endl;
        } else {
            cout << "ADVERTENCIA: La ciudad esta fragmentada. Hay zonas aisladas." << endl;
        }
    }

    // TAREA 4: Algoritmo de Dijkstra
    // Encuentra la ruta con el menor numero de zombies (pesos)
    void buscarRutaDijkstra(string inicio, string objetivo) {
        map<string, int> dist;
        map<string, string> padre;

        for (auto const& par : adj) dist[par.first] = numeric_limits<int>::max();

        // Min-priority queue para Dijkstra
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;

        dist[inicio] = 0;
        padre[inicio] = "";
        pq.push({0, inicio});

        while (!pq.empty()) {
            string u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue;

            for (auto const& calle : adj[u]) {
                if (dist[u] + calle.zombies < dist[calle.destino]) {
                    dist[calle.destino] = dist[u] + calle.zombies;
                    padre[calle.destino] = u;
                    pq.push({dist[calle.destino], calle.destino});
                }
            }
        }

        if (dist[objetivo] != numeric_limits<int>::max()) {
            cout << "[TAREA 4 - DIJKSTRA] Ruta con menos zombies (" << dist[objetivo] << "): " << endl;
            imprimirCamino(padre, objetivo);
        } else {
            cout << "[TAREA 4 - DIJKSTRA] No hay ruta segura." << endl;
        }
    }

private:
    // Funcion auxiliar para mostrar el camino reconstruido
    void imprimirCamino(map<string, string>& padre, string destino) {
        vector<string> camino;
        for (string v = destino; v != ""; v = padre[v]) {
            camino.push_back(v);
        }
        reverse(camino.begin(), camino.end());
        for (int i = 0; i < camino.size(); i++) {
            cout << camino[i] << (i == camino.size() - 1 ? "" : " -> ");
        }
        cout << endl;
    }
};

#endif