#include <bits/stdc++.h>
#include <collision.h>
#include <config.h>
#include <generators.h>
#include <hash_table.h>
#include <hashes.h>

using namespace std;

struct Result {
  long long collisions;
  double average_hits;
};

Result run_trial(CollisionStrategy strategy,
                 function<uint64_t(const string &)> primary,
                 const vector<string> &words, const vector<string> &queries) {
  HashTable<string, int> table(strategy, primary, aux_hash);

  for (int i = 0; i < (int)words.size(); ++i) {
    table.insert(words[i], i + 1); // value is the generation order
  }

  long long total_hits = 0;
  for (const auto &word : queries) {
    int hits = 0;
    table.search(word, hits);
    total_hits += hits;
  }

  return {table.collision_count(),
          (double)total_hits / (double)queries.size()};
}

// Reports how many of the keys the hash function maps to a distinct value; the
// specification asks for at least 60%.
double unique_hash_ratio(function<uint64_t(const string &)> hash,
                         const vector<string> &words) {
  unordered_set<uint64_t> values;
  for (const auto &word : words)
    values.insert(hash(word));

  return (double)values.size() / (double)words.size() * 100.0;
}

void print_row(const char *label, const Result &h1, const Result &h2) {
  printf("| %-16s | %10lld | %13.4f | %10lld | %13.4f |\n", label, h1.collisions,
         h1.average_hits, h2.collisions, h2.average_hits);
}

int main() {
  RandomOneGenerator generator;
  vector<string> words =
      generator.generate_unique_words(Config::NUM_WORDS, Config::WORD_LENGTH);

  // pick the words to search for out of the same dataset
  mt19937 rng(random_device{}());
  vector<string> queries = words;
  shuffle(queries.begin(), queries.end(), rng);
  queries.resize(Config::NUM_SEARCHES);

  printf("Generated %d unique words of length %d\n\n", (int)words.size(),
         Config::WORD_LENGTH);
  printf("Unique hash values -- Hash1 (djb2): %.2f%%, Hash2 (FNV-1a): "
         "%.2f%%\n\n",
         unique_hash_ratio(djb2_hash, words),
         unique_hash_ratio(fnv1a_hash, words));

  printf("|                  |            Hash1           |            Hash2  "
         "         |\n");
  printf("|                  | Collisions |  Average Hits | Collisions |  "
         "Average Hits |\n");
  printf("|------------------|------------|---------------|------------|------"
         "---------|\n");

  const CollisionStrategy strategies[] = {CollisionStrategy::CHAINING,
                                          CollisionStrategy::DOUBLE_HASHING,
                                          CollisionStrategy::CUSTOM_PROBING};

  for (CollisionStrategy strategy : strategies) {
    Result with_hash1 = run_trial(strategy, djb2_hash, words, queries);
    Result with_hash2 = run_trial(strategy, fnv1a_hash, words, queries);
    print_row(strategy_name(strategy), with_hash1, with_hash2);
  }

  return 0;
}
