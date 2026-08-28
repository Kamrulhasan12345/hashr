#include <bits/stdc++.h>
#include <generators.h>

using namespace std;

string PassRandomGenerator::generate_word(int length) {
  static mt19937 rng(random_device{}());
  vector<string> S = {"ancient", "puzzled", "benefit", "zigzags"};
  uniform_int_distribution<int> pick(0, (int)S.size() - 1);

  return S[pick(rng)];
};
