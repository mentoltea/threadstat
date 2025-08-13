#define THREADSTAT_IMPL
#include "threadstat.h"
#include <list>
#include <format>
#include <chrono>

struct Stat {
    int thread_id;
    int done;
    int of;

    void display() const {
        std::cout
        << std::format("THREAD [{0}] : {1}/{2}", thread_id, done, of)
        << std::endl
        << "\tTHIS IS THREAD " << thread_id  
        << std::endl;
    }
};

// second template argument - number of lines (EOLs) display() produces
using MyStat = ThreadStat<Stat, 2>;

void t_func(MyStat &MS, int thread_id, int from, int to) {
    Stat stat = {
        .thread_id = thread_id,
        .done = 0,
        .of = (to-from)
    };
    MS.registerThread(stat);

    for (int i=from; i<to; i++) {
        if ( (i-from)%10==0 ) {
            stat.done = (i-from);
            MS.update(stat);
        }
        std::this_thread::sleep_for( std::chrono::milliseconds(50) );
    }
    stat.done = stat.of;
    MS.update(stat);
}

int main() {
    int thread_count = 3;

    MyStat thread_statistics;

    std::list< std::thread > threads;
    for (int t=0; t<thread_count; t++) {
        threads.push_back (
            std::thread(
                t_func,
                std::ref(thread_statistics),
                t,
                0,
                100 + t*20
            )
        );
        std::this_thread::sleep_for( std::chrono::milliseconds(10) );
    }

    for (auto &thread: threads) {
        thread.join();
    }

    return 0;    
}