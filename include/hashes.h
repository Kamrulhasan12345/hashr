#ifndef HASHES_H
#define HASHES_H

#include <bits/stdc++.h>
using namespace std;

// Hash1: djb2, Dan Bernstein's classic string hash.
uint64_t djb2_hash(const string &key);

// Hash2: FNV-1a, a well established non cryptographic string hash.
uint64_t fnv1a_hash(const string &key);

// Auxiliary hash used by the open addressing probe sequences.
uint64_t aux_hash(const string &key);

#endif // !HASHES_H
