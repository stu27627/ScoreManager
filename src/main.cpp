// [成员 B 编写] 主程序入口（实验十 集成）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#include <windows.h>          // 必须先于 <iostream>，否则 byte 会和 std::byte 冲突
#include "Common.h"
#include "Menu.h"

// =====================================================================
// 主程序：只做三件事
//   1. 设置控制台编码（否则中文乱码）
//   2. 装载数据
//   3. 交给 Menu 跑主循环
// 具体业务都在 Manager，界面都在 Menu，这里不写任何功能代码。
// =====================================================================
int main()
{
    // 源码是 UTF-8，控制台也切成 UTF-8，中文才不会乱码
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    try
    {
        Manager mgr;
        mgr.loadAll();          // 读 user.txt / sub.txt / score.txt / log.txt

        Menu menu(mgr);
        menu.run();
    }
    catch (const FileException& e)
    {
        cout << "[文件错误] " << e.what() << endl;
        system("pause");
        return 1;
    }
    catch (const AppException& e)
    {
        cout << "[程序错误] " << e.what() << endl;
        system("pause");
        return 1;
    }
    catch (const exception& e)
    {
        cout << "[未知错误] " << e.what() << endl;
        system("pause");
        return 1;
    }
    return 0;
}
