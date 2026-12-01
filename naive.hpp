#pragma once
#include <string>
#include <vector>

#include "utils.hpp"

using namespace std;

/*
	Busca ingênua: tenta casar o padrão a partir de cada posição do texto.
	Pior caso O(n * m). Serve de referência na comparação de desempenho
	com o KMP e o Aho-Corasick (tarefa 3).
*/
vector<ull> naive_search(const string &S, const string &W) {

	vector<ull> res;

	if (W.empty() || W.size() > S.size()) return res;

	for (ull i = 0; i + W.size() <= S.size(); i++) {

		ull k = 0;
		while (k < W.size() && S[i + k] == W[k]) k++;

		if (k == W.size()) res.emplace_back(i);
	}

	return res;
}
