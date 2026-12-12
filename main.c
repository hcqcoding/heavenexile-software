#include<stdio.h>
#include"pridef.h"
#include<windows.h>

LRESULT CALLBACK WindowProc(
	HWND hwnd,
	UINT uMsg,
	WPARAM wParam,
	LPARAM lParam
);

// GUI入口
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "MyWindowClass";

    // -------------------- 第一步：注册窗口类 --------------------
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WindowProc;                 // 绑定窗口过程函数
    wc.hInstance = hInstance;                  // 当前程序实例句柄
    wc.lpszClassName = CLASS_NAME;                 // 窗口类名
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);// 默认鼠标光标
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 默认背景色

    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "窗口类注册失败!", "错误", MB_ICONERROR);
        return 0;
    }

    // -------------------- 第二步：创建窗口 --------------------
    HWND hwnd = CreateWindowEx(
        0,                              // 扩展样式
        CLASS_NAME,                     // 注册的类名
        "我的第一个 Win32 GUI",          // 窗口标题
        WS_OVERLAPPEDWINDOW,            // 窗口样式（带标题栏、边框等）
        CW_USEDEFAULT, CW_USEDEFAULT,   // 初始 X, Y 坐标
        800, 600,                       // 宽度和高度
        NULL,                           // 父窗口句柄
        NULL,                           // 菜单句柄
        hInstance,                      // 程序实例句柄
        NULL                            // 附加创建参数
    );

    if (hwnd == NULL) {
        MessageBox(NULL, "窗口创建失败!", "错误", MB_ICONERROR);
        return 0;
    }

    // -------------------- 第三步：显示和更新窗口 --------------------
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // -------------------- 第四步：消息循环 --------------------
    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);  // 转换虚拟键消息为字符消息
        DispatchMessage(&msg);   // 将消息分发给 WindowProc
    }

    return (int)msg.wParam;
}

// 3. 窗口过程实现：处理所有发送到该窗口的消息
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_PAINT: { // 窗口需要重绘时触发
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps); // 获取设备上下文（画布）

        // 在窗口内绘制文本
        TextOut(hdc, 100, 100, "Hello, Win32 API!", 17);

        EndPaint(hwnd, &ps); // 结束绘制
        return 0;
    }
    case WM_DESTROY: { // 用户点击关闭按钮时触发
        PostQuitMessage(0); // 投递 WM_QUIT 消息，使 GetMessage 返回 0，退出循环
        return 0;
    }
    }
    // 将未处理的消息交给系统默认处理
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
