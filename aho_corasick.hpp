#pragma once
#include <string>
#include <vector>

#include "utils.hpp"

using namespace std;

/*
	Aho-Corasick: busca várias palavras numa única passada pelo texto.

	1. Trie: todas as palavras numa árvore de prefixos (por byte, então
	   funciona com UTF-8 sem tratamento especial).
	2. Links de falha: a "tabela de falhas" do KMP generalizada para a
	   trie. Calculados por BFS, nível a nível.
	3. Links de saída: apontam para o próximo nó, na cadeia de falhas,
	   onde termina alguma palavra. Assim acha palavras dentro de outras
	   ("he" dentro de "she").

	Construção O(m * alfabeto), m = soma dos tamanhos das palavras.
	Busca O(n + z), n = tamanho do texto, z = número de ocorrências.
*/

class AhoCorasick {

	private:

		static const int ALPHABET = 256;

		struct Node {

			int next[ALPHABET];	// transições (completadas na construção)
			int fail;		// link de falha
			int out;		// link de saída (-1 se não há)
			vector<ull> ends;	// palavras que terminam neste nó

			Node() {

				for (int c = 0; c < ALPHABET; c++) next[c] = -1;
				fail = 0;
				out = -1;
			}
		};

		vector<Node> nodes;
		vector<string> words;

		void insert(ull id) {

			int cur = 0;

			for (unsigned char c : words[id]) {

				if (nodes[cur].next[c] == -1) {

					nodes[cur].next[c] = nodes.size();
					nodes.emplace_back();
				}

				cur = nodes[cur].next[c];
			}

			nodes[cur].ends.emplace_back(id);
		}

		void build_links() {

			// Fila do BFS feita com vector + índice de leitura.
			vector<int> queue;
			ull head = 0;

			// Filhos da raiz falham para a raiz; transições ausentes voltam à raiz.
			for (int c = 0; c < ALPHABET; c++) {

				int v = nodes[0].next[c];

				if (v == -1) nodes[0].next[c] = 0;
				else {

					nodes[v].fail = 0;
					queue.emplace_back(v);
				}
			}

			while (head < queue.size()) {

				int u = queue[head++];

				for (int c = 0; c < ALPHABET; c++) {

					int v = nodes[u].next[c];
					int f = nodes[nodes[u].fail].next[c];

					if (v == -1) {

						// Sem filho: herda a transição do nó de falha.
						// Isso vira um autômato e a busca nunca precisa voltar.
						nodes[u].next[c] = f;
						continue;
					}

					nodes[v].fail = f;
					nodes[v].out = nodes[f].ends.empty() ? nodes[f].out : f;

					queue.emplace_back(v);
				}
			}
		}

	public:

		AhoCorasick(const vector<string> &patterns) : words(patterns) {

			nodes.emplace_back();	// raiz

			for (ull i = 0; i < words.size(); i++) {

				if (!words[i].empty()) insert(i);
			}

			build_links();
		}

		// Devolve, para cada palavra (na ordem recebida), as posições em que ela começa.
		vector<vector<ull>> search(const string &S) const {

			vector<vector<ull>> res(words.size());
			int state = 0;

			for (ull j = 0; j < S.size(); j++) {

				state = nodes[state].next[(unsigned char) S[j]];

				int t = nodes[state].ends.empty() ? nodes[state].out : state;

				while (t != -1) {

					for (ull id : nodes[t].ends) {

						res[id].emplace_back(j + 1 - words[id].size());
					}

					t = nodes[t].out;
				}
			}

			return res;
		}

		ull node_count() const { return nodes.size(); }
};
