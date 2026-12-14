// [成员 B 编写] 业务层 + 通用函数模板（实验七）
// 组员 A 的原始功能已合并进本类：凡是从他代码搬过来的逻辑，都用
//   // ===== 【组员A】... =====
// 注释标出（原文件为 综合实训.cpp）
#pragma once
#include "Model.h"
#include "Storage.h"

// =====================================================================
// 实验七：模板
// 下面这几个函数模板是通用的：传什么容器元素、什么取键函数都能用。
// 排序 / 过滤 / 查找 / 求和 全系统共用这一套，不用每个功能写一遍循环。
// =====================================================================

// 按 key(item) 排序；desc = true 表示从大到小
template <typename T, typename Key>
vector<T> sortedBy(const vector<T>& items, Key key, bool desc = false)
{
    vector<T> v = items;
    sort(v.begin(), v.end(), [&](const T& a, const T& b) {
        return desc ? key(b) < key(a) : key(a) < key(b);
    });
    return v;
}

// 按条件筛选，返回满足条件的元素
template <typename T, typename Pred>
vector<T> filterBy(const vector<T>& items, Pred pred)
{
    vector<T> v;
    for (const auto& it : items)
        if (pred(it)) v.push_back(it);
    return v;
}

// 找第一个满足条件的元素，找不到返回 nullptr
template <typename T, typename Pred>
const T* findFirst(const vector<T>& items, Pred pred)
{
    for (const auto& it : items)
        if (pred(it)) return &it;
    return nullptr;
}

// 求和（元素是结构体时，用 get 指定要加哪个字段）
template <typename T, typename Getter>
double sumOf(const vector<T>& items, Getter get)
{
    double sum = 0;
    for (const auto& it : items)
        sum += get(it);
    return sum;
}


// =====================================================================
// 业务层：成绩管理系统
// =====================================================================
class Manager
{
public:
    Manager();

    // ---------- 数据装载 / 保存 ----------
    void loadAll();                     // 启动时调用
    void saveUsers() const;
    void saveSubjects() const;
    void saveScores() const;
    void writeLog(const string& content);

    // ---------- 登录 ----------
    UserPtr login(const string& id, const string& pwd);   // 失败抛 AuthException
    void logout();
    UserPtr currentUser() const { return m_current; }
    bool isLogin() const { return m_current != nullptr; }

    // ---------- 用户查询 ----------
    UserPtr findUser(const string& id) const;
    vector<UserPtr> allUsers() const { return m_users; }
    vector<UserPtr> searchUsers(const string& keyword) const;   // 学号/姓名模糊查询

    // ---- 以下 4 个来自组员 A 的原 adminUserManage()（账号增删/禁用/重置密码）----
    void addUser(const string& id, const string& pwd, const string& name, Role role);
    void removeUser(const string& id);
    void toggleUser(const string& id);
    void resetPassword(const string& id, const string& newPwd);

    // ---------- 科目 ----------
    vector<Subject> allSubjects() const { return m_subjects; }
    const Subject* findSubject(const string& id) const;
    void addSubject(const Subject& s);
    void updateSubject(const string& id, const string& newName, double newCredit);  // 来自组员A
    void removeSubject(const string& id);

    // ---------- 成绩 ----------
    vector<Score> scoresOf(const string& stuId) const;
    vector<Score> allScores() const { return m_scores; }   // 成绩分布图用（组员A原逻辑）
    double totalOf(const string& stuId) const;
    double averageOf(const string& stuId) const;
    double gpaOf(const string& stuId) const;            // 学分加权 GPA
    void setScore(const string& stuId, const string& subId, double value);
    void removeScore(const string& stuId, const string& subId);
    void addBonus(const string& stuId, const string& subId, double delta);  // 用 Score::operator+=

    // ---------- 排名 ----------
    vector<pair<string, double>> totalRank() const;                 // 学号 + 总分
    vector<pair<string, double>> subjectRank(const string& subId) const;
    int rankOf(const string& stuId) const;                          // 总分排名，查不到返回 0

    // ---------- 统计 ----------
    struct SubjectStat
    {
        string subId;
        string subName;
        int count = 0;
        double avg = 0, mx = 0, mn = 0;
        int pass = 0, fail = 0;
        double passRate = 0;
    };
    vector<SubjectStat> classStats() const;

    // ---------- 导入导出 ----------
    int importScores(const string& file, vector<string>& errors);   // 返回成功条数
    void exportAllReport(const string& file) const;
    void exportStudentReport(const string& stuId, const string& file) const;
    void exportRankReport(const string& file) const;

    // ---------- 日志 ----------
    vector<Log> logs() const { return m_logs; }
    void clearLogs();

    string nowText() const;

private:
    vector<UserPtr>  m_users;
    vector<Subject>  m_subjects;
    vector<Score>    m_scores;
    vector<Log>      m_logs;
    UserPtr          m_current;
};
