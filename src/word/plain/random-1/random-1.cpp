#include <bits/stdc++.h>
#include <generators.h>

using namespace std;

const char LOWERCASE_ALPHA[] = "abcdefghijklmnopqrstuvwxyz";
const int ALPHA_SIZE = sizeof(LOWERCASE_ALPHA) - 1;

string RandomOneGenerator::generate_word(int length) {
  // one engine for the whole run, so consecutive calls do not repeat
  static mt19937 rng(random_device{}());
  uniform_int_distribution<int> pick(0, ALPHA_SIZE - 1);
  string final = "";

  for (int i = 0; i < length; i++) {
    final += LOWERCASE_ALPHA[pick(rng)];
  }

  return final;
};
