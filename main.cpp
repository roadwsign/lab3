#include <iostream>
#include <thread>
#include <latch>
#include <syncstream>
#include <vector>
#include <Windows.h>

using namespace std;

void f(char x, int i) {
	osyncstream(cout) << "З набору " << x << " виконано дію " << i << "." << endl;
}

latch latch_a(4);
latch latch_b(8);
latch latch_c(6);
latch latch_d(6);
latch latch_e(7);
latch latch_f(7);
latch latch_g(6);
latch latch_h(7);
latch latch_i(5);

void worker_1() {
	for (int i = 1; i <= 4; i++) { f('a', i); latch_a.count_down(); }
	for (int i = 1; i <= 6; i++) { f('d', i); latch_d.count_down(); }
	for (int i = 1; i <= 7; i++) { f('h', i); latch_h.count_down(); }
}
void worker_2() {
	for (int i = 1; i <= 4; i++) { f('b', i); latch_b.count_down(); }
	latch_a.wait();
	for (int i = 1; i <= 7; i++) { f('e', i); latch_e.count_down(); }
	latch_g.wait();
	for (int i = 1; i <= 2; i++) { f('j', i); }
	latch_h.wait();
	latch_i.wait();
	for (int i = 1; i <= 4; i++) { f('k', i); }
}
void worker_3() {
	for (int i = 5; i <= 8; i++) { f('b', i); latch_b.count_down(); }
	latch_d.wait();
	for (int i = 1; i <= 6; i++) { f('g', i); latch_g.count_down(); }
	for (int i = 3; i <= 9; i++) { f('j', i); }
}
void worker_4() {
	for (int i = 1; i <= 6; i++) { f('c', i); latch_c.count_down(); }
	latch_b.wait();
	for (int i = 1; i <= 7; i++) { f('f', i); latch_f.count_down(); }
	latch_e.wait();
	for (int i = 1; i <= 5; i++) { f('i', i); latch_i.count_down(); }
}

int main() {
	SetConsoleOutputCP(65001);
	osyncstream(cout) << "Обчислення розпочато." << endl;

	vector <jthread> threads;
	threads.emplace_back(worker_1);
	threads.emplace_back(worker_2);
	threads.emplace_back(worker_3);
	threads.emplace_back(worker_4);

	for (auto& t : threads) {
		t.join();
	}

	osyncstream(cout) << "Обчислення завершено." << endl;
	return 0;
}