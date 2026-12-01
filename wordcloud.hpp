#pragma once
#include <cmath>
#include <fstream>
#include <string>
#include <vector>

#include "utils.hpp"
#include "hash_table.hpp"
#include "sort.hpp"

using namespace std;

/*
	Nuvem de palavras (tarefa 9): as palavras que mais aparecem em um
	conjunto de textos.

	1. Tokenizar: lê UTF-8, passa para minúsculas e mantém os acentos.
	2. Contar:    tabela hash própria (hash_table.hpp), palavra -> frequência.
	3. Filtrar:   tira stopwords (português e inglês) e palavras com menos de 3 letras.
	4. Ordenar:   merge sort próprio (sort.hpp), da mais para a menos frequente.
	5. Desenhar:  posiciona em espiral de Arquimedes e gera um SVG.
*/

const char *STOPWORDS[] = {
	// português
	"que", "não", "nao", "uma", "com", "para", "por", "mais", "como", "mas", "foi",
	"ele", "ela", "das", "dos", "tem", "seu", "sua", "seus", "suas", "nem", "nos",
	"nas", "num", "numa", "pelo", "pela", "pelos", "pelas", "este", "esta", "estes",
	"estas", "esse", "essa", "esses", "essas", "isto", "isso", "aquele", "aquela",
	"aqueles", "aquelas", "aquilo", "quando", "muito", "muita", "muitos", "muitas",
	"também", "já", "até", "entre", "depois", "sem", "mesmo", "mesma", "aos", "eles",
	"elas", "você", "vocês", "lhe", "lhes", "meu", "minha", "meus", "minhas", "teu",
	"tua", "teus", "tuas", "nosso", "nossa", "nossos", "nossas", "dele", "dela",
	"deles", "delas", "era", "eram", "ser", "são", "sou", "estava", "estou", "está",
	"estão", "esteve", "tinha", "tinham", "ter", "havia", "há", "houve", "fosse",
	"fora", "seja", "sido", "ainda", "onde", "qual", "quais", "quem", "porque",
	"pois", "assim", "então", "sobre", "outro", "outra", "outros", "outras", "todo",
	"toda", "todos", "todas", "tão", "tanto", "tanta", "cada", "lá", "aqui", "ali",
	"agora", "nunca", "sempre", "só", "apenas", "bem", "nada", "tudo", "algum",
	"alguma", "alguns", "algumas", "coisa", "disse", "fez", "faz", "vez", "uns",
	"umas", "contra", "desde", "sob", "após", "comigo", "consigo", "mim", "ti",
	"pouco", "pode", "podia", "fazer", "dizer", "talvez", "ora", "logo", "senão",
	"enfim", "quase", "nenhum", "nenhuma",
	// inglês
	"the", "and", "for", "that", "with", "you", "this", "but", "his", "her", "she",
	"him", "they", "them", "their", "from", "had", "have", "has", "was", "were",
	"are", "not", "all", "said", "will", "would", "there", "what", "which", "who",
	"when", "into", "out", "one", "unto", "shall", "upon", "then", "than", "its",
	"our", "your", "also", "been", "being", "can", "could", "should", "did", "does",
	"any", "some", "more", "most", "such", "only", "very", "over", "after", "before"
};

// Fonte e cores do desenho (as mesmas da apresentação).
const char *CLOUD_COLORS[] = { "#1C2B22", "#1E7A30", "#CD191E", "#2F9E41" };

struct CloudStats {

	ull words_read = 0;	// todas as palavras lidas
	ull distinct = 0;	// palavras distintas depois do filtro
};

struct PlacedWord {

	string word;
	ull count;
	double size;		// tamanho da fonte
	double x, y, w, h;	// caixa ocupada (x, y = canto superior esquerdo)
};

// Número de caracteres de uma string UTF-8 (conta só os bytes que iniciam um caractere).
ull utf8_length(const string &s) {

	ull n = 0;
	for (unsigned char c : s) if ((c & 0xC0) != 0x80) n++;
	return n;
}

/*
	Lê o texto e soma cada palavra na tabela.
	Letra = A-Z, a-z ou um caractere acentuado latino (UTF-8 começando com 0xC3,
	exceto × e ÷). Qualquer outro símbolo separa palavras.
*/
void count_words(const string &text, HashTable &counts, const HashTable &stop, CloudStats &stats) {

	string word;

	auto flush = [&]() {

		if (word.empty()) return;

		stats.words_read++;

		if (utf8_length(word) >= 3 && !stop.contains(word)) counts.add(word);

		word.clear();
	};

	for (ull i = 0; i < text.size(); i++) {

		unsigned char c = text[i];

		if (c >= 'a' && c <= 'z') word.push_back(c);

		else if (c >= 'A' && c <= 'Z') word.push_back(c - 'A' + 'a');

		else if (c == 0xC3 && i + 1 < text.size()) {

			unsigned char d = text[i + 1];

			if (d >= 0x80 && d <= 0xBF && d != 0x97 && d != 0xB7) {

				// Maiúsculas acentuadas (À..Þ) viram minúsculas somando 0x20.
				if (d <= 0x9E) d += 0x20;

				word.push_back((char) 0xC3);
				word.push_back((char) d);
				i++;
			}
			else flush();
		}

		else flush();
	}

	flush();
}

HashTable build_stopwords() {

	HashTable stop(512);

	for (const char *w : STOPWORDS) stop.add(w);

	return stop;
}

// Conta, filtra e ordena. Devolve as palavras da mais para a menos frequente.
vector<HashEntry> rank_words(const vector<string> &texts, CloudStats &stats) {

	HashTable stop = build_stopwords();
	HashTable counts;

	for (const string &t : texts) count_words(t, counts, stop, stats);

	vector<HashEntry> kept = counts.entries();
	stats.distinct = kept.size();

	merge_sort(kept, [](const HashEntry &a, const HashEntry &b) {
		if (a.value != b.value) return a.value > b.value;
		return a.key < b.key;
	});

	return kept;
}

bool boxes_overlap(const PlacedWord &a, double x, double y, double w, double h) {

	const double pad = 4;

	return !(x + w + pad <= a.x || a.x + a.w + pad <= x ||
		 y + h + pad <= a.y || a.y + a.h + pad <= y);
}

/*
	Posiciona as `top` palavras mais frequentes.
	Fonte de 12 a 96 px, em escala logarítmica da frequência.
	Cada palavra anda numa espiral de Arquimedes a partir do centro e fica
	na primeira posição em que sua caixa não bate em nenhuma outra.
	Se não couber no desenho, a palavra é pulada.
*/
vector<PlacedWord> layout_cloud(const vector<HashEntry> &ranked, ull top, double width, double height) {

	vector<PlacedWord> placed;

	ull n = ranked.size() < top ? ranked.size() : top;
	if (n == 0) return placed;

	const double min_size = 12, max_size = 96;
	double lmax = log((double) ranked[0].value);
	double lmin = log((double) ranked[n - 1].value);

	double cx = width / 2, cy = height / 2;

	for (ull i = 0; i < n; i++) {

		double t = (lmax > lmin) ? (log((double) ranked[i].value) - lmin) / (lmax - lmin) : 1.0;
		double size = min_size + (max_size - min_size) * t;

		// Largura estimada: caracteres x fonte x 0,65 (média folgada de uma fonte sem serifa).
		double w = utf8_length(ranked[i].key) * size * 0.65;
		double h = size * 1.1;

		// Espiral de Arquimedes: r = a * theta (achatada na vertical para caber no retângulo).
		for (double theta = 0; ; theta += 0.05) {

			double r = 3.0 * theta;

			if (r > width) break;	// rodou o desenho inteiro e não coube

			double x = cx + r * cos(theta) - w / 2;
			double y = cy + r * sin(theta) * (height / width) - h / 2;

			if (x < 0 || y < 0 || x + w > width || y + h > height) continue;

			bool free = true;

			for (const PlacedWord &p : placed) {

				if (boxes_overlap(p, x, y, w, h)) { free = false; break; }
			}

			if (free) {

				placed.push_back({ ranked[i].key, ranked[i].value, size, x, y, w, h });
				break;
			}
		}
	}

	return placed;
}

bool write_svg(const vector<PlacedWord> &placed, double width, double height, const string &path) {

	ofstream out(path, ios::binary);
	if (!out.is_open()) return false;

	out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width << "\" height=\"" << height
	    << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
	out << "<rect width=\"100%\" height=\"100%\" fill=\"#F6F4EE\"/>\n";

	for (ull i = 0; i < placed.size(); i++) {

		const PlacedWord &p = placed[i];

		out << "<text x=\"" << p.x + p.w / 2 << "\" y=\"" << p.y + p.h / 2
		    << "\" font-size=\"" << p.size << "\" fill=\"" << CLOUD_COLORS[i % 4]
		    << "\" font-family=\"'Source Sans 3', Helvetica, Arial, sans-serif\""
		    << " text-anchor=\"middle\" dominant-baseline=\"central\">"
		    << p.word << "<title>" << p.word << ": " << p.count << "</title></text>\n";
	}

	out << "</svg>\n";

	return true;
}
