#pragma once
#include <vector>

#include "utils.hpp"

using namespace std;

/*
	Merge sort próprio, genérico (template + função de comparação).
	O(n log n) até no pior caso, e estável: no merge, só pegamos da metade
	direita quando ela vem estritamente antes da esquerda.

	less(a, b) deve devolver true quando a vem antes de b.
*/

template <typename T, typename Compare>
void merge_sort_rec(vector<T> &v, vector<T> &buf, ull lo, ull hi, Compare less) {

	if (hi - lo < 2) return;

	ull mid = lo + (hi - lo) / 2;

	merge_sort_rec(v, buf, lo, mid, less);
	merge_sort_rec(v, buf, mid, hi, less);

	ull l = lo, r = mid, k = lo;

	while (l < mid && r < hi) {

		if (less(v[r], v[l])) buf[k++] = v[r++];
		else buf[k++] = v[l++];
	}

	while (l < mid) buf[k++] = v[l++];
	while (r < hi) buf[k++] = v[r++];

	for (ull i = lo; i < hi; i++) v[i] = buf[i];
}

template <typename T, typename Compare>
void merge_sort(vector<T> &v, Compare less) {

	vector<T> buf(v.size());
	merge_sort_rec(v, buf, 0, v.size(), less);
}
