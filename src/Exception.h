// [成员 B 编写] 异常体系（实验九）
// 组员 A（原 综合实训.cpp）的功能已并入，凡是他那部分均标注 【组员A】
#pragma once
#include "Common.h"

// =====================================================================
// 实验九：异常处理
// 自己写一套异常类，全部继承自 std::runtime_error，
// 这样 main 里只要 catch (const AppException& e) 就能统一处理。
// =====================================================================

class AppException : public runtime_error          // 所有自定义异常的基类
{
public:
    explicit AppException(const string& msg) : runtime_error(msg) {}
};

class FileException : public AppException          // 文件打不开、格式错
{
public:
    explicit FileException(const string& msg) : AppException(msg) {}
};

class InputException : public AppException         // 用户输入不合法
{
public:
    explicit InputException(const string& msg) : AppException(msg) {}
};

class AuthException : public AppException          // 登录失败、越权
{
public:
    explicit AuthException(const string& msg) : AppException(msg) {}
};

class NotFoundException : public AppException      // 查不到数据
{
public:
    explicit NotFoundException(const string& msg) : AppException(msg) {}
};
