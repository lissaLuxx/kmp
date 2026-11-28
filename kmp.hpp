#pragma once
#include <iostream>
#include <vector>
#include <string>

#include "utils.hpp"

/*

	To whoever reads this, I'm sorry.

*/

using namespace std;



vector <ull> kmp_search(string S, string input) {

	ull j = 0;
	ull k = 0;
	ull loop_k = 0;

	string W;
	vector<ull> T;
	vector<ull> res;	
	Bitset literals(input.size());


	T.emplace_back(0);

	for (ull i = 0; i < input.size(); i++){

		if (input[i] == '\\'){

			literals.set_bit(j);

			cout << "literal at " << j << endl;
		}
		else {
	
			W.push_back(input[i]);
			j++;

		}

	}

	cout << "[Parsed]" << W << endl;

	ull j_ = 0;
	for (ull i = 1; i < W.size(); i++){

		if (W[j_] != '*' && W[j_] != '.') {

			if (W[j_] == W[i]) j_++;

		}

		else if (W[j_] == '*' || W[j_] == '.') {


			if (!literals.get_bit(j_)) j_++;
			else if (literals.get_bit(j_) && W[j_] == W[i]) j_++;

		}

		else {

			j_ = 0;

		}


		T.emplace_back(j_);

	}

	j = 0;

	while (j < S.size()){

		if (W[k] != '*' && W[k] != '.' && W[k] == S[j]) {

			
			if (k == W.size() - 1) {

				res.emplace_back(j - k);

				k = T[k];	

			}


			else k++;
		}
		else if (W[k] == '*'){

			if (k == S.size() - 1) {

				res.emplace_back(j - k - loop_k);

				k = T[k];

			}

			else if (literals.get_bit(k)) {
			
				if (W[k] == S[j]) k++;

			}

			else if (W[k + 1] == S[j]){

				if (k + 1 == W.size() - 1) {

					res.emplace_back(j - k - loop_k);

					k = T[k];
					loop_k = 0;
				}

			}
			else {

				loop_k++;

			}

		}
		else if (W[k] == '.') {

			if (k == S.size() - 1) {

				res.emplace_back(j - k - loop_k);

				k = T[k];

			}

			else if (literals.get_bit(k)) {
			
				if (W[k] == S[j]) k++;

			}

			else if (W[k + 1] != S[j + 1]){

				k = T[k];

			}

			else k++;

		}

		else {

			k = T[k];

		}

		j++;



	}

	return res;
}



