#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int sumaDigitos(int num) {
  if (num == 11 || num == 22)
    return num;
  int suma = 0;
  while (num > 0) {
    suma += num % 10; // extrae el último dígito
    num /= 10;        // elimina el último dígito
  }
  return suma;
}

int buscarKeyPorLetra(const map<int, vector<string>> &tabla,
                      const string &letra) {
  for (const auto &par : tabla) {          // recorre cada {key, vector}
    for (const auto &valor : par.second) { // recorre el vector<string>
      if (valor == letra) {
        return par.first; // retorna la key si coincide
      }
    }
  }
  return -1; // si no se encuentra
}

int main() {

  map<int, vector<string>> tabla = {
      {1, {"a", "j", "s"}}, {2, {"b", "k", "t"}},      {3, {"c", "l", "u"}},
      {4, {"d", "m", "v"}}, {5, {"e", "n", "ñ", "w"}}, {6, {"f", "o", "x"}},
      {7, {"g", "p", "y"}}, {8, {"h", "q", "z"}},      {9, {"i", "r"}}};

  string firstname;
  string secondname;
  string firstlastname;
  string secondlastname;
  cout << "Primer Nombre: ";
  cin >> firstname;
  cout << "Segundo Nombre: ";
  cin >> secondname;
  cout << "Primer Apellido: ";
  cin >> firstlastname;
  cout << "Segundo Apellido: ";
  cin >> secondlastname;

  int sumFirstName = 0;
  for (const auto &word : firstname) {
    string letra(1, word);
    sumFirstName += buscarKeyPorLetra(tabla, letra);
  }
  int sumSecondName = 0;
  for (const auto &word : secondname) {
    string letra(1, word);
    sumSecondName += buscarKeyPorLetra(tabla, letra);
  }
  int sumFirsLastname = 0;
  for (const auto &word : firstlastname) {
    string letra(1, word);
    sumFirsLastname += buscarKeyPorLetra(tabla, letra);
  }
  int sumSecondLastname = 0;
  for (const auto &word : secondlastname) {
    string letra(1, word);
    sumSecondLastname += buscarKeyPorLetra(tabla, letra);
  }

  cout << firstname << "=> suma digitos: " << sumaDigitos(sumFirstName)
       << " | primera letra: "
       << buscarKeyPorLetra(tabla, string(1, firstname[0]))
       << " | cantidad de letras: " << firstname.size() << "\n";
  cout << secondname << "=> suma digitos: " << sumaDigitos(sumSecondName)
       << " | primera letra: "
       << buscarKeyPorLetra(tabla, string(1, secondname[0]))
       << " | cantidad de letras: " << secondname.size() << "\n";
  cout << firstlastname << "=> suma digitos: " << sumaDigitos(sumFirsLastname)
       << " | primera letra: "
       << buscarKeyPorLetra(tabla, string(1, firstlastname[0]))
       << " | cantidad de letras: " << firstlastname.size() << "\n";
  cout << secondlastname
       << "=> suma digitos: " << sumaDigitos(sumSecondLastname)
       << " | primera letra: "
       << buscarKeyPorLetra(tabla, string(1, secondlastname[0]))
       << " | cantidad de letras: " << secondlastname.size() << "\n";

  int sumaTotal =
      sumFirstName + sumSecondName + sumFirsLastname + sumSecondLastname;
  int letrasTotal = firstname.size() + secondname.size() +
                    firstlastname.size() + secondlastname.size();
  cout << "suma digitos de nombre completo: " << sumaDigitos(sumaTotal) << endl;
  cout << "total letras: " << letrasTotal << endl;

  return 0;
}