// [成员 B 编写] 数据类：User 继承体系 / Score 运算符重载（实验三~六）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#pragma once
#include "Common.h"
#include "Exception.h"

// =====================================================================
// 实验三 / 四 / 五：类封装 + 继承 + 多态
// User 是抽象基类，Student / Teacher / Admin 是三个派生类，
// 权限用虚函数表达，菜单里只调虚函数，不写一串 if。
// =====================================================================

enum class Role
{
    Student = 0,
    Teacher = 1,
    Admin = 2
};

class User
{
public:
    User() = default;
    User(string id, string pwd, string name, bool enabled = true)
        : m_id(std::move(id)), m_pwd(std::move(pwd)),
          m_name(std::move(name)), m_enabled(enabled) {}
    virtual ~User() = default;

    const string& id() const { return m_id; }
    const string& name() const { return m_name; }
    const string& pwd() const { return m_pwd; }
    bool enabled() const { return m_enabled; }

    void setPwd(const string& p) { m_pwd = p; }
    void setName(const string& n) { m_name = n; }
    void setEnabled(bool e) { m_enabled = e; }
    bool checkPwd(const string& p) const { return m_pwd == p; }

    // ---- 纯虚函数：每个子类必须给出自己的身份 ----
    virtual Role role() const = 0;
    virtual string roleName() const = 0;

    // ---- 虚函数：权限，默认全 false，子类按需覆盖 ----
    virtual bool canEditScore() const { return false; }
    virtual bool canManageUser() const { return false; }
    virtual bool canManageSubject() const { return false; }
    virtual bool canViewLog() const { return false; }

    static string tagOf(Role r);            // 存文件用的 STU / TEA / ADM
    static Role roleOfTag(const string& t); // 从文件读回来

private:
    string m_id;
    string m_pwd;
    string m_name;
    bool m_enabled = true;
};

using UserPtr = shared_ptr<User>;

// 学生：只读。能看自己的成绩，不能改任何数据
class Student : public User
{
public:
    Student() = default;
    Student(string id, string pwd, string name, bool en = true)
        : User(std::move(id), std::move(pwd), std::move(name), en) {}

    Role role() const override { return Role::Student; }
    string roleName() const override { return "学生"; }
};

// 教师：能改成绩、看班级统计，但管不了账号
class Teacher : public User
{
public:
    Teacher() = default;
    Teacher(string id, string pwd, string name, bool en = true)
        : User(std::move(id), std::move(pwd), std::move(name), en) {}

    Role role() const override { return Role::Teacher; }
    string roleName() const override { return "教师"; }
    bool canEditScore() const override { return true; }
};

// 超级管理员：权限最高
class Admin : public User
{
public:
    Admin() = default;
    Admin(string id, string pwd, string name, bool en = true)
        : User(std::move(id), std::move(pwd), std::move(name), en) {}

    Role role() const override { return Role::Admin; }
    string roleName() const override { return "超级管理员"; }
    bool canEditScore() const override { return true; }
    bool canManageUser() const override { return true; }
    bool canManageSubject() const override { return true; }
    bool canViewLog() const override { return true; }
};

// 工厂函数：按 Role 造出对应的对象
UserPtr makeUser(Role role, const string& id, const string& pwd,
                 const string& name, bool enabled = true);


// =====================================================================
// 科目
// =====================================================================
struct Subject
{
    string id;
    string name;
    double credit = 0;
};

ostream& operator<<(ostream& os, const Subject& s);


// =====================================================================
// 实验六：运算符重载 —— 成绩类
// 比较运算符用于排序，<< 用于格式化输出，+= 用于加分（带范围检查）
// =====================================================================
class Score
{
public:
    Score() = default;
    Score(string stuId, string subId, double value = 0)
        : m_stuId(std::move(stuId)), m_subId(std::move(subId)), m_value(value) {}

    const string& stuId() const { return m_stuId; }
    const string& subId() const { return m_subId; }
    double value() const { return m_value; }
    void setValue(double v) { m_value = v; }

    // 同一个人、同一门课 -> 相等（用于查找已有成绩）
    bool operator==(const Score& o) const
    {
        return m_stuId == o.m_stuId && m_subId == o.m_subId;
    }
    // 比分数大小（用于排序）
    bool operator<(const Score& o) const { return m_value < o.m_value; }
    bool operator>(const Score& o) const { return m_value > o.m_value; }

    // 平时分加分：加完必须在 0~100 之间，否则抛异常
    Score& operator+=(double delta);

    friend ostream& operator<<(ostream& os, const Score& s);

private:
    string m_stuId;
    string m_subId;
    double m_value = 0;
};


// =====================================================================
// 操作日志
// =====================================================================
struct Log
{
    string user;
    string time;
    string content;
};

ostream& operator<<(ostream& os, const Log& l);
