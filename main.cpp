#include <iostream>

#include "kmp.hpp"

using namespace std;


int main(int argc, char *argv[]) {


	string W, S;

	cin >> W;

	cin >> S;

	vector<ull> res;

	res = kmp_search(S, W);

	for (int i = 0; i < res.size(); i++) {

		cout << res[i] << " ";

	}

	cout << '\n';

	return 0;
}
