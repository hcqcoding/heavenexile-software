#pragma once
#include<thread>
#include<Windows.h>
#include<string>
#include<iostream>

using namespace std;

class estthr{
	protected:
		void etwork() {
			cout<<"进程提升中" << endl;
		}
		thread t0;

	protected:
		// 构造函数启用线程
		estthr() {
			t0 = thread([this]() {
				this->etwork();
				});
		}
		// 析构函数线程收尾
		~estthr() {
			if (t0.joinable()) {
				t0.join();
			}
		}
};