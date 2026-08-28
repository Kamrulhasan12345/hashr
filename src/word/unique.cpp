#include <bits/stdc++.h>
#include <generators.h>

using namespace std;

vector<string> WordGenerator::generate_unique_words(int count, int length) {
  unordered_set<string> seen;
  vector<string> words;
  words.reserve(count);

  while ((int)words.size() < count) {
    string word = generate_word(length);
    if (seen.insert(word).second)
      words.push_back(word);
  }

  return words;
}
