#include <bits/stdc++.h>
#include <hashes.h>

using namespace std;

const uint64_t FNV_OFFSET_BASIS = 1469598103934665603ULL;
const uint64_t FNV_PRIME = 1099511628211ULL;

uint64_t fnv1a_hash(const string &key) {
  uint64_t hash = FNV_OFFSET_BASIS;

  for (unsigned char c : key) {
    hash ^= c;
    hash *= FNV_PRIME;
  }

  return hash;
}

// A deliberately simple polynomial hash, kept independent of Hash1 and Hash2 so
// the probe step does not correlate with the slot the key landed on.
uint64_t aux_hash(const string &key) {
  uint64_t hash = 0;

  for (unsigned char c : key) {
    hash = hash * 31 + c;
  }

  return hash;
}
