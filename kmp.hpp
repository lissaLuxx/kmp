#pragma once
#include <iostream>
#include <vector>
#include <string>

#include "utils.hpp"

/*

   To whoever reads this, I'm sorry.


	  Sorry? You got some courage mister, this is unreadable at best.
	Girl this is an actual eyesore
	  It works I guess? You gotta learn how to code Abe, this is
	absolutely unnaceptable.
	  Correction: it didn't work, let's hope I caught all the edge cases.
	~ An
   */

using namespace std;


bool test_match(string S, string W, Bitset literals, ull j, ull k) {


	//cout << "testing " << W[k] << " and " << S[j] << endl;

	if (!literals.get_bit(k) && (W[k] == '*' || W[k] == '.')) return true;

	if (W[k] == S[j]) return true;

	return false;
}

vector <ull> kmp_search(string S, string input) {

	ull j = 0;
	ull k = 0;
	ull loop_k = 0;

	string W;
	vector<ull> T;
	vector<ull> res;	
	Bitset literals(input.size());

	bool continuity = true;
	ull last_equal = 0;


	T.emplace_back(0);

	for (ull i = 0; i < input.size(); i++){

		if (input[i] == '\\'){

			literals.set_bit(j);

			//cout << "literal at " << j << endl;
		}
		else {

			W.push_back(input[i]);
			j++;

		}

	}

//	cout << "[Parsed]" << W << endl;

	ull j_ = 0;
	for (ull i = 1; i < W.size(); i++){

		if (W[j_] != '*' && W[j_] != '.') {

			if (W[j_] == W[i]) {
				j_++;
				if (continuity) last_equal++;
			}
		}

		else if (W[j_] == '*' || W[j_] == '.') {


			if (!literals.get_bit(j_)) {
				j_++;
				if (continuity) continuity = false;
			}
			else if (literals.get_bit(j_) && W[j_] == W[i]) {
				j_++;
				if (continuity) last_equal++;
			}
		}

		else {

			j_ = 0;

			if (continuity) continuity = false;

		}


		T.emplace_back(j_);

	}

	j = 0;
	k = 0;

	while (j < S.size()){
		

		//cout << W[k] << " vs " << S[j] << endl;

		if (W[k] != '*' && W[k] != '.' && W[k] == S[j]) {


			if (k == W.size() - 1) {

				res.emplace_back(j - k);

				k = T[k];	

			}


			else k++;
		}
		else if (W[k] == '*'){

			if (j == S.size() - 1) {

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

			if (j == S.size() - 1) {

				res.emplace_back(j - k - loop_k);

				k = T[k];

			}

			else if (literals.get_bit(k)) {

				if (W[k] == S[j]) k++;

			}

			//else if (W[k + 1] != S[j + 1]){

			//	k = T[k];

			//}

			else k++;

		}

		else {

			if (k > 0) {

				if (W[k - 1] == '.' && !literals.get_bit(k - 1)) {

					if (test_match(W, S, literals, j - k + last_equal, k)) k--; // zamn

					//cout << "!!\n";

				}

				
				else k = T[k];
			}


		}

		j++;



	}

	return res;
}



