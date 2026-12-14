// [成员 B 编写] 数据类实现（实验六 运算符重载）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#include "Model.h"

// ---------------- User 的静态工具函数 ----------------
string User::tagOf(Role r)
{
    switch (r)
    {
    case Role::Student: return "STU";
    case Role::Teacher: return "TEA";
    default:            return "ADM";
    }
}

Role User::roleOfTag(const string& t)
{
    if (t == "STU") return Role::Student;
    if (t == "TEA") return Role::Teacher;
    return Role::Admin;
}

// 工厂：一句 new 就能造出正确的派生类对象
UserPtr makeUser(Role role, const string& id, const string& pwd,
                 const string& name, bool enabled)
{
    switch (role)
    {
    case Role::Student: return make_shared<Student>(id, pwd, name, enabled);
    case Role::Teacher: return make_shared<Teacher>(id, pwd, name, enabled);
    default:            return make_shared<Admin>(id, pwd, name, enabled);
    }
}

// ---------------- 科目输出 ----------------
ostream& operator<<(ostream& os, const Subject& s)
{
    os << pad(s.id, 8) << pad(s.name, 16)
       << pad(num(s.credit, 0), 6) << "学分";
    return os;
}

// ---------------- Score 的运算符重载 ----------------
Score& Score::operator+=(double delta)
{
    double v = m_value + delta;
    if (v < 0 || v > 100)
        throw InputException("加分后成绩超出 0~100 范围");
    m_value = v;
    return *this;          // 支持 a += 1 这种链式调用
}

// 格式化输出：平时打印成绩都用 it，不用手写一堆 <<
ostream& operator<<(ostream& os, const Score& s)
{
    os << fixed << setprecision(1) << s.value();
    return os;
}

// ---------------- 日志输出 ----------------
ostream& operator<<(ostream& os, const Log& l)
{
    os << l.time << " | " << setw(8) << left << l.user << " | " << l.content;
    return os;
}
