// [成员 B 编写] 界面层接口
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#pragma once
#include "Manager.h"

// =====================================================================
// 界面层：所有 cin / cout 都集中在这里，业务层只管数据。
// 三类用户的菜单由多态决定（User::role()），不同身份看到不同功能。
// =====================================================================
class Menu
{
public:
    explicit Menu(Manager& mgr) : m_mgr(mgr) {}
    void run();                              // 程序主循环

private:
    void loginScreen();
    void afterLogin();                       // 登录后的分流
    void studentMenu();
    void teacherMenu();
    void adminMenu();

    void changePwd();
    void showMyScore();
    void showMyInfo();
    void editScore();
    void addBonus();
    void searchStudent();
    void showRank();
    void showStats();
    void showChart();
    void batchIO();
    void exportMenu();
    void userManage();
    void subjectManage();
    void showLogs();

    // ---- 输入辅助：所有输入都走这里，统一做校验（实验九）----
    int askInt(const string& prompt);
    double askDouble(const string& prompt);
    string askLine(const string& prompt);
    void pause();
    void title(const string& text);

    Manager& m_mgr;
};
