// [成员 B 编写] 业务层实现：登录/成绩/排名/统计/导入导出
// 组员 A（原 综合实训.cpp）的功能已并入本文件，标注 【组员A】
#include "Manager.h"

Manager::Manager() {}

// ---------------- 时间 ----------------
string Manager::nowText() const
{
    time_t t = time(nullptr);
    tm lt{};
    localtime_s(&lt, &t);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &lt);
    return string(buf);
}

// ---------------- 日志 ----------------
// ===== 【组员A】原 addLog()：取当前时间 + 当前账号，写进日志文件和内存 =====
void Manager::writeLog(const string& content)
{
    Log l;
    l.user = m_current ? m_current->id() : "未登录";
    l.time = nowText();
    l.content = content;
    m_logs.push_back(l);
    Storage::appendLog(LOG_FILE, l);      // 写文件失败会抛 FileException
}

// ---------------- 装载 ----------------
// ===== 【组员A】原 loadUser/loadSub/loadScore/loadLog：从 4 个 txt 读数据 =====
// 读取部分已由 Storage 统一实现，这里负责调用和补默认数据
void Manager::loadAll()
{
    m_users = Storage::loadUsers(USER_FILE);
    m_subjects = Storage::loadSubjects(SUB_FILE);
    m_scores = Storage::loadScores(SCORE_FILE);
    m_logs = Storage::loadLogs(LOG_FILE);

    // 第一次运行没有任何账号时，自动建一个管理员，方便测试
    if (m_users.empty())
    {
        m_users.push_back(make_shared<Admin>("admin", "123456", "超级管理员", true));
        Storage::saveUsers(USER_FILE, m_users);
    }
    if (m_subjects.empty())
    {
        m_subjects = { {"c01", "高等数学", 4.0},
                       {"c02", "大学英语", 3.0},
                       {"c03", "程序设计", 4.0} };
        Storage::saveSubjects(SUB_FILE, m_subjects);
    }
}

void Manager::saveUsers() const    { Storage::saveUsers(USER_FILE, m_users); }
void Manager::saveSubjects() const { Storage::saveSubjects(SUB_FILE, m_subjects); }
void Manager::saveScores() const   { Storage::saveScores(SCORE_FILE, m_scores); }

// ---------------- 登录 ----------------
// ===== 【组员A】原 login()：依次判断账号不存在 / 被禁用 / 密码错误 =====
// 原代码用 cout 提示 + system("pause")；这里改成记日志 + 抛异常，
// 提示交给界面层统一显示
UserPtr Manager::login(const string& id, const string& pwd)
{
    UserPtr u = findUser(id);
    if (!u)
    {
        writeLog("登录失败：账号" + id + "不存在");          // 【组员A】原登录失败日志
        throw AuthException("账号不存在：" + id);
    }
    if (!u->enabled())
    {
        writeLog("登录失败：账号" + id + "已禁用");          // 【组员A】原登录失败日志
        throw AuthException("账号已被禁用，请联系管理员");
    }
    if (!u->checkPwd(pwd))
    {
        writeLog("登录失败：账号" + id + "密码错误");        // 【组员A】原登录失败日志
        throw AuthException("密码错误");
    }

    m_current = u;
    writeLog("登录成功");
    return u;
}

void Manager::logout()
{
    if (m_current)
        writeLog("退出登录");
    m_current.reset();
}

// ---------------- 用户 ----------------
UserPtr Manager::findUser(const string& id) const
{
    const UserPtr* p = findFirst(m_users, [&](const UserPtr& u) { return u->id() == id; });
    return p ? *p : nullptr;
}

vector<UserPtr> Manager::searchUsers(const string& keyword) const
{
    // 学号或姓名里包含关键字就算命中
    return filterBy(m_users, [&](const UserPtr& u) {
        return u->id().find(keyword) != string::npos ||
               u->name().find(keyword) != string::npos;
    });
}

// ===== 【组员A】原 adminUserManage() 的 4 个操作 =====
// 原代码直接改全局 userList 再 saveUser()；现在改的是 Manager 的 m_users，
// 改完立刻 saveUsers()，内存和 user.txt 保持一致（不用重启就生效）
void Manager::addUser(const string& id, const string& pwd, const string& name, Role role)
{
    if (id.empty()) throw InputException("账号不能为空");
    if (pwd.empty()) throw InputException("密码不能为空");
    if (findUser(id)) throw InputException("账号已存在：" + id);
    m_users.push_back(makeUser(role, id, pwd, name, true));
    saveUsers();
    writeLog("新增账号：" + id);
}

void Manager::removeUser(const string& id)
{
    if (m_current && m_current->id() == id)
        throw InputException("不能删除当前登录的账号");

    size_t before = m_users.size();
    m_users.erase(remove_if(m_users.begin(), m_users.end(),
        [&](const UserPtr& u) { return u->id() == id; }), m_users.end());
    if (m_users.size() == before)
        throw NotFoundException("账号不存在：" + id);

    saveUsers();
    writeLog("删除账号：" + id);
}

void Manager::toggleUser(const string& id)
{
    UserPtr u = findUser(id);
    if (!u) throw NotFoundException("账号不存在：" + id);
    u->setEnabled(!u->enabled());
    saveUsers();
    writeLog(string(u->enabled() ? "启用账号：" : "禁用账号：") + id);
}

void Manager::resetPassword(const string& id, const string& newPwd)
{
    UserPtr u = findUser(id);
    if (!u) throw NotFoundException("账号不存在：" + id);
    u->setPwd(newPwd);
    saveUsers();
    writeLog("重置账号密码：" + id);
}

// ---------------- 科目 ----------------
const Subject* Manager::findSubject(const string& id) const
{
    return findFirst(m_subjects, [&](const Subject& s) { return s.id == id; });
}

// ===== 【组员A】原 adminAllManage() 里的“修改科目”操作 =====
void Manager::updateSubject(const string& id, const string& newName, double newCredit)
{
    if (newCredit <= 0)
        throw InputException("学分必须大于 0");
    for (auto& s : m_subjects)
    {
        if (s.id == id)
        {
            s.name = newName;
            s.credit = newCredit;
            saveSubjects();
            writeLog("修改科目 " + id);
            return;
        }
    }
    throw NotFoundException("科目不存在：" + id);
}

// ===== 【组员A】原 adminAllManage() 里的“新增科目” =====
void Manager::addSubject(const Subject& s)
{
    if (findSubject(s.id))
        throw InputException("科目编号已存在：" + s.id);
    if (s.credit <= 0)
        throw InputException("学分必须大于 0");
    m_subjects.push_back(s);
    saveSubjects();
    writeLog("新增科目 " + s.id + " " + s.name);
}

void Manager::removeSubject(const string& id)
{
    if (!findSubject(id))
        throw NotFoundException("科目不存在：" + id);

    m_subjects.erase(remove_if(m_subjects.begin(), m_subjects.end(),
        [&](const Subject& s) { return s.id == id; }), m_subjects.end());

    // 同时清掉这门课的成绩
    m_scores.erase(remove_if(m_scores.begin(), m_scores.end(),
        [&](const Score& s) { return s.subId() == id; }), m_scores.end());

    saveSubjects();
    saveScores();
    writeLog("删除科目 " + id);
}

// ---------------- 成绩 ----------------
vector<Score> Manager::scoresOf(const string& stuId) const
{
    return filterBy(m_scores, [&](const Score& s) { return s.stuId() == stuId; });
}

double Manager::totalOf(const string& stuId) const
{
    auto list = scoresOf(stuId);
    return sumOf(list, [](const Score& s) { return s.value(); });
}

double Manager::averageOf(const string& stuId) const
{
    auto list = scoresOf(stuId);
    if (list.empty()) return 0;
    return totalOf(stuId) / list.size();
}

// 绩点：90+ = 4.0，往下每 5 分降 0.5 左右，60~ 为 1.0，不及格 0
static double scoreToPoint(double v)
{
    if (v >= 90) return 4.0;
    if (v >= 85) return 3.7;
    if (v >= 82) return 3.3;
    if (v >= 78) return 3.0;
    if (v >= 75) return 2.7;
    if (v >= 72) return 2.3;
    if (v >= 68) return 2.0;
    if (v >= 64) return 1.5;
    if (v >= 60) return 1.0;
    return 0.0;
}

// 学分加权 GPA = Σ(绩点 × 学分) / Σ学分
double Manager::gpaOf(const string& stuId) const
{
    double pointSum = 0, creditSum = 0;
    for (const auto& s : scoresOf(stuId))
    {
        const Subject* sub = findSubject(s.subId());
        if (!sub) continue;
        pointSum += scoreToPoint(s.value()) * sub->credit;
        creditSum += sub->credit;
    }
    return creditSum > 0 ? pointSum / creditSum : 0;
}

// ===== 【组员A】原 teaEditScore()：成绩 0~100 校验、已有就改、没有就新增、写盘 =====
// 原代码用全局 scoreList 遍历；这里改为 m_scores，并把“找不到学生/科目”也一并校验
void Manager::setScore(const string& stuId, const string& subId, double value)
{
    // 实验九：非法成绩直接抛异常，调用方决定怎么提示
    if (value < 0 || value > 100)
        throw InputException("成绩必须在 0~100 之间");

    UserPtr stu = findUser(stuId);
    if (!stu || stu->role() != Role::Student)
        throw NotFoundException("学生不存在：" + stuId);
    if (!findSubject(subId))
        throw NotFoundException("科目不存在：" + subId);

    for (auto& s : m_scores)
    {
        if (s.stuId() == stuId && s.subId() == subId)
        {
            s.setValue(value);              // 已有成绩 -> 改
            saveScores();
            writeLog("修改成绩 " + stuId + "/" + subId + " -> " + to_string(value));
            return;
        }
    }
    m_scores.push_back(Score(stuId, subId, value));   // 没有 -> 新增
    saveScores();
    writeLog("录入成绩 " + stuId + "/" + subId + " -> " + to_string(value));
}

void Manager::removeScore(const string& stuId, const string& subId)
{
    size_t before = m_scores.size();
    m_scores.erase(remove_if(m_scores.begin(), m_scores.end(),
        [&](const Score& s) { return s.stuId() == stuId && s.subId() == subId; }),
        m_scores.end());

    if (m_scores.size() == before)
        throw NotFoundException("没有找到这条成绩记录");

    saveScores();
    writeLog("删除成绩 " + stuId + "/" + subId);
}

void Manager::addBonus(const string& stuId, const string& subId, double delta)
{
    for (auto& s : m_scores)
    {
        if (s.stuId() == stuId && s.subId() == subId)
        {
            s += delta;                    // 调用重载的 operator+=
            saveScores();
            writeLog("平时分加分 " + stuId + "/" + subId + " +" + to_string(delta));
            return;
        }
    }
    throw NotFoundException("没有找到这条成绩记录");
}

// ---------------- 排名 ----------------
vector<pair<string, double>> Manager::totalRank() const
{
    // 先把每个学生的总分算出来，再用 sortedBy 模板排
    vector<pair<string, double>> rank;
    for (const auto& u : m_users)
    {
        if (u->role() != Role::Student) continue;
        rank.push_back({ u->id(), totalOf(u->id()) });
    }
    return sortedBy(rank, [](const pair<string, double>& p) { return p.second; }, true);
}

vector<pair<string, double>> Manager::subjectRank(const string& subId) const
{
    vector<pair<string, double>> rank;
    auto list = filterBy(m_scores, [&](const Score& s) { return s.subId() == subId; });
    for (const auto& s : list)
        rank.push_back({ s.stuId(), s.value() });
    return sortedBy(rank, [](const pair<string, double>& p) { return p.second; }, true);
}

int Manager::rankOf(const string& stuId) const
{
    auto rank = totalRank();
    for (size_t i = 0; i < rank.size(); i++)
        if (rank[i].first == stuId) return (int)i + 1;
    return 0;
}

// ---------------- 统计 ----------------
vector<Manager::SubjectStat> Manager::classStats() const
{
    vector<SubjectStat> result;
    for (const auto& sub : m_subjects)
    {
        auto list = filterBy(m_scores, [&](const Score& s) { return s.subId() == sub.id; });
        if (list.empty()) continue;

        SubjectStat st;
        st.subId = sub.id;
        st.subName = sub.name;
        st.count = (int)list.size();
        st.avg = sumOf(list, [](const Score& s) { return s.value(); }) / st.count;

        st.mx = list[0].value();
        st.mn = list[0].value();
        for (const auto& s : list)
        {
            st.mx = max(st.mx, s.value());
            st.mn = min(st.mn, s.value());
            if (s.value() >= 60) st.pass++; else st.fail++;
        }
        st.passRate = 100.0 * st.pass / st.count;
        result.push_back(st);
    }
    return result;
}

// ---------------- 导入 / 导出 ----------------
// ===== 【组员A】原 batchIO() 的“从 import_score.txt 批量导入成绩”=====
// 原代码：逐行读 学号 科目 分数，0~100 的写进 scoreList，最后 saveScore()
// 这里保留同样的逐行读取思路，但复用 setScore() 的校验，并记录被跳过的行
int Manager::importScores(const string& file, vector<string>& errors)
{
    ifstream fin(file);
    if (!fin.is_open())
        throw FileException("找不到导入文件：" + file);

    string line;
    int okCount = 0, lineNo = 0;
    while (getline(fin, line))
    {
        lineNo++;
        if (line.empty()) continue;

        stringstream ss(line);
        string stuId, subId;
        double v = 0;
        if (!(ss >> stuId >> subId >> v))
        {
            errors.push_back("第 " + to_string(lineNo) + " 行格式错误，已跳过");
            continue;
        }
        try
        {
            setScore(stuId, subId, v);      // 复用同一套校验
            okCount++;
        }
        catch (const AppException& e)
        {
            errors.push_back("第 " + to_string(lineNo) + " 行：" + e.what());
        }
    }
    writeLog("批量导入成绩，成功 " + to_string(okCount) + " 条");
    return okCount;
}

// ===== 【组员A】原 batchIO() 的“导出 score_report.txt”=====
// 原格式：学号 科目编号 科目名称 分数（制表符分隔），现在多加了“姓名”一列
void Manager::exportAllReport(const string& file) const
{
    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    fout << "学号\t姓名\t科目编号\t科目名称\t成绩\n";
    for (const auto& s : m_scores)
    {
        UserPtr u = findUser(s.stuId());
        const Subject* sub = findSubject(s.subId());
        fout << s.stuId() << "\t" << (u ? u->name() : "-") << "\t"
             << s.subId() << "\t" << (sub ? sub->name : "-") << "\t"
             << s << "\n";
    }
}

void Manager::exportStudentReport(const string& stuId, const string& file) const
{
    UserPtr u = findUser(stuId);
    if (!u)
        throw NotFoundException("学生不存在：" + stuId);

    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    fout << "学生成绩单\n学号：" << stuId << "\n姓名：" << u->name() << "\n\n";
    fout << "科目编号\t科目名称\t学分\t成绩\n";

    double creditSum = 0, pointSum = 0;
    for (const auto& s : scoresOf(stuId))
    {
        const Subject* sub = findSubject(s.subId());
        fout << s.subId() << "\t" << (sub ? sub->name : "-") << "\t"
             << (sub ? sub->credit : 0) << "\t" << s << "\n";
        if (sub) creditSum += sub->credit;
    }
    fout << "\n总分：" << totalOf(stuId)
         << "  平均分：" << fixed << setprecision(2) << averageOf(stuId)
         << "  GPA：" << gpaOf(stuId)
         << "  班级排名：" << rankOf(stuId) << "\n";
}

void Manager::exportRankReport(const string& file) const
{
    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    fout << "名次\t学号\t姓名\t总分\n";
    auto rank = totalRank();
    for (size_t i = 0; i < rank.size(); i++)
    {
        UserPtr u = findUser(rank[i].first);
        fout << i + 1 << "\t" << rank[i].first << "\t"
             << (u ? u->name() : "-") << "\t" << fixed << setprecision(1)
             << rank[i].second << "\n";
    }
}

// ---------------- 日志 ----------------
void Manager::clearLogs()
{
    m_logs.clear();
    ofstream fout(LOG_FILE, ios::trunc);
    fout.close();
    writeLog("清空日志");
}
