
//permutar

//validar

//diccionario

#include "../../lib/LindaDriver/LindaDriver.hpp"
#include <cstring>
#include <cmath>

#include <iostream>
#include <string>

#include <vector>
#include <fstream>
#include <set>
#include <map>
#include <thread>

using namespace std;

map<char, int> puntajes = {
    {'A',1},{'E',1},{'I',1},{'L',1},{'N',1},{'O',1},{'R',1},{'S',1},{'T',1},{'U',1},
    {'D',2},{'G',2},{'B',3},{'C',3},{'M',3},{'P',3},{'F',4},{'H',4},{'V',4},{'Y',4},
    {'Q',5},{'J',8},{'X',8},{'Z',10}
};

set<string> cargarDiccionario() {
    set<string> dicc;
    ifstream archivo("Spanish.dic");
    string palabra;
    
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo Spanish.dic" << endl;
        return dicc;
    }
    
    while (getline(archivo, palabra)) {
        // Eliminar sufijos gramaticales (todo después de /)
        size_t pos = palabra.find('/');
        if (pos != string::npos) {
            palabra = palabra.substr(0, pos);  // Tomar solo la parte antes de /
        }
        
        string limpia;
        for (unsigned char c : palabra) {
            if (c >= 'a' && c <= 'z') c = toupper(c);
            if (c >= 'A' && c <= 'Z') limpia += c;
        }
        
        if (!limpia.empty() && limpia.length() > 1) {
            dicc.insert(limpia);
        }
    }
    
    archivo.close();
    cout << "Diccionario cargado: " << dicc.size() << " palabras" << endl;
    return dicc;
}
// Declarar funciones primero


int calcularPuntaje(string palabra) {
    int total = 0;
    for (char c : palabra) total += puntajes[c];
    return total;
}

void buscarMejor(string& letras, int t, string actual, vector<bool>& usadas,
                string& mejorPalabra, int& mejorPuntaje, set<string>& dicc) {
    if (actual.length() == t) {
        if (dicc.count(actual)) {
            int puntaje = calcularPuntaje(actual);
            if (puntaje > mejorPuntaje) {
                mejorPuntaje = puntaje;
                mejorPalabra = actual;
            }
        }
        return;
    }
    
    for (int i = 0; i < letras.length(); i++) {
        if (!usadas[i]) {
            usadas[i] = true;
            buscarMejor(letras, t, actual + letras[i], usadas, mejorPalabra, mejorPuntaje, dicc);
            usadas[i] = false;
        }
    }
}

bool esNumero(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c)) return false;
    }
    return true;
}

//-----------------------------------------------------
int main(int argc, char *argv[]) {
  if (argc < 2) {
    cerr << "Start as:" << endl;
    cerr << "   example <IP_LS> <Port_LS>" << endl;
    cerr << "      <IP_LS>: Linda server IP address" << endl;
    cerr << "      <Port_LS>: Linda server listen port" << endl;
    return 1;
  }

  // invoke LindaDriver and connect to the server
  LD LindaDriver(argv[1], argv[2]);
  // Connected to server

  cout << "Connected successfully to Linda server" << endl;

	set<string> dicc = cargarDiccionario();

///////////////////////////////////////////
//sacar("calcular", ¡letras, ¡tamaño)
	Tuple patron("calcular", "?X", "?X");
	Tuple tarea = LindaDriver.IN(patron);
	string tam = "";
	tam = tarea.get(3);
	string letras;  //
	letras = tarea.get(2);
	int tamaño;//
	cout << "DEBUG: letras='" << letras << "', tam='" << tam << "'" << endl;
	//for (char& c : letras) c = toupper(c);
	

//Mientras tamaño != PARAR
	while(tam != "PARAR"){

	if (!esNumero(tam)) {
        cerr << "Error: tamaño no válido '" << tam << "'. Esperando siguiente tarea..." << endl;
        // Obtener siguiente tarea y continuar
        tarea = LindaDriver.IN(patron);
	cout << "DEBUG - Tupla completa: ";
	for (int i = 0; i < tarea.size(); i++) {
    	cout << "[" << i << "]: '" << tarea.get(i) << "' ";
	}
	cout << endl;
        tam = tarea.get(3);//
        letras = tarea.get(2);//
        continue;
    	}

	tamaño = stoi(tam);
	//diccionario
	string mejorPalabra = "";//
	int mejorPuntaje = -1;//
	
	vector<bool> usadas(letras.length(), false);//

	buscarMejor(letras, tamaño, "", usadas, mejorPalabra, mejorPuntaje, dicc);//

	//res = score(tamaño)
	
	 if (mejorPuntaje == -1) {
        	cout << "No hay palabras validas" << endl;
		mejorPuntaje=0;
		mejorPalabra = "No Hay";
    	} else {
        	cout << mejorPalabra << " " << mejorPuntaje << endl;
    	}

	//meter("score", !palabra, !res)
	Tuple resultado("score", mejorPalabra, to_string(mejorPuntaje));
	LindaDriver.OUT(resultado);

	std::this_thread::sleep_for(std::chrono::seconds(30));

	//sacar("calcular", !letras, !tamaño)
	tarea = LindaDriver.IN(patron);
	tam = tarea.get(3);
	letras = tarea.get(2);
	cout << "DEBUG: letras='" << letras << "', tam='" << tam << "'" << endl;
//Mientras
	}

////
//meter("calcular", !letras, !parar)
	Tuple parar("calcular", "PARAR", "PARAR");
	LindaDriver.OUT(parar);
///////////////////////////////////////////
}
//min 5


