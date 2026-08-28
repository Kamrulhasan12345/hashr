#ifndef CONFIG_H
#define CONFIG_H

namespace Config {
inline int INITIAL_SIZE = 13;
inline double UPPER_LOAD_FACTOR = 0.5;
inline double LOWER_LOAD_FACTOR = 0.25;
inline int C1 = 3, C2 = 5;

// report parameters
inline int NUM_WORDS = 10000;
inline int WORD_LENGTH = 10;
inline int NUM_SEARCHES = 1000;
} // namespace Config

#endif // !CONFIG_H
