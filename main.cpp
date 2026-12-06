#include <iostream>
#include <chrono>
#include <cstdlib>
#include <mutex>
#include <thread>
#include <vector>
#include <windows.h>
namespace {
	constexpr const int kNumThreads = 5;
	constexpr const int kProcLength = 20;
	constexpr const char kProgressChar = '|';
	constexpr const int kStartPrintPoint = 18;
	std::mutex mtx;

	void SetCursor(int x, int y) {
		HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
		COORD coord;
		coord.X = static_cast<SHORT>(x);
		coord.Y = static_cast<SHORT>(y);
		SetConsoleCursorPosition(handle, coord);
	}
	
	void Calculate(int num_of_thread) {
		auto start = std::chrono::steady_clock::now();
		int row = num_of_thread + 1;
		{
			std::lock_guard<std::mutex> lock(mtx);
			SetCursor(0, row);
			std::thread::id id = std::this_thread::get_id();
			std::cout << num_of_thread << "\t" << id << "\t";
		}
		
		for (int i = 0; i < kProcLength; ++i) {
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
			{
				std::lock_guard<std::mutex> lock(mtx);
				SetCursor(kStartPrintPoint + i, row);
				std::cout << kProgressChar;
			}
		}
		std::lock_guard<std::mutex> lock(mtx);
		SetCursor(kStartPrintPoint + kProcLength + 2, row);
		auto end = std::chrono::steady_clock::now();
		std::chrono::duration<double> time = end - start;
		std::cout << time.count() << "s";
	}

	void PrintHeader() {
		system("cls");
		std::cout << "# \t  id \t Progress Bar \t Time \n";
	}

}



int main() {
	PrintHeader();
	
	std::vector<std::thread> threads;
	for (int i = 0; i < kNumThreads; ++i) {
		threads.emplace_back(Calculate, i);
	}
	for (auto& thread : threads) {
		thread.join();
	}
	SetCursor(0, kNumThreads + 2);
	
	return 0;
}
