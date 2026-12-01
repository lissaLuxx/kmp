// No Windows, incluído antes de tudo: depois do "using namespace std" dos
// cabeçalhos, o byte do windows.h conflita com std::byte.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#endif

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <chrono>

#include "kmp.hpp"
#include "naive.hpp"
#include "aho_corasick.hpp"
#include "wordcloud.hpp"


#define DIR "texts/"

using namespace std;

using Clock = chrono::high_resolution_clock;


void usage() {

	cout << "Uso:\n"
	     << "  ./output kmp   PADRAO (-f ARQUIVO | TEXTO)\n"
	     << "  ./output naive PADRAO (-f ARQUIVO | TEXTO)\n"
	     << "  ./output aho   -f ARQUIVO PALAVRA [PALAVRA...]\n"
	     << "  ./output bench -f ARQUIVO PALAVRA [PALAVRA...] [-r REPETICOES]\n"
	     << "  ./output cloud -f ARQUIVO [ARQUIVO...] [-n PALAVRAS] [-o SAIDA.svg]\n"
	     << "Arquivos são procurados primeiro em " << DIR << " e depois no caminho dado.\n";
}

string strip_quotes(string s) {

	if (s.size() >= 2 && s[0] == '"' && s[s.size() - 1] == '"') {
		s.erase(0, 1);
		s.erase(s.size() - 1);
	}

	return s;
}

// Lê o arquivo inteiro, byte a byte (as posições batem com o arquivo).
bool read_file(const string &name, string &out) {

	ifstream file(DIR + name, ios::binary);
	if (!file.is_open()) file.open(name, ios::binary);
	if (!file.is_open()) return false;

	stringstream ss;
	ss << file.rdbuf();
	out = ss.str();

	return true;
}

double elapsed_ms(Clock::time_point start, Clock::time_point end) {

	return chrono::duration<double, milli>(end - start).count();
}

void print_positions(const vector<ull> &res) {

	cout << "Posições: [ ";
	for (ull i = 0; i < res.size(); i++) cout << res[i] << " ";
	cout << "]\n";
}


int run_single(const string &mode, const vector<string> &args, const vector<string> &files) {

	string W, S;

	if (args.empty()) { usage(); return 1; }

	W = args[0];

	if (!files.empty()) {

		if (!read_file(files[0], S)) {
			cerr << "ERRO: Arquivo não encontrado: " << files[0] << "\n";
			return 1;
		}
	}
	else if (args.size() > 1) S = args[1];
	else { usage(); return 1; }

	vector<ull> res;

	auto start = Clock::now();
	if (mode == "kmp") res = kmp_search(S, W);
	else res = naive_search(S, W);
	auto end = Clock::now();

	auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

	cout << "[RUNTIME: " << duration.count() << "microsec | READ THROUGH " << S.size() << " CHARACTERS]\n";
	cout << "Padrão \"" << W << "\" encontrado " << res.size() << " vezes.\n";
	print_positions(res);

	return 0;
}


int run_aho(const vector<string> &words, const vector<string> &files) {

	string S;

	if (files.empty() || words.empty()) { usage(); return 1; }

	if (!read_file(files[0], S)) {
		cerr << "ERRO: Arquivo não encontrado: " << files[0] << "\n";
		return 1;
	}

	auto start = Clock::now();
	AhoCorasick ac(words);
	auto built = Clock::now();
	vector<vector<ull>> res = ac.search(S);
	auto end = Clock::now();

	cout << "[BUILD: " << elapsed_ms(start, built) << " ms (" << ac.node_count() << " nós) | SEARCH: "
	     << elapsed_ms(built, end) << " ms | READ THROUGH " << S.size() << " CHARACTERS]\n";

	for (ull i = 0; i < words.size(); i++) {

		cout << "\"" << words[i] << "\" encontrado " << res[i].size() << " vezes. ";
		print_positions(res[i]);
	}

	return 0;
}


/*
	Tarefa 3, comparação de desempenho.
	A ingênua e o KMP leem o texto uma vez por palavra;
	o Aho-Corasick (construção incluída) lê uma vez para todas.
*/
int run_bench(const vector<string> &words, const vector<string> &files, int runs) {

	string S;

	if (files.empty() || words.empty()) { usage(); return 1; }

	if (!read_file(files[0], S)) {
		cerr << "ERRO: Arquivo não encontrado: " << files[0] << "\n";
		return 1;
	}

	double t_naive = 0, t_kmp = 0, t_aho = 0;
	vector<vector<ull>> r_naive, r_kmp, r_aho;

	for (int r = 0; r < runs; r++) {

		r_naive.assign(words.size(), {});
		r_kmp.assign(words.size(), {});

		auto a = Clock::now();
		for (ull i = 0; i < words.size(); i++) r_naive[i] = naive_search(S, words[i]);
		auto b = Clock::now();
		for (ull i = 0; i < words.size(); i++) r_kmp[i] = kmp_search(S, words[i]);
		auto c = Clock::now();
		AhoCorasick ac(words);
		r_aho = ac.search(S);
		auto d = Clock::now();

		t_naive += elapsed_ms(a, b);
		t_kmp += elapsed_ms(b, c);
		t_aho += elapsed_ms(c, d);
	}

	t_naive /= runs; t_kmp /= runs; t_aho /= runs;

	cout << "[BENCH: " << words.size() << " palavras | " << S.size() << " caracteres | média de "
	     << runs << " execuções]\n";
	cout << "  Ingênua       (" << words.size() << " passadas): " << t_naive << " ms\n";
	cout << "  KMP           (" << words.size() << " passadas): " << t_kmp << " ms\n";
	cout << "  Aho-Corasick  (1 passada):  " << t_aho << " ms\n";

	bool same = true;

	for (ull i = 0; i < words.size(); i++) {

		if (r_naive[i] != r_kmp[i] || r_naive[i] != r_aho[i]) {

			same = false;
			cout << "  DIVERGÊNCIA em \"" << words[i] << "\": ingênua " << r_naive[i].size()
			     << ", KMP " << r_kmp[i].size() << ", Aho-Corasick " << r_aho[i].size() << "\n";
		}
	}

	if (same) cout << "  Os três algoritmos acharam exatamente as mesmas ocorrências.\n";

	return 0;
}


int run_cloud(const vector<string> &files, ull top, const string &out_path) {

	if (files.empty()) { usage(); return 1; }

	vector<string> texts(files.size());

	for (ull i = 0; i < files.size(); i++) {

		if (!read_file(files[i], texts[i])) {
			cerr << "ERRO: Arquivo não encontrado: " << files[i] << "\n";
			return 1;
		}
	}

	const double width = 1200, height = 800;

	auto start = Clock::now();

	CloudStats stats;
	vector<HashEntry> ranked = rank_words(texts, stats);
	vector<PlacedWord> placed = layout_cloud(ranked, top, width, height);
	bool ok = write_svg(placed, width, height, out_path);

	auto end = Clock::now();

	if (!ok) {
		cerr << "ERRO: não foi possível escrever " << out_path << "\n";
		return 1;
	}

	cout << "[RUNTIME: " << elapsed_ms(start, end) << " ms | " << stats.words_read << " palavras lidas | "
	     << stats.distinct << " palavras distintas (sem stopwords)]\n";

	cout << "Palavras que mais aparecem:\n";

	for (ull i = 0; i < ranked.size() && i < 20; i++) {

		cout << "  " << (i + 1) << ". " << ranked[i].key << " (" << ranked[i].value << ")\n";
	}

	cout << "Nuvem com " << placed.size() << " palavras salva em " << out_path << "\n";

	return 0;
}


/*
	Os textos estão em UTF-8. No Linux os argumentos já chegam assim, mas no
	Windows chegam na página de código local ("Virgília" não casaria). Aqui
	relemos a linha de comando em UTF-16 e convertemos para UTF-8.
*/
vector<string> utf8_args(int argc, char *argv[]) {

	vector<string> res(argv, argv + argc);

#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);

	int n = 0;
	LPWSTR *wargv = CommandLineToArgvW(GetCommandLineW(), &n);

	if (wargv != NULL && n == argc) {

		for (int i = 0; i < n; i++) {

			int len = WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, NULL, 0, NULL, NULL);
			string s(len > 0 ? len - 1 : 0, '\0');

			if (len > 1) WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, &s[0], len, NULL, NULL);

			res[i] = s;
		}
	}

	if (wargv != NULL) LocalFree(wargv);
#endif

	return res;
}


int main(int argc, char *argv[]) {

	vector<string> argv_utf8 = utf8_args(argc, argv);

	if (argc < 2) {

		// Modo interativo: KMP com padrão e texto digitados.
		string W, S;

		cout << "Digite o padrão: ";
		getline(cin, W);

		cout << "Digite o texto-fonte: ";
		getline(cin, S);

		vector<ull> res = kmp_search(S, W);

		cout << "Padrão \"" << W << "\" encontrado " << res.size() << " vezes.\n";
		print_positions(res);

		return 0;
	}

	const vector<string> &av = argv_utf8;
	string mode = av[1];

	vector<string> args, files;
	int runs = 10;
	ull top = 100;
	string out_path = "nuvem.svg";

	for (int i = 2; i < argc; i++) {

		if (av[i] == "-f" && i + 1 < argc) files.push_back(strip_quotes(av[++i]));
		else if (av[i] == "-r" && i + 1 < argc) runs = atoi(av[++i].c_str());
		else if (av[i] == "-n" && i + 1 < argc) top = atoi(av[++i].c_str());
		else if (av[i] == "-o" && i + 1 < argc) out_path = strip_quotes(av[++i]);
		else args.push_back(strip_quotes(av[i]));
	}

	if (runs < 1) runs = 1;

	if (mode == "kmp" || mode == "naive") return run_single(mode, args, files);
	if (mode == "aho") return run_aho(args, files);
	if (mode == "bench") return run_bench(args, files, runs);

	if (mode == "cloud") {

		// Na nuvem, argumentos soltos também são arquivos (um conjunto de textos).
		for (const string &a : args) files.push_back(a);
		return run_cloud(files, top, out_path);
	}

	usage();
	return 1;
}
