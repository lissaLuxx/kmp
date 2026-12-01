#include <iostream>
#include <fstream>
#include <cstring>
#include <chrono>
#include "kmp.hpp"


#define DIR "texts/"

using namespace std;


int main(int argc, char *argv[]) {


	string W, S;

	vector<ull> res;

	if (argc > 1) {

		W = argv[2];

		if (strcmp(argv[3], "-f") == 0){

			string filepath = argv[4];

			if (filepath[0] == '"' && filepath[filepath.size() - 1] == '"') {
				filepath.erase(0, 1);
				filepath.erase(filepath.size() - 1);
			}

			ifstream file(DIR + filepath);
			if (!file.is_open()) {

				cerr << "ERRO: Arquivo não encontrado.";
				return 1;
			}

			string line;
			while(getline(file, line)) {

				S += line;
				S += '\n';

			}

		}

		else S = argv[3];
	}

	else {
		cout << "Digite o padrão: ";
		cin >> W;

		cout << "Digite o texto-fonte: ";
		cin >> S;
	}

	if (W[0] == '"' && W[W.size() - 1] == '"') {
		W.erase(0, 1);
		W.erase(W.size() - 1);
	}


	auto start = chrono::high_resolution_clock::now();
	if (argc > 1 && strcmp(argv[1], "kmp") == 0) res = kmp_search(S, W);
	else if (argc == 1) res = kmp_search(S, W);
	// else
	auto end = chrono::high_resolution_clock::now();

	auto duration = duration_cast<chrono::microseconds>(end - start);

	cout << "[RUNTIME: " << duration.count() << "microsec | READ THROUGH " << S.size() << " CHARACTERS]\n";
	cout << "Padrão \"" << W << "\" encontrado " << res.size() << " vezes.\nPosições: [ ";
	for (int i = 0; i < res.size(); i++) {

		cout << res[i] << " ";

	}


	cout << "]\n";

	return 0;
}
