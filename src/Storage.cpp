// [成员 B 编写] 文件读写实现（实验八）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#include "Storage.h"

// 读账号：一行 = 账号 密码 姓名 类型 启用
vector<UserPtr> Storage::loadUsers(const string& file)
{
    vector<UserPtr> list;
    ifstream fin(file);
    if (!fin.is_open())
        return list;                    // 第一次运行没有文件，不算错

    string id, pwd, name, tag;
    bool en = true;
    int line = 0;
    while (fin >> id >> pwd >> name >> tag >> en)
    {
        line++;
        if (id.empty() || tag.empty())
            throw FileException(file + " 第 " + to_string(line) + " 行格式错误");
        list.push_back(makeUser(User::roleOfTag(tag), id, pwd, name, en));
    }
    return list;
}

vector<Subject> Storage::loadSubjects(const string& file)
{
    vector<Subject> list;
    ifstream fin(file);
    if (!fin.is_open())
        return list;

    Subject s;
    while (fin >> s.id >> s.name >> s.credit)
        list.push_back(s);
    return list;
}

vector<Score> Storage::loadScores(const string& file)
{
    vector<Score> list;
    ifstream fin(file);
    if (!fin.is_open())
        return list;

    string stuId, subId;
    double v = 0;
    while (fin >> stuId >> subId >> v)
    {
        if (v < 0 || v > 100)
            throw FileException(file + " 中有非法成绩：" + to_string(v));
        list.push_back(Score(stuId, subId, v));
    }
    return list;
}

vector<Log> Storage::loadLogs(const string& file)
{
    vector<Log> list;
    ifstream fin(file);
    if (!fin.is_open())
        return list;

    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;
        stringstream ss(line);
        string u, t, c;
        if (getline(ss, u, '|') && getline(ss, t, '|') && getline(ss, c))
            list.push_back(Log{ u, t, c });
    }
    return list;
}

// ---------------- 保存 ----------------
void Storage::saveUsers(const string& file, const vector<UserPtr>& users)
{
    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    for (const auto& u : users)
        fout << u->id() << " " << u->pwd() << " " << u->name() << " "
             << User::tagOf(u->role()) << " " << (u->enabled() ? 1 : 0) << "\n";
}

void Storage::saveSubjects(const string& file, const vector<Subject>& subs)
{
    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    for (const auto& s : subs)
        fout << s.id << " " << s.name << " " << s.credit << "\n";
}

void Storage::saveScores(const string& file, const vector<Score>& scores)
{
    ofstream fout(file);
    if (!fout.is_open())
        throw FileException("无法写入 " + file);

    for (const auto& s : scores)
        fout << s.stuId() << " " << s.subId() << " " << fixed
             << setprecision(1) << s.value() << "\n";
}

void Storage::appendLog(const string& file, const Log& log)
{
    ofstream fout(file, ios::app);
    if (!fout.is_open())
        throw FileException("无法写入日志文件 " + file);

    fout << log.user << "|" << log.time << "|" << log.content << "\n";
}
