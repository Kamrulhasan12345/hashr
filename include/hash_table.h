#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <bits/stdc++.h>
#include <collision.h>
#include <config.h>
using namespace std;

template <typename K, typename V> class HashTable {
private:
  enum class SlotState { EMPTY, OCCUPIED, DELETED };
  struct HashEntry {
    K key;
    V value;
    SlotState state = SlotState::EMPTY;
  };
  vector<list<pair<K, V>>> chaining_table;
  vector<HashEntry> open_addr_table;

  int current_capacity;
  int num_elements;
  CollisionStrategy strategy;

  int insertions_since_resize = 0;
  int deletions_since_resize = 0;

  long long collisions = 0;
  bool rehashing = false;

  function<uint64_t(const K &)> primaryHash;
  function<uint64_t(const K &)> auxHash;

  bool isPrime(int n) {
    if (n <= 1)
      return false;
    if (n <= 3)
      return true;
    if (n % 2 == 0 || n % 3 == 0)
      return false;
    for (int i = 5; i * i <= n; i += 6) {
      if (n % i == 0 || n % (i + 2) == 0)
        return false;
    }

    return true;
  }

  int nextPrime(int n) {
    while (!isPrime(++n))
      ;
    return n;
  }

  int prevPrime(int n) {
    while (--n > 1) {
      if (isPrime(n))
        return n;
    }
    return Config::INITIAL_SIZE;
  }

  void checkAndResize() {
    double load_factor = static_cast<double>(num_elements) / current_capacity;

    if (load_factor > Config::UPPER_LOAD_FACTOR &&
        insertions_since_resize >= (num_elements / 2)) {
      rehash(nextPrime(current_capacity * 2));
    } else if (load_factor < Config::LOWER_LOAD_FACTOR &&
               current_capacity > Config::INITIAL_SIZE &&
               deletions_since_resize >= (num_elements / 2)) {
      rehash(max(prevPrime(current_capacity / 2), Config::INITIAL_SIZE));
    }
  }

  void rehash(int new_size) {
    current_capacity = new_size;
    insertions_since_resize = 0;
    deletions_since_resize = 0;
    rehashing = true;

    if (strategy == CollisionStrategy::CHAINING) {
      auto old_table = chaining_table;
      chaining_table.clear();
      chaining_table.resize(current_capacity);
      num_elements = 0;
      for (const auto &bucket : old_table) {
        for (const auto &pair : bucket) {
          _insert(pair.first, pair.second);
        }
      }
    } else {
      auto old_table = open_addr_table;
      open_addr_table.clear();
      open_addr_table.resize(current_capacity);
      num_elements = 0;
      for (const auto &entry : old_table) {
        if (entry.state == SlotState::OCCUPIED) {
          _insert(entry.key, entry.value);
        }
      }
    }

    rehashing = false;
  }

  bool _insert(const K &key, const V &value) {
    uint64_t h1 = primaryHash(key);

    if (strategy == CollisionStrategy::CHAINING) {
      int idx = h1 % current_capacity;
      for (auto &pair : chaining_table[idx]) {
        if (pair.first == key)
          return false;
      }
      // every key already sitting in this bucket shares our hash value
      if (!rehashing)
        collisions += chaining_table[idx].size();
      chaining_table[idx].push_back({key, value});
      num_elements++;
      return true;
    } else {
      uint64_t h2 = auxHash(key);
      for (int i = 0; i < current_capacity; ++i) {
        int idx = getProbeIndex(h1, h2, i);
        if (open_addr_table[idx].state == SlotState::OCCUPIED &&
            open_addr_table[idx].key == key) {
          return false; // duplicate
        }
        if (open_addr_table[idx].state != SlotState::OCCUPIED) {
          open_addr_table[idx] = {key, value, SlotState::OCCUPIED};
          num_elements++;
          return true;
        }
        // the slot this key hashed to is taken by a different key
        if (!rehashing)
          collisions++;
      }
    }
    return false;
  }

  int getProbeIndex(uint64_t h1, uint64_t h2, int i) {
    // keep the step non zero so the probe sequence actually walks the table
    uint64_t step = h2 % (current_capacity - 1) + 1;
    if (strategy == CollisionStrategy::DOUBLE_HASHING) {
      return (h1 + (uint64_t)i * step) % current_capacity;
    } else {
      return (h1 + (uint64_t)Config::C1 * i * step +
              (uint64_t)Config::C2 * i * i) %
             current_capacity;
    }
  }

public:
  HashTable(CollisionStrategy strat, function<uint64_t(const K &)> h1,
            function<uint64_t(const K &)> h2)
      : current_capacity(Config::INITIAL_SIZE), num_elements(0),
        strategy(strat), primaryHash(h1), auxHash(h2) {
    if (strategy == CollisionStrategy::CHAINING)
      chaining_table.resize(current_capacity);
    else
      open_addr_table.resize(current_capacity);
  }

  bool insert(const K &key, const V &value) {
    if (_insert(key, value)) {
      insertions_since_resize++;
      checkAndResize();
      return true;
    }
    return false;
  }
  V *search(const K &key, int &explicit_hits) {
    uint64_t h1 = primaryHash(key);
    explicit_hits = 0;

    if (strategy == CollisionStrategy::CHAINING) {
      int idx = h1 % current_capacity;
      for (auto &pair : chaining_table[idx]) {
        explicit_hits++;
        if (pair.first == key)
          return &(pair.second);
      }
      return nullptr;
    } else {
      uint64_t h2 = auxHash(key);
      for (int i = 0; i < current_capacity; ++i) {
        explicit_hits++;
        int idx = getProbeIndex(h1, h2, i);
        if (open_addr_table[idx].state == SlotState::EMPTY)
          return nullptr;
        if (open_addr_table[idx].state == SlotState::OCCUPIED &&
            open_addr_table[idx].key == key) {
          return &(open_addr_table[idx].value);
        }
      }
    }

    return nullptr;
  }
  bool remove(const K &key) {
    uint64_t h1 = primaryHash(key);

    if (strategy == CollisionStrategy::CHAINING) {
      int idx = h1 % current_capacity;
      auto &cell = chaining_table[idx];
      for (auto it = cell.begin(); it != cell.end(); ++it) {
        if (it->first == key) {
          cell.erase(it);
          num_elements--;
          deletions_since_resize++;
          checkAndResize();
          return true;
        }
      }
    } else {
      uint64_t h2 = auxHash(key);
      for (int i = 0; i < current_capacity; ++i) {
        int idx = getProbeIndex(h1, h2, i);
        if (open_addr_table[idx].state == SlotState::EMPTY)
          return false;
        if (open_addr_table[idx].state == SlotState::OCCUPIED &&
            open_addr_table[idx].key == key) {
          open_addr_table[idx].state = SlotState::DELETED; // Soft deletion
          num_elements--;
          deletions_since_resize++;
          checkAndResize();
          return true;
        }
      }
    }

    return false;
  }

  long long collision_count() const { return collisions; }
  int size() const { return num_elements; }
  int capacity() const { return current_capacity; }
};

#endif // !HASH_TABLE_H
