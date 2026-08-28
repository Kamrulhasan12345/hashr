#include <bits/stdc++.h>
#include <hashes.h>

using namespace std;

const uint64_t DJB2_SEED = 5381ULL;

uint64_t djb2_hash(const string &key) {
  uint64_t hash = DJB2_SEED;

  for (unsigned char c : key) {
    hash = hash * 33 + c;
  }

  return hash;
}
