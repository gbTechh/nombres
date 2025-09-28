#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int sumaDigitos(int num) {
  while (num > 9 && num != 11 && num != 22) {
    int suma = 0;
    while (num > 0) {
      suma += num % 10;
      num /= 10;
    }
    num = suma;
  }
  return num;
}

string toLowerCase(const string &str) {
  string result = str;
  for (char &c : result) {
    c = tolower(c);
  }
  return result;
}

bool esNombreValido(const string &nombre) {
  if (nombre.empty())
    return true; // Permitir vacíos para opcionales

  return true;
}

string normalizarLetra(const string &letra) {
  string l = toLowerCase(letra);
  if (l == "á" || l == "à")
    return "a";
  if (l == "é" || l == "è")
    return "e";
  if (l == "í" || l == "ì")
    return "i";
  if (l == "ó" || l == "ò")
    return "o";
  if (l == "ú" || l == "ù")
    return "u";
  return l;
}

int buscarKeyPorLetra(const map<int, vector<string>> &tabla,
                      const string &letra) {
  string letraNormalizada = normalizarLetra(letra);
  for (const auto &par : tabla) {
    for (const auto &valor : par.second) {
      if (valor == letraNormalizada) {
        return par.first;
      }
    }
  }
  return 0; // Ignorar letras no encontradas
}

int sumaVocales(const string &nombre, const map<int, vector<string>> &tabla) {
  int suma = 0;
  for (char c : nombre) {
    string letra(1, tolower(c));
    if (letra == "a" || letra == "e" || letra == "i" || letra == "o" ||
        letra == "u") {
      suma += buscarKeyPorLetra(tabla, letra);
    }
  }
  return sumaDigitos(suma);
}

int sumaConsonantes(const string &nombre,
                    const map<int, vector<string>> &tabla) {
  int suma = 0;
  for (char c : nombre) {
    string letra(1, tolower(c));
    if (letra != "a" && letra != "e" && letra != "i" && letra != "o" &&
        letra != "u" && isalpha(c)) {
      suma += buscarKeyPorLetra(tabla, letra);
    }
  }
  return sumaDigitos(suma);
}

map<int, string> interpretaciones = {
    {1, "Liderazgo, independencia, ambición"},
    {2, "Diplomacia, sensibilidad, cooperación"},
    {3, "Creatividad, expresión, alegría"},
    {4, "Estabilidad, disciplina, trabajo duro"},
    {5, "Aventura, libertad, cambio"},
    {6, "Armonía, responsabilidad, familia"},
    {7, "Espiritualidad, introspección, sabiduría"},
    {8, "Éxito, poder, abundancia"},
    {9, "Idealismo, humanidad, compasión"},
    {11, "Intuición, inspiración"},
    {22, "Constructor, visión práctica"}};

void mostrarInterpretacion(int numero) {
  if (interpretaciones.find(numero) != interpretaciones.end()) {
    cout << "Interpretación: " << interpretaciones[numero] << endl;
  } else {
    cout << "Número no válido para interpretación" << endl;
  }
}

void mostrarGraficoConsola(int valor, const string &etiqueta) {
  cout << etiqueta << ": ";
  for (int i = 0; i < valor; i++) {
    cout << "*";
  }
  cout << " (" << valor << ")" << endl;
}

void guardarResultados(const string &firstname, int sumFirstName,
                       const string &secondname, int sumSecondName,
                       const string &firstlastname, int sumFirsLastname,
                       const string &secondlastname, int sumSecondLastname,
                       int sumaTotal, int letrasTotal, int numeroDestino) {
  ofstream archivo("resultados_numerologia.txt");
  if (!archivo) {
    cout << "Error al crear el archivo." << endl;
    return;
  }
  archivo << "=== Análisis Numerológico ===\n";
  archivo << "Primer Nombre: " << firstname << "\n";
  archivo << "- Suma de dígitos: " << sumaDigitos(sumFirstName) << "\n";
  archivo << "- Interpretación: " << interpretaciones[sumaDigitos(sumFirstName)]
          << "\n";
  // Agrega similares para otros
  archivo << "Suma total: " << sumaDigitos(sumaTotal) << "\n";
  archivo << "Total letras: " << letrasTotal << "\n";
  if (numeroDestino != -1) {
    archivo << "Número de destino: " << numeroDestino << "\n";
  }
  archivo.close();
  cout << "Resultados guardados en resultados_numerologia.txt" << endl;
}

int main() {

  map<int, vector<string>> tabla = {
      {1, {"a", "j", "s"}}, {2, {"b", "k", "t"}},      {3, {"c", "l", "u"}},
      {4, {"d", "m", "v"}}, {5, {"e", "n", "ñ", "w"}}, {6, {"f", "o", "x"}},
      {7, {"g", "p", "y"}}, {8, {"h", "q", "z"}},      {9, {"i", "r"}}};

  string firstname, secondname, firstlastname, secondlastname;
  cout << "Primer Nombre: ";
  getline(cin, firstname);
  firstname = toLowerCase(firstname);
  cout << "Segundo Nombre (presione Enter si no tiene): ";
  getline(cin, secondname);
  secondname = toLowerCase(secondname);
  cout << "Primer Apellido: ";
  getline(cin, firstlastname);
  firstlastname = toLowerCase(firstlastname);
  cout << "Segundo Apellido (presione Enter si no tiene): ";
  getline(cin, secondlastname);
  secondlastname = toLowerCase(secondlastname);

  if (!esNombreValido(firstname) || !esNombreValido(secondname) ||
      !esNombreValido(firstlastname) || !esNombreValido(secondlastname)) {
    cout << "Error: Ingrese nombres válidos (solo letras)." << endl;
    return 1;
  }

  int dia = -1, mes = -1, anio = -1;
  cout << "¿Desea ingresar fecha de nacimiento? (s/n): ";
  string respuesta;
  getline(cin, respuesta);

  if (respuesta == "s" || respuesta == "S") {
    cout << "Ingrese día: ";
    string inputDia;
    getline(cin, inputDia);
    dia = stoi(inputDia);

    cout << "Ingrese mes: ";
    string inputMes;
    getline(cin, inputMes);
    mes = stoi(inputMes);

    cout << "Ingrese año: ";
    string inputAnio;
    getline(cin, inputAnio);
    anio = stoi(inputAnio);
  }

  int numeroDestino = 1;

  string nombreCompleto =
      firstname + secondname + firstlastname + secondlastname;

  int sumFirstName = 0;
  for (char c : firstname) {
    string letra(1, c);
    sumFirstName += buscarKeyPorLetra(tabla, letra);
  }
  int sumSecondName = 0;
  for (char c : secondname) {
    string letra(1, c);
    sumSecondName += buscarKeyPorLetra(tabla, letra);
  }
  int sumFirsLastname = 0;
  for (char c : firstlastname) {
    string letra(1, c);
    sumFirsLastname += buscarKeyPorLetra(tabla, letra);
  }
  int sumSecondLastname = 0;
  for (char c : secondlastname) {
    string letra(1, c);
    sumSecondLastname += buscarKeyPorLetra(tabla, letra);
  }

  int sumaTotal =
      sumFirstName + sumSecondName + sumFirsLastname + sumSecondLastname;
  int letrasTotal = firstname.size() + secondname.size() +
                    firstlastname.size() + secondlastname.size();

  cout << "\n=== Análisis Numerológico ===\n";

  if (!firstname.empty()) {
    cout << "Primer Nombre: " << firstname << "\n";
    cout << "- Suma de dígitos: " << sumaDigitos(sumFirstName) << "\n";
    cout << "- ";
    mostrarInterpretacion(sumaDigitos(sumFirstName));
    cout << "- Primera letra: "
         << buscarKeyPorLetra(tabla, string(1, firstname[0])) << "\n";
    cout << "- Cantidad de letras: " << firstname.size() << "\n";
    cout << "- Número de vocales: " << sumaVocales(firstname, tabla) << "\n";
    cout << "- Número de consonantes: " << sumaConsonantes(firstname, tabla)
         << "\n";
  }

  if (!secondname.empty()) {
    cout << "Segundo Nombre: " << secondname << "\n";
    cout << "- Suma de dígitos: " << sumaDigitos(sumSecondName) << "\n";
    cout << "- ";
    mostrarInterpretacion(sumaDigitos(sumSecondName));
    cout << "- Primera letra: "
         << buscarKeyPorLetra(tabla, string(1, secondname[0])) << "\n";
    cout << "- Cantidad de letras: " << secondname.size() << "\n";
    cout << "- Número de vocales: " << sumaVocales(secondname, tabla) << "\n";
    cout << "- Número de consonantes: " << sumaConsonantes(secondname, tabla)
         << "\n";
  }

  if (!firstlastname.empty()) {
    cout << "Primer Apellido: " << firstlastname << "\n";
    cout << "- Suma de dígitos: " << sumaDigitos(sumFirsLastname) << "\n";
    cout << "- ";
    mostrarInterpretacion(sumaDigitos(sumFirsLastname));
    cout << "- Primera letra: "
         << buscarKeyPorLetra(tabla, string(1, firstlastname[0])) << "\n";
    cout << "- Cantidad de letras: " << firstlastname.size() << "\n";
    cout << "- Número de vocales: " << sumaVocales(firstlastname, tabla)
         << "\n";
    cout << "- Número de consonantes: " << sumaConsonantes(firstlastname, tabla)
         << "\n";
  }

  if (!secondlastname.empty()) {
    cout << "Segundo Apellido: " << secondlastname << "\n";
    cout << "- Suma de dígitos: " << sumaDigitos(sumSecondLastname) << "\n";
    cout << "- ";
    mostrarInterpretacion(sumaDigitos(sumSecondLastname));
    cout << "- Primera letra: "
         << buscarKeyPorLetra(tabla, string(1, secondlastname[0])) << "\n";
    cout << "- Cantidad de letras: " << secondlastname.size() << "\n";
    cout << "- Número de vocales: " << sumaVocales(secondlastname, tabla)
         << "\n";
    cout << "- Número de consonantes: "
         << sumaConsonantes(secondlastname, tabla) << "\n";
  }

  cout << "\n=== Total Nombre Completo ===\n";
  cout << "Suma de dígitos: " << sumaDigitos(sumaTotal) << "\n";
  cout << "- ";
  mostrarInterpretacion(sumaDigitos(sumaTotal));
  cout << "Total letras: " << letrasTotal << "\n";
  cout << "- Número de vocales total: " << sumaVocales(nombreCompleto, tabla)
       << "\n";
  cout << "- Número de consonantes total: "
       << sumaConsonantes(nombreCompleto, tabla) << "\n";

  if (numeroDestino != -1) {
    cout << "Número de destino: " << numeroDestino << "\n";
    cout << "- ";
    mostrarInterpretacion(numeroDestino);
  }

  cout << "\n=== Distribución de Números ===\n";
  if (!firstname.empty())
    mostrarGraficoConsola(sumaDigitos(sumFirstName), "Primer Nombre");
  if (!secondname.empty())
    mostrarGraficoConsola(sumaDigitos(sumSecondName), "Segundo Nombre");
  if (!firstlastname.empty())
    mostrarGraficoConsola(sumaDigitos(sumFirsLastname), "Primer Apellido");
  if (!secondlastname.empty())
    mostrarGraficoConsola(sumaDigitos(sumSecondLastname), "Segundo Apellido");
  mostrarGraficoConsola(sumaDigitos(sumaTotal), "Total");

  guardarResultados(firstname, sumFirstName, secondname, sumSecondName,
                    firstlastname, sumFirsLastname, secondlastname,
                    sumSecondLastname, sumaTotal, letrasTotal, numeroDestino);

  return 0;
}