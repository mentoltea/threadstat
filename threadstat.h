// #define THREADSTAT_IMPL to include implementation

#ifndef THREADSTAT_H
#define THREADSTAT_H

#include <thread>
#include <map>
#include <atomic>
#include <iostream>


template <class StatClass>
concept Displayable = requires(StatClass stat) {
    stat.display();
};
// display() should write stats inj several lines and end with EOL

template <Displayable StatClass, int lines>
class ThreadStat {
public:

    void registerThread(const StatClass& stat);

    void update(const StatClass& stat);

private:
    void display(const StatClass& stat, size_t uid);

    void move_line_up(int n);
    void move_line_down(int n);
    void clear_line();
    
    size_t g_uid = 0;
    std::atomic_flag ownership = ATOMIC_FLAG_INIT;
    std::map< std::thread::id, size_t > tid2uid;
};

#endif // THREADSTAT_H

#ifdef THREADSTAT_IMPL

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::registerThread(const StatClass& stat) {
    while (ownership.test_and_set(std::memory_order_acquire)) {
    }

    tid2uid[ std::this_thread::get_id() ] = g_uid++;
    stat.display();
    std::cout << std::flush;

    ownership.clear(std::memory_order_release);
}

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::update(const StatClass& stat) {
    size_t uid = tid2uid [ std::this_thread::get_id() ];
    display(stat, uid);
}

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::display(const StatClass& stat, size_t uid) {
    while (ownership.test_and_set(std::memory_order_acquire)) {
    }

    int lines_up = (g_uid - uid)*lines;

    if (lines_up) {
        move_line_up(lines_up - lines);
        for (int i=0; i<lines; i++) {
            move_line_up(1);
            clear_line();               
            std::cout << std::flush;
        }
    }
    
    stat.display();
    std::cout << std::flush;
    
    if (lines_up) {
        move_line_down(lines_up);
        std::cout << std::flush;
    }

    ownership.clear(std::memory_order_release);
}

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::move_line_up(int n) {
    if (n==0) return;
    std::cout << "\x1b[" << n << "F";
}

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::move_line_down(int n) {
    if (n==0) return;
    std::cout << "\x1b[" << n << "E";
}

template <Displayable StatClass, int lines>
void ThreadStat<StatClass, lines>::clear_line() {
    std::cout << "\x1b[2K";
}

#endif //THREADSTAT_IMPL
