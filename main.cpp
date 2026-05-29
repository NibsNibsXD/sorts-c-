#include <algorithm>
#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace std;

void insertionSort(vector<int>& datos) {
    for (size_t i = 1; i < datos.size(); ++i) {
        int actual = datos[i];
        size_t j = i;

        while (j > 0 && datos[j - 1] > actual) {
            datos[j] = datos[j - 1];
            --j;
        }

        datos[j] = actual;
    }
}

void selectionSort(vector<int>& datos) {
    for (size_t i = 0; i < datos.size(); ++i) {
        size_t indiceMenor = i;

        for (size_t j = i + 1; j < datos.size(); ++j) {
            if (datos[j] < datos[indiceMenor]) {
                indiceMenor = j;
            }
        }

        swap(datos[i], datos[indiceMenor]);
    }
}

void bubbleSort(vector<int>& datos) {
    bool huboCambio = true;

    for (size_t limite = datos.size(); limite > 1 && huboCambio; --limite) {
        huboCambio = false;

        for (size_t i = 1; i < limite; ++i) {
            if (datos[i - 1] > datos[i]) {
                swap(datos[i - 1], datos[i]);
                huboCambio = true;
            }
        }
    }
}

void merge(vector<int>& datos, vector<int>& temporal, size_t izquierda, size_t medio, size_t derecha) {
    size_t i = izquierda;
    size_t j = medio + 1;
    size_t k = izquierda;

    while (i <= medio && j <= derecha) {
        if (datos[i] <= datos[j]) {
            temporal[k++] = datos[i++];
        } else {
            temporal[k++] = datos[j++];
        }
    }

    while (i <= medio) {
        temporal[k++] = datos[i++];
    }

    while (j <= derecha) {
        temporal[k++] = datos[j++];
    }

    for (size_t indice = izquierda; indice <= derecha; ++indice) {
        datos[indice] = temporal[indice];
    }
}

void mergeSortRecursivo(vector<int>& datos, vector<int>& temporal, size_t izquierda, size_t derecha) {
    if (izquierda >= derecha) {
        return;
    }

    size_t medio = izquierda + (derecha - izquierda) / 2;
    mergeSortRecursivo(datos, temporal, izquierda, medio);
    mergeSortRecursivo(datos, temporal, medio + 1, derecha);
    merge(datos, temporal, izquierda, medio, derecha);
}

void mergeSort(vector<int>& datos) {
    if (datos.empty()) {
        return;
    }

    vector<int> temporal(datos.size());
    mergeSortRecursivo(datos, temporal, 0, datos.size() - 1);
}

void heapify(vector<int>& datos, size_t cantidad, size_t raiz) {
    size_t mayor = raiz;
    size_t izquierda = 2 * raiz + 1;
    size_t derecha = 2 * raiz + 2;

    if (izquierda < cantidad && datos[izquierda] > datos[mayor]) {
        mayor = izquierda;
    }

    if (derecha < cantidad && datos[derecha] > datos[mayor]) {
        mayor = derecha;
    }

    if (mayor != raiz) {
        swap(datos[raiz], datos[mayor]);
        heapify(datos, cantidad, mayor);
    }
}

void heapSort(vector<int>& datos) {
    if (datos.size() < 2) {
        return;
    }

    for (int i = static_cast<int>(datos.size() / 2) - 1; i >= 0; --i) {
        heapify(datos, datos.size(), static_cast<size_t>(i));
    }

    for (int i = static_cast<int>(datos.size()) - 1; i > 0; --i) {
        swap(datos[0], datos[static_cast<size_t>(i)]);
        heapify(datos, static_cast<size_t>(i), 0);
    }
}

size_t particionar(vector<int>& datos, size_t inicio, size_t fin) {
    int pivote = datos[inicio + (fin - inicio) / 2];
    size_t izquierda = inicio;
    size_t derecha = fin;

    while (true) {
        while (datos[izquierda] < pivote) {
            ++izquierda;
        }

        while (datos[derecha] > pivote) {
            --derecha;
        }

        if (izquierda >= derecha) {
            return derecha;
        }

        swap(datos[izquierda], datos[derecha]);
        ++izquierda;
        --derecha;
    }
}

void quickSortRecursivo(vector<int>& datos, size_t inicio, size_t fin) {
    if (inicio >= fin) {
        return;
    }

    size_t pivote = particionar(datos, inicio, fin);

    if (pivote > inicio) {
        quickSortRecursivo(datos, inicio, pivote);
    }

    quickSortRecursivo(datos, pivote + 1, fin);
}

void quickSort(vector<int>& datos) {
    if (datos.size() < 2) {
        return;
    }

    quickSortRecursivo(datos, 0, datos.size() - 1);
}

vector<int> generarDatos(size_t cantidad, bool conRepetidos) {
    auto semilla = static_cast<unsigned>(
        chrono::steady_clock::now().time_since_epoch().count());
    mt19937 generador(semilla);

    vector<int> datos(cantidad);

    if (conRepetidos) {
        uniform_int_distribution<int> distribucion(1, static_cast<int>(cantidad));

        for (int& numero : datos) {
            numero = distribucion(generador);
        }
    } else {
        iota(datos.begin(), datos.end(), 1);
        shuffle(datos.begin(), datos.end(), generador);
    }

    return datos;
}

bool estaOrdenado(const vector<int>& datos) {
    return is_sorted(datos.begin(), datos.end());
}

string nombreAlgoritmo(int opcion) {
    switch (opcion) {
        case 1:
            return "Insertion Sort";
        case 2:
            return "Selection Sort";
        case 3:
            return "Bubble Sort";
        case 4:
            return "Merge Sort";
        case 5:
            return "Heap Sort";
        case 6:
            return "Quick Sort";
        default:
            return "Algoritmo desconocido";
    }
}

void ordenarPorOpcion(vector<int>& datos, int opcion) {
    switch (opcion) {
        case 1:
            insertionSort(datos);
            break;
        case 2:
            selectionSort(datos);
            break;
        case 3:
            bubbleSort(datos);
            break;
        case 4:
            mergeSort(datos);
            break;
        case 5:
            heapSort(datos);
            break;
        case 6:
            quickSort(datos);
            break;
    }
}

void medirAlgoritmo(const vector<int>& datosOriginales, int opcion) {
    cout << "Ordenando con " << nombreAlgoritmo(opcion) << "...\n" << flush;

    vector<int> datos = datosOriginales;

    auto inicio = chrono::high_resolution_clock::now();
    ordenarPorOpcion(datos, opcion);
    auto fin = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duracion = fin - inicio;

    cout << "\nAlgoritmo: " << nombreAlgoritmo(opcion) << '\n';
    cout << "Datos ordenados correctamente: " << (estaOrdenado(datos) ? "Si" : "No") << '\n';
    cout << "Tiempo de ejecucion: " << duracion.count() << " ms\n";
}

int leerOpcion(int minimo, int maximo) {
    int opcion;

    while (true) {
        cin >> opcion;

        if (!cin.fail() && opcion >= minimo && opcion <= maximo) {
            return opcion;
        }

        cout << "Opcion invalida. Intente de nuevo: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

size_t seleccionarTamano() {
    cout << "\nSeleccione el tamano de entrada:\n";
    cout << "1. Pequeno  (1,000 datos)\n";
    cout << "2. Mediano  (10,000 datos)\n";
    cout << "3. Grande   (100,000 datos)\n";
    cout << "4. Masivo   (3,000,000 datos)\n";
    cout << "Opcion: ";

    int opcion = leerOpcion(1, 4);

    switch (opcion) {
        case 1:
            return 1000;
        case 2:
            return 10000;
        case 3:
            return 100000;
        case 4:
            return 3000000;
        default:
            return 1000;
    }
}

bool seleccionarTipoDatos() {
    cout << "\nSeleccione el tipo de datos:\n";
    cout << "1. Con datos repetidos (del 1 al tamano del arreglo)\n";
    cout << "2. Sin datos repetidos (del 1 al tamano del arreglo)\n";
    cout << "Opcion: ";

    return leerOpcion(1, 2) == 1;
}

int main() {
    cout << "Analisis de algoritmos de ordenamiento\n";
    cout << "Los datos son enteros del 1 al tamano del arreglo.\n";

    cout << "\nSeleccione el algoritmo:\n";
    cout << "1. Insertion Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Bubble Sort\n";
    cout << "4. Merge Sort\n";
    cout << "5. Heap Sort\n";
    cout << "6. Quick Sort\n";
    cout << "7. Ejecutar todos\n";
    cout << "Opcion: ";

    int algoritmo = leerOpcion(1, 7);
    size_t cantidad = seleccionarTamano();
    bool conRepetidos = seleccionarTipoDatos();

    cout << "\nGenerando " << cantidad << " datos aleatorios";
    cout << (conRepetidos ? " (con repetidos)...\n" : " (sin repetidos)...\n") << flush;
    vector<int> datosOriginales = generarDatos(cantidad, conRepetidos);
    cout << "Datos generados.\n" << flush;

    if (algoritmo == 7) {
        for (int opcion = 1; opcion <= 6; ++opcion) {
            medirAlgoritmo(datosOriginales, opcion);
        }
    } else {
        medirAlgoritmo(datosOriginales, algoritmo);
    }

    return 0;
}
