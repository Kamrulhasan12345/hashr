#ifndef GENERATOR_H
#define GENERATOR_H

#include <bits/stdc++.h>
using namespace std;

class WordGenerator {
public:
  virtual string generate_word(int length) = 0;
  virtual ~WordGenerator() = default;

  // Draws until it has `count` distinct words, discarding every duplicate.
  vector<string> generate_unique_words(int count, int length);
};

class PassRandomGenerator : public WordGenerator {
public:
  string generate_word(int length) override;
};

class RandomOneGenerator : public WordGenerator {
public:
  string generate_word(int length) override;
};

#endif // !GENERATOR_H
