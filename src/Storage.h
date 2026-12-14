// [成员 B 编写] 文件读写接口（实验八）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#pragma once
#include "Model.h"

// =====================================================================
// 实验八：文件输入输出
// 所有持久化的活都交给 Storage，业务层不碰 ifstream/ofstream。
// 打开失败、数据格式错误一律抛 FileException，由上层统一提示。
// =====================================================================
class Storage
{
public:
    static vector<UserPtr>  loadUsers(const string& file);
    static vector<Subject>  loadSubjects(const string& file);
    static vector<Score>    loadScores(const string& file);
    static vector<Log>      loadLogs(const string& file);

    static void saveUsers(const string& file, const vector<UserPtr>& users);
    static void saveSubjects(const string& file, const vector<Subject>& subs);
    static void saveScores(const string& file, const vector<Score>& scores);
    static void appendLog(const string& file, const Log& log);
};
