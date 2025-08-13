# ThreadStat - simple console statistics for multithread C++ programs

## Usage
Is is a header-only library. To include implementation define `THREADSTAT_IMPL` before including.

Your statistics should be representable by struct (class) with a method `display()` that prints that statistic to stdout.

ThreadStat template takes as **parameters** *your class* and *number of lines (EOLs) it prints*.

To use statistics in a thread you need to:
1. Create a new statistics object of your class.
2. Register it in the ThreadStat object via calling to `registerThread`.
3. Whenever you want to update statistics of the thread call to `update` method of ThreadStat object.

Example of usage can be found in [example.cpp](./example.cpp).

<video controls src="example.mp4" title="example.mp4"></video>

## Internals
ThreadStat uses ANSI escape sequences to move cursor and edit lines, so it will work only with ANSI-compatible consoles (Most likely, you're using compatible one, unless you're using MS DOS).

To ensure thread safety and syncronous write to console, it uses `std::atomic_flag` and instantly flushes the stream after writing. Sequencially, it can block execution of the thread for short time if it tries to update statistics when another thread is already started updating, although most likely this overhead will be neglagably small.

## Authors
*Agoev T* - [github](https://github.com/mentoltea) | [telegram](https://t.me/lacus_lacrimalis) : @lacus_lacrimalis