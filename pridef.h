#include<windows.h>
#include<stdio.h>

// 获取最高线程运行优先级
DWORD WINAPI high_priority_thread(LPVOID lpParam) {
	return 0;
}

// 线程提升
int estthr() {
	// 获取最高线程运行优先级
	HANDLE hThread;
	DWORD threadId;
	// 创建线程
	hThread = CreateThread(NULL, 0, high_priority_thread, NULL, 0, &threadId);
	if (hThread == NULL) {
		printf("线程创建失败\n");
		return 1;
	}
	// 设置线程优先级为最高
	if (!SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST)) {
		printf("设置线程优先级失败\n");
		return 1;
	}
	// 等待线程结束
	WaitForSingleObject(hThread, INFINITE);
	CloseHandle(hThread);

	return 0;
}
