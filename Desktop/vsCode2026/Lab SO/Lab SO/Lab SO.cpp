#include <iostream>
#include <queue>
using namespace std;

// 1. ESTRUCTURA DEL TRABAJO
class Trabajo {
public:
    string id;
    int llegada, cpu, inicio, fin;
    Trabajo(string i, int l, int c) {
        id = i; llegada = l; cpu = c; inicio = 0; fin = 0;
    }
};

int main() {
    queue<Trabajo> cola; // Representa la cola FIFO
    int reloj = 0;   // Reloj virtual del sistema

    // Variables nuevas para ir sumando los totales y calcular promedios
    double suma_espera = 0;
    double suma_turnaround = 0;
    int total_trabajos = 5; // Son 5 trabajos en total (A, B, C, D, E)

    // 2. ENCOLAR: Llegan todos los trabajos del laboratorio
	cola.push(Trabajo("A", 0, 5)); // la A es el primer trabajo que llega al sistema, llega en el tiempo 0 y necesita 5 unidades de CPU
	cola.push(Trabajo("B", 2, 3)); // la B llega en el tiempo 2 y necesita 3 unidades de CPU
    cola.push(Trabajo("C", 5, 4)); // la C llega en el tiempo 5 y necesita 4 unidades de CPU
    cola.push(Trabajo("D", 7, 2)); // la D llega en el tiempo 7 y necesita 2 unidades de CPU
    cola.push(Trabajo("E", 10,6)); // la E llega en el tiempo 10 y necesita 6 unidades de CPU

    cout << "--- RESULTADOS DE LA SIMULACION ---" << endl;

    // 3. CICLO DEL MONITOR
	while (!cola.empty()) { //El while significa que mientras la cola no esté vacía, se seguirá ejecutando el ciclo.

		Trabajo actual = cola.front(); // actual toma el primer trabajo de la cola (FIFO)
		cola.pop(); // Se elimina el trabajo de la cola, ya que ahora se va a procesar.

        // CARGAR EN MEMORIA
		if (reloj < actual.llegada) { // Si el reloj es menor que el tiempo de llegada del trabajo actual, significa que el CPU está ocioso y debemos avanzar el reloj hasta que llegue el trabajo.
            reloj = actual.llegada; // Avanzamos el reloj hasta el tiempo de llegada del trabajo
        }

        // EJECUTAR
        actual.inicio = reloj;
        reloj += actual.cpu;
        actual.fin = reloj;

        // LIBERAR Y CALCULAR METRICAS INDIVIDUALES
        int espera = actual.inicio - actual.llegada;
        int turnaround = actual.fin - actual.llegada; // Turnaround o Tiempo de Retorno  y Tiempo de Fin - Tiempo de Llegada.

        // Acumulamos los valores para sacar los promedios al final
        suma_espera += espera;
        suma_turnaround += turnaround;

        // Imprimimos la fila de la tabla para este trabajo
        cout << "Job " << actual.id
            << " -> Inicio: " << actual.inicio
            << " | Fin: " << actual.fin
            << " | Espera: " << espera
            << " | Turnaround: " << turnaround << endl;
    }

    // 4. IMPRIMIR PROMEDIOS FINALES
    cout << "\n--- PROMEDIOS ---" << endl;
    cout << "Turnaround = " << (suma_turnaround / total_trabajos) << endl;
    cout << "Espera = " << (suma_espera / total_trabajos) << endl;

    return 0;
}

