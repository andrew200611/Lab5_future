#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <future>
#include <chrono>
#include <syncstream> 

using namespace std;


void run_task(string name, int duration_sec) {
   
    this_thread::sleep_for(chrono::seconds(duration_sec));

    
    osyncstream(cout) << "Task " << name << "(" << duration_sec << "s) completed" << endl;
}


void work() {
    cout << "Project 5 (Variant 21)" << endl;
    auto start_time = chrono::steady_clock::now();

    
    auto f_b2 = async(launch::async, run_task, "B2", 7);

    run_task("A", 7);

   
    auto f_b3 = async(launch::async, run_task, "B3", 1);

    run_task("B1", 1);

    f_b2.get(); 
    f_b3.get(); 

    auto f_c2 = async(launch::async, run_task, "C2", 1);

    run_task("C1", 7);

    f_c2.get();

    run_task("D", 1);

    
    auto end_time = chrono::steady_clock::now();
    auto total = chrono::duration_cast<chrono::seconds>(end_time - start_time).count();

   
    cout << "Total time: " << total << " seconds" << endl;
    cout << "Work is done!" << endl; 
}

int main() {
    
    work();
    return 0;
}