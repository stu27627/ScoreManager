// [成员 B 编写] 界面层实现：三类用户菜单
// 组员 A（原 综合实训.cpp）的界面/菜单逻辑已并入本文件，标注 【组员A】
#include "Menu.h"

// ================= 输入辅助 =================
string Menu::askLine(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
        throw InputException("输入流意外结束");
    return line;
}

int Menu::askInt(const string& prompt)
{
    while (true)
    {
        string s = askLine(prompt);
        try
        {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos != s.size()) throw invalid_argument("多余字符");
            return v;
        }
        catch (...)
        {
            cout << "  输入无效，请输入整数。\n";
        }
    }
}

double Menu::askDouble(const string& prompt)
{
    while (true)
    {
        string s = askLine(prompt);
        try
        {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos != s.size()) throw invalid_argument("多余字符");
            return v;
        }
        catch (...)
        {
            cout << "  输入无效，请输入数字。\n";
        }
    }
}

void Menu::pause()
{
    cout << "\n按回车键继续...";
    string tmp;
    getline(cin, tmp);
}

void Menu::title(const string& text)
{
    cout << "\n========== " << text << " ==========\n";
}

// ================= 主循环 =================
void Menu::run()
{
    while (true)
    {
        if (!m_mgr.isLogin())
        {
            loginScreen();
            if (m_mgr.isLogin())
                afterLogin();
        }
        else
        {
            afterLogin();
        }
    }
}

// ===== 【组员A】原 login() 的登录流程：清屏、显示标题、读账号密码再比对 =====
// 合并后：登录界面由 Menu 统一提供，账号比对/禁用检查/失败日志已搬到 Manager::login()
void Menu::loginScreen()
{
    cout << "\n============================================\n";
    cout << "        学生成绩管理系统  V2.0\n";
    cout << "============================================\n";
    cout << " 1 登录    0 退出程序\n";
    int sel = askInt("请选择：");
    if (sel == 0)
        exit(0);
    if (sel != 1)
        return;

    string id = askLine("账号：");
    string pwd = askLine("密码：");
    try
    {
        UserPtr u = m_mgr.login(id, pwd);
        cout << "\n登录成功！欢迎您：" << u->name() << "（" << u->roleName() << "）\n";
        pause();
    }
    catch (const AppException& e)
    {
        cout << "\n[登录失败] " << e.what() << "\n";
        pause();
    }
}

// ===== 【组员A】原 menu() 按用户类型显示不同菜单 =====
// 他的 menu() 里用 if (currentUser.type == ...) 判断；
// 这里改成三类菜单，由 afterLogin() 按虚函数 role() 分流
void Menu::afterLogin()
{
    switch (m_mgr.currentUser()->role())
    {
    case Role::Student: studentMenu(); break;
    case Role::Teacher: teacherMenu(); break;
    default:            adminMenu();   break;
    }
}

// ================= 学生 =================
void Menu::studentMenu()
{
    title("学生菜单");
    cout << " 1 查看我的成绩（总分/平均分/GPA/排名）\n";
    cout << " 2 查看个人信息\n";
    cout << " 3 导出我的成绩单\n";
    cout << " 4 修改密码\n";
    cout << " 0 退出登录\n";

    int sel = askInt("请选择：");
    try
    {
        switch (sel)
        {
        case 1: showMyScore(); break;
        case 2: showMyInfo(); break;
        case 3:
        {
            string file = m_mgr.currentUser()->id() + "_成绩单.txt";
            m_mgr.exportStudentReport(m_mgr.currentUser()->id(), file);
            cout << "已导出：" << file << "\n";
            m_mgr.writeLog("学生导出个人成绩单");
            pause();
            break;
        }
        case 4: changePwd(); break;
        case 0: m_mgr.logout(); break;
        default: break;
        }
    }
    catch (const AppException& e)
    {
        cout << "[错误] " << e.what() << "\n";
        pause();
    }
}

void Menu::showMyInfo()
{
    UserPtr u = m_mgr.currentUser();
    title("个人信息");
    cout << "学号：" << u->id() << "\n";
    cout << "姓名：" << u->name() << "\n";
    cout << "身份：" << u->roleName() << "\n";
    cout << "状态：" << (u->enabled() ? "正常" : "禁用") << "\n";
    pause();
}

// ===== 【组员A】原 stuQueryScore()：列出本人各科成绩，并算总分、平均分 =====
// 原代码用 setw 打印、自己累加 total；这里改成交给 Manager::scoresOf/totalOf/averageOf
// 多了 GPA、排名，表格用 pad() 对齐中文
void Menu::showMyScore()
{
    UserPtr u = m_mgr.currentUser();
    title("我的成绩");

    auto list = m_mgr.scoresOf(u->id());
    if (list.empty())
    {
        cout << "暂无成绩记录。\n";
        pause();
        return;
    }

    cout << pad("科目编号", 10) << pad("科目名称", 16)
         << pad("学分", 8) << pad("成绩", 8) << "\n";
    cout << string(44, '-') << "\n";

    // 用模板 sortedBy 按成绩从高到低显示
    for (const auto& s : sortedBy(list, [](const Score& x) { return x.value(); }, true))
    {
        const Subject* sub = m_mgr.findSubject(s.subId());
        cout << pad(s.subId(), 10)
             << pad(sub ? sub->name : "-", 16)
             << pad(num(sub ? sub->credit : 0, 0), 8)
             << pad(num(s.value()), 8) << "\n";
    }

    cout << string(44, '-') << "\n";
    cout << fixed << setprecision(1);
    cout << "总分：" << m_mgr.totalOf(u->id())
         << "　平均分：" << m_mgr.averageOf(u->id()) << "\n";
    cout << setprecision(2);
    cout << "GPA：" << m_mgr.gpaOf(u->id())
         << "　班级排名：" << m_mgr.rankOf(u->id()) << "\n";
    m_mgr.writeLog("学生查看个人成绩");
    pause();
}

// ================= 教师 / 管理员共用 =================
// ===== 【组员A】原 teaEditScore() 的录入界面：问学号、科目、分数 =====
// 原代码自己判 0~100 并 system("pause")；现在校验在 Manager::setScore()，失败抛异常
void Menu::editScore()
{
    title("成绩录入 / 修改");
    string stuId = askLine("学生学号：");
    string subId = askLine("科目编号：");
    double v = askDouble("成绩(0~100)：");
    m_mgr.setScore(stuId, subId, v);
    cout << "保存成功！\n";
    pause();
}

void Menu::addBonus()
{
    title("平时分加分");
    string stuId = askLine("学生学号：");
    string subId = askLine("科目编号：");
    double d = askDouble("加分（可填负数表示扣分）：");
    m_mgr.addBonus(stuId, subId, d);
    cout << "加分完成！\n";
    pause();
}

void Menu::searchStudent()
{
    title("学生查询");
    string kw = askLine("输入学号或姓名关键字：");
    auto list = m_mgr.searchUsers(kw);
    if (list.empty())
    {
        cout << "没有找到匹配的学生。\n";
        pause();
        return;
    }

    cout << pad("学号", 10) << pad("姓名", 12)
         << pad("总分", 8) << pad("排名", 8) << "\n";
    cout << string(38, '-') << "\n";
    for (const auto& u : list)
    {
        if (u->role() != Role::Student) continue;
        cout << pad(u->id(), 10) << pad(u->name(), 12)
             << pad(num(m_mgr.totalOf(u->id())), 8)
             << pad(to_string(m_mgr.rankOf(u->id())), 8) << "\n";
    }
    m_mgr.writeLog("查询学生：" + kw);
    pause();
}

void Menu::showRank()
{
    title("班级总分排名");
    auto rank = m_mgr.totalRank();
    if (rank.empty())
    {
        cout << "暂无成绩数据。\n";
        pause();
        return;
    }

    cout << pad("名次", 6) << pad("学号", 10)
         << pad("姓名", 12) << pad("总分", 8) << "\n";
    cout << string(36, '-') << "\n";
    for (size_t i = 0; i < rank.size(); i++)
    {
        UserPtr u = m_mgr.findUser(rank[i].first);
        cout << pad(to_string(i + 1), 6)
             << pad(rank[i].first, 10)
             << pad(u ? u->name() : "-", 12)
             << pad(num(rank[i].second), 8) << "\n";
    }
    m_mgr.writeLog("查看班级排名");
    pause();
}

void Menu::showStats()
{
    title("班级成绩统计");
    auto stats = m_mgr.classStats();
    if (stats.empty())
    {
        cout << "暂无成绩数据。\n";
        pause();
        return;
    }

    cout << pad("科目", 10) << pad("名称", 16) << pad("人数", 8)
         << pad("平均", 8) << pad("最高", 8) << pad("最低", 8)
         << pad("及格率", 10) << "\n";
    cout << string(70, '-') << "\n";
    for (const auto& s : stats)
    {
        cout << pad(s.subId, 10) << pad(s.subName, 16)
             << pad(to_string(s.count), 8)
             << pad(num(s.avg), 8)
             << pad(num(s.mx), 8) << pad(num(s.mn), 8)
             << pad(num(s.passRate) + "%", 10) << "\n";
    }
    m_mgr.writeLog("查看班级统计");
    pause();
}

// ===== 【组员A】原 showScoreChart()：统计 90~100/80~89/70~79/60~69/0~59 五段 =====
// 每一条成绩在对应分数段画一个 ■，后面括号里写人数
void Menu::showChart()
{
    title("成绩分布图（字符柱状）");
    int a90 = 0, a80 = 0, a70 = 0, a60 = 0, a0 = 0;
    for (const auto& s : m_mgr.allScores())       // 原代码遍历 scoreList，这里遍历 m_scores
    {
        double v = s.value();
        if (v >= 90) a90++;
        else if (v >= 80) a80++;
        else if (v >= 70) a70++;
        else if (v >= 60) a60++;
        else a0++;
    }
    auto bar = [](int n) { string s; for (int i = 0; i < n; i++) s += "■"; return s; };
    cout << "90~100 :" << bar(a90) << " (" << a90 << ")\n";
    cout << "80~89  :" << bar(a80) << " (" << a80 << ")\n";
    cout << "70~79  :" << bar(a70) << " (" << a70 << ")\n";
    cout << "60~69  :" << bar(a60) << " (" << a60 << ")\n";
    cout << "0~59   :" << bar(a0) << " (" << a0 << ")\n";
    m_mgr.writeLog("查看成绩分布图");
    pause();
}

// ===== 【组员A】原 batchIO() 的菜单：导出成绩报表 / 从 import_score.txt 导入 =====
// 导出和导入的实现都在 Manager（importScores / exportAllReport）
void Menu::batchIO()
{
    title("批量导入 / 导出");
    cout << " 1 从 " << IMPORT_FILE << " 批量导入成绩\n";
    cout << " 2 导出总成绩报表 score_report.txt\n";
    cout << " 3 导出排名报表 rank_report.txt\n";
    cout << " 0 返回\n";
    int sel = askInt("请选择：");
    if (sel == 1)
    {
        vector<string> errors;
        int ok = m_mgr.importScores(IMPORT_FILE, errors);
        cout << "导入完成：成功 " << ok << " 条\n";
        if (!errors.empty())
        {
            cout << "以下记录被跳过：\n";
            for (const auto& e : errors) cout << "  " << e << "\n";
        }
    }
    else if (sel == 2)
    {
        m_mgr.exportAllReport("score_report.txt");
        cout << "已导出 score_report.txt\n";
    }
    else if (sel == 3)
    {
        m_mgr.exportRankReport("rank_report.txt");
        cout << "已导出 rank_report.txt\n";
    }
    pause();
}

void Menu::exportMenu()
{
    title("导出报表");
    cout << " 1 个人成绩单\n";
    cout << " 2 全班总成绩表\n";
    cout << " 3 班级排名表\n";
    cout << " 0 返回\n";
    int sel = askInt("请选择：");
    if (sel == 1)
    {
        string stuId = askLine("学生学号：");
        string file = stuId + "_成绩单.txt";
        m_mgr.exportStudentReport(stuId, file);
        cout << "已导出：" << file << "\n";
    }
    else if (sel == 2)
    {
        m_mgr.exportAllReport("score_report.txt");
        cout << "已导出 score_report.txt\n";
    }
    else if (sel == 3)
    {
        m_mgr.exportRankReport("rank_report.txt");
        cout << "已导出 rank_report.txt\n";
    }
    pause();
}

// ===== 【组员A】原 changePwd()：先输原密码核对，再输入新密码，保存并记日志 =====
void Menu::changePwd()
{
    title("修改密码");
    string oldP = askLine("原密码：");
    if (!m_mgr.currentUser()->checkPwd(oldP))
    {
        cout << "原密码错误！\n";
        m_mgr.writeLog("修改密码失败：原密码错误");
        pause();
        return;
    }
    string newP = askLine("新密码：");
    if (newP.empty())
    {
        cout << "新密码不能为空！\n";
        pause();
        return;
    }
    m_mgr.currentUser()->setPwd(newP);
    m_mgr.saveUsers();
    m_mgr.writeLog("修改密码成功");
    cout << "密码修改完成！\n";
    pause();
}

// ================= 教师菜单 =================
void Menu::teacherMenu()
{
    title("教师菜单");
    cout << " 1 成绩录入/修改\n";
    cout << " 2 平时分加分\n";
    cout << " 3 学生查询\n";
    cout << " 4 班级排名\n";
    cout << " 5 班级统计\n";
    cout << " 6 导出报表\n";
    cout << " 7 批量导入/导出\n";
    cout << " 8 成绩分布图\n";
    cout << " 9 修改密码\n";
    cout << " 0 退出登录\n";

    int sel = askInt("请选择：");
    try
    {
        switch (sel)
        {
        case 1: editScore(); break;
        case 2: addBonus(); break;
        case 3: searchStudent(); break;
        case 4: showRank(); break;
        case 5: showStats(); break;
        case 6: exportMenu(); break;
        case 7: batchIO(); break;
        case 8: showChart(); break;
        case 9: changePwd(); break;
        case 0: m_mgr.logout(); break;
        default: break;
        }
    }
    catch (const AppException& e)
    {
        cout << "[错误] " << e.what() << "\n";
        m_mgr.writeLog(string("操作失败：") + e.what());
        pause();
    }
}

// ================= 管理员菜单 =================
void Menu::adminMenu()
{
    title("超级管理员菜单");
    cout << " 1 账号管理（新增/删除/禁用/重置密码）\n";
    cout << " 2 科目管理\n";
    cout << " 3 成绩管理（录入/修改/删除/加分）\n";
    cout << " 4 班级排名\n";
    cout << " 5 班级统计\n";
    cout << " 6 操作日志\n";
    cout << " 7 批量导入/导出\n";
    cout << " 8 成绩分布图\n";
    cout << " 9 修改密码\n";
    cout << " 0 退出登录\n";

    int sel = askInt("请选择：");
    try
    {
        switch (sel)
        {
        case 1: userManage(); break;
        case 2: subjectManage(); break;
        case 3:
        {
            title("成绩管理");
            cout << " 1 录入/修改  2 删除  3 加分\n";
            int op = askInt("请选择：");
            if (op == 1) editScore();
            else if (op == 2)
            {
                string stuId = askLine("学生学号：");
                string subId = askLine("科目编号：");
                m_mgr.removeScore(stuId, subId);
                cout << "删除成功！\n";
                pause();
            }
            else if (op == 3) addBonus();
            break;
        }
        case 4: showRank(); break;
        case 5: showStats(); break;
        case 6: showLogs(); break;
        case 7: batchIO(); break;
        case 8: showChart(); break;
        case 9: changePwd(); break;
        case 0: m_mgr.logout(); break;
        default: break;
        }
    }
    catch (const AppException& e)
    {
        cout << "[错误] " << e.what() << "\n";
        m_mgr.writeLog(string("操作失败：") + e.what());
        pause();
    }
}

// ===== 【组员A】原 adminUserManage()：账号 新增/删除/禁用启用/重置密码 =====
// 原代码直接操作全局 userList；现在调用 Manager 的 addUser/removeUser/
// toggleUser/resetPassword，操作会同时更新内存和 user.txt（不用重启就生效）
void Menu::userManage()
{
    title("账号管理");
    cout << " 1 新增账号\n 2 删除账号\n 3 禁用/启用\n 4 重置密码\n 5 查看全部账号\n 0 返回\n";
    int op = askInt("请选择：");

    if (op == 1)
    {
        string id = askLine("账号：");
        string pwd = askLine("密码：");
        string name = askLine("姓名：");
        string tag = askLine("类型(STU/TEA/ADM)：");
        if (tag != "STU" && tag != "TEA" && tag != "ADM")
            throw InputException("类型只能是 STU / TEA / ADM");

        m_mgr.addUser(id, pwd, name, User::roleOfTag(tag));
        cout << "新增成功！\n";
    }
    else if (op == 2)
    {
        string id = askLine("待删除账号：");
        m_mgr.removeUser(id);
        cout << "删除成功！\n";
    }
    else if (op == 3)
    {
        string id = askLine("账号：");
        m_mgr.toggleUser(id);
        cout << "当前状态：" << (m_mgr.findUser(id)->enabled() ? "启用" : "禁用") << "\n";
    }
    else if (op == 4)
    {
        string id = askLine("账号：");
        string p = askLine("新密码：");
        m_mgr.resetPassword(id, p);
        cout << "重置成功！\n";
    }
    else if (op == 5)
    {
        cout << pad("账号", 10) << pad("姓名", 12)
             << pad("身份", 10) << pad("状态", 8) << "\n";
        cout << string(40, '-') << "\n";
        for (const auto& u : m_mgr.allUsers())
            cout << pad(u->id(), 10) << pad(u->name(), 12)
                 << pad(u->roleName(), 10)
                 << pad(u->enabled() ? "启用" : "禁用", 8) << "\n";
    }
    pause();
}

// ===== 【组员A】原 adminAllManage()：科目增/改/删/查 =====
// 原代码还有“2 成绩”分支，合并后单独的“成绩管理”在管理员菜单第 3 项
void Menu::subjectManage()
{
    title("科目管理");
    cout << " 1 查看科目  2 新增科目  3 删除科目  4 修改科目  0 返回\n";
    int op = askInt("请选择：");

    if (op == 1)
    {
        cout << pad("编号", 8) << pad("名称", 16) << "学分\n";
        cout << string(30, '-') << "\n";
        for (const auto& s : m_mgr.allSubjects())
            cout << s << "\n";
    }
    else if (op == 2)
    {
        Subject s;
        s.id = askLine("科目编号：");
        s.name = askLine("科目名称：");
        s.credit = askDouble("学分：");
        m_mgr.addSubject(s);
        cout << "新增成功！\n";
    }
    else if (op == 3)
    {
        string id = askLine("待删除科目编号：");
        m_mgr.removeSubject(id);
        cout << "删除成功！（该科目的成绩也一并清除）\n";
    }
    else if (op == 4)                       // 【组员A】原 adminAllManage 的修改科目
    {
        string id = askLine("待修改科目编号：");
        const Subject* s = m_mgr.findSubject(id);
        if (!s) throw NotFoundException("科目不存在：" + id);
        cout << "原名称：" << s->name << "  原学分：" << s->credit << "\n";
        string name = askLine("新名称：");
        double credit = askDouble("新学分：");
        m_mgr.updateSubject(id, name, credit);
        cout << "修改成功！\n";
    }
    pause();
}

// ===== 【组员A】原 showLog()：管理员查看全部操作日志 =====
// 原代码逐条打印 logList；合并后多了“清空日志”的选项
void Menu::showLogs()
{
    title("操作日志");
    auto logs = m_mgr.logs();
    if (logs.empty())
        cout << "暂无日志。\n";
    else
        for (const auto& l : logs)
            cout << l << "\n";

    cout << "\n1 清空日志  0 返回：";
    if (askInt("") == 1)
    {
        m_mgr.clearLogs();
        cout << "日志已清空。\n";
    }
    pause();
}
