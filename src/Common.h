// [成员 B 编写] 公共头：基础 include 与中文对齐工具
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#pragma once
// 公共头文件：所有模块都要用到的基础头
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <ctime>
#include <stdexcept>

using namespace std;

// 数据文件（都放在程序当前目录）
const string USER_FILE = "user.txt";
const string SUB_FILE = "sub.txt";
const string SCORE_FILE = "score.txt";
const string LOG_FILE = "log.txt";
const string IMPORT_FILE = "import_score.txt";

// ---------------- 中英文混排对齐 ----------------
// UTF-8 里一个汉字占 3 个字节，但显示占 2 个字符宽，
// 直接用 setw 会算错列宽，所以自己算“显示宽度”。
inline int utf8CharLen(unsigned char c)
{
    if (c < 0x80) return 1;
    if ((c >> 5) == 0x6) return 2;
    if ((c >> 4) == 0xE) return 3;
    return 4;
}

inline int dispWidth(const string& s)
{
    int w = 0;
    for (size_t i = 0; i < s.size();)
    {
        int len = utf8CharLen((unsigned char)s[i]);
        w += (len == 3) ? 2 : 1;        // 汉字/全角符号按 2 列算
        i += len;
    }
    return w;
}

// 右侧补空格，让这一格正好占 width 列
inline string pad(const string& s, int width)
{
    int w = dispWidth(s);
    return w >= width ? s : s + string(width - w, ' ');
}

// 数字转字符串，固定小数位
inline string num(double v, int prec = 1)
{
    ostringstream os;
    os << fixed << setprecision(prec) << v;
    return os.str();
}
