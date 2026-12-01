#pragma once
#include <string>
#include <vector>

#include "utils.hpp"

using namespace std;

/*
	Tabela hash própria: string -> contador.

	- Endereçamento aberto com sondagem linear: colidiu, tenta a próxima posição.
	- Hash FNV-1a, montado sobre o _hash de utils.hpp.
	- Capacidade sempre potência de 2: o índice sai com & em vez de %.
	- Dobra de tamanho quando passa de 70% ocupada.
*/

struct HashEntry {

	string key;
	ull value = 0;
	bool used = false;
};

class HashTable {

	private:

		vector<HashEntry> slots;
		ull count;

		static ull fnv1a(const string &s) {

			ull h = 14695981039346656037ULL;

			for (char c : s) {

				h ^= _hash(c) & 0xFF;
				h *= 1099511628211ULL;
			}

			return h;
		}

		ull find_slot(const string &key) const {

			ull mask = slots.size() - 1;
			ull i = fnv1a(key) & mask;

			while (slots[i].used && slots[i].key != key) i = (i + 1) & mask;

			return i;
		}

		void grow() {

			vector<HashEntry> old;
			old.swap(slots);

			slots.assign(old.size() * 2, HashEntry());
			count = 0;

			for (HashEntry &e : old) {

				if (!e.used) continue;

				ull i = find_slot(e.key);
				slots[i] = e;
				count++;
			}
		}

	public:

		HashTable(ull capacity = 1024) : count(0) {

			ull cap = 16;
			while (cap < capacity) cap <<= 1;

			slots.assign(cap, HashEntry());
		}

		// Soma `amount` ao contador da chave (cria com 0 se não existir).
		void add(const string &key, ull amount = 1) {

			if ((count + 1) * 10 > slots.size() * 7) grow();

			ull i = find_slot(key);

			if (!slots[i].used) {

				slots[i].used = true;
				slots[i].key = key;
				slots[i].value = 0;
				count++;
			}

			slots[i].value += amount;
		}

		bool contains(const string &key) const {

			return slots[find_slot(key)].used;
		}

		ull get(const string &key) const {

			const HashEntry &e = slots[find_slot(key)];
			return e.used ? e.value : 0;
		}

		ull size() const { return count; }

		vector<HashEntry> entries() const {

			vector<HashEntry> res;
			res.reserve(count);

			for (const HashEntry &e : slots) {

				if (e.used) res.emplace_back(e);
			}

			return res;
		}
};
