# PClib

<div style="text-align: center;">

[中文](ReadMe.md) | [English](ReadMe-EN.md)

<!-- 快照 blueviolet，正式版 green -->
![lang](https://img.shields.io/badge/标准-C++23-yellow?logo=cplusplus)
![version](https://img.shields.io/badge/版本-1.2.2-green)
[![github](https://img.shields.io/badge/Github-PClib-blue?&logo=github)](https://github.com/PCwqyy/PCLib)
[![gitee](https://img.shields.io/badge/Gitee-PClib-red?logo=gitee&color=%23C71D23)](https://gitee.com/pcwqyy/PClib)

</div>

这是一个个人 C++ 库，功能拉杂，各式各样

## 功能
- *文本图形界面与终端工具*
- 颜色与 ANSI 控制
- 字符串与 Unicode 处理
- 文件与流操作
- Ansi 转义
- JSON 支持
- 容器与算法
- 各式工具类
- *数学支持*
- 异常处理
- （实验性）强弱类型互转
- （Windows）TCP 通信
- （Windows）控制台扩展
- 还有更多...


## 安装
详见[FAQ](./doc/FAQ.md#如何安装)
## 演示
详见[此处](./demo/)
## 联系
邮箱： w123567910@outlook.com  
博客：[www.cnblogs.com/PCwqyy](https://www.cnblogs.com/PCwqyy)
## 许可证
该项目使用 [MIT License](https://opensource.org/licenses/MIT) 。
## FAQ
戳[这里](./doc/FAQ.md)

# PClib 1.2.2 Release
- 链式流视图
- 链式文件流
- Json 对象容器
- Json 序列化器/解析器
- 反射 Json 弱类型与强类型互转 ![lang](https://img.shields.io/badge/实验性-C++26-yellow?logo=cplusplus)

### 正在开发……
~~是的我又改主意了~~
|功能|计划实现版本|子库|
|-|-|-|
|HTTP库（链接curl）|1.2.3|Network|
|重构 TCP 库|1.2.3|Network|
|模块化所有库|1.2.4|-|
|清理老库中过时的类|1.2.4|Container|
|健壮化老东西|1.2.4|Container|
|重构 Command 库参照 Minecraft 源码|1.2.5|Container|
|重构 TUI 库为 DOM 结构|1.3|TUI|

# 更新日志
[历史](./doc/ChangeLogHistory.md)

## 26v1a
- 大幅修改了 [`Exception.hpp`](./src/Exception.hpp)  
现支持流式处理、强制处理、类型继承等功能
## 26v2a
- 拆分 TUI 头文件
- 拆出 [`StrUtils.hpp`](./src/Utility/StrUtils.hpp)  
- 完善 [`Color.hpp`](./src/Container/Color.hpp) 的错误处理机制
- 修改了 [`Exception.hpp`](./src/Exception.hpp)  
现支持类型继承功能支持拥有多个类型同时捕获
### 新 Demo: [Color](./demo/Color/)
- 演示如何使用 `Color` 类
## 26v3a
- 移除了 `Multinclude.hpp`
- 重构了 [`File.hpp`](./src/Utility/File.hpp)
- 完善了常量查询类 [`EnumLookup`](./src/Utility/EnumLookup.hpp)

目前 [`File.hpp`](./src/Utility/File.hpp) 未测试，TUI 因 [`EnumLookup`](./src/Utility/EnumLookup.hpp) 改动二暂时损坏，~~将在下一个快照修复~~
## 26v4a
好吧我要拖一下 TUI 库的修复工作了……
### 重命名 `Unicode.hpp` → `Unicodes.hpp`
- 重构了 [`Unicodes.hpp`](./src/Utility/Unicodes.hpp)：加入了 UTF8、16、32的互相转换与 `std::format` 兼容，并解决了跨平台输出问题
- 准备写 [`Meta.hpp`](./src/Experimental/Meta.hpp)， 将使用C++26反射库
## 26v5a
- **移除了 `VarSet.hpp`, `Sortting.hpp` `IO.hpp` 以及 [`Containers.hpp`](./src/Container/Containers.hpp) 中的不健壮且可被标准库替代的容器**
- **移除了 `Window.hpp`，因为我再也不想和WinAPI打交道了**
- 改动了 `Meta.hpp`
- 新增 [`demo/Demos`](./demo/Demos/) 存放轻量级演示
- [`File.hpp`](./src/Utility/File.hpp) 初步测试完成
- **移除了所有相对位置 `#include`，改为绝对位置寻址**
# 1.2.1
祝贺！终于发 1.2.1 了  
~~高三的第一个大版本~~
## 26v6a
- 引入 [`Json.hpp`](./src/Experimental/Json.hpp)，含反射序列化器，目前已实现序列化部分
## 26v7a
- 修改了 [`Json.hpp`](./src/Experimental/Json.hpp) 中大部分接口名，并加入Json风格化选项
## 26v8a
- 将 `Json.hpp` 重命名为 [`Weak.hpp`](./src/Experimental/Weak.hpp)
- 添加 [`Json.hpp`](./src/Container/Json.hpp)，内有 Json DOM 类 `pc::json::Value`
- ~~预计将 [`Weak.hpp`](./src/Experimental/Weak.hpp) 中的实现改为将任意类型转为 `pc::json::Value` ，并封装为 `Weak` 类对象~~ 已完成
- **为 [`Color`](./src/Container/Color.hpp)、[`strutil::`](./src/Utility/StrUtils.hpp) 添加了 `pc::` 命名空间**
## 26v9a
- **删除了 [`Exception.hpp`](./src/Exception.hpp) 中所有的宏，改为`constexpr` 常量**  
  重命名规则：`pcXPT_XXXX` -> `pc::xpt::XXXX`
- 将 `pc::Exception` 中细节与常量移入 `pc::exception`(alias: `pc::xpt`) 命名空间，但保留原先 `pc::Exception` 与 `pc::Exeptioner` 接口
## 26v10a
- 新增 `pc::json::BasicValue` 类作为 `pc::json::Value` 与 `pc::json::Weak` 的基类
- 将 [`Weak.hpp`](./src/Experimental/Weak.hpp) 中的实现改为将任意类型转为 `pc::json::Weak` 
## 26v11a
- **将 [`EnumLookup.hpp`](./src/Utility/EnumLookup.hpp) 纳入 `pc` 命名空间**
- **重命名了所有 `pc::file::Mode` 中的常量**
- **重写了 [`StrUtils.hpp`](./src/Utility/StrUtils.hpp)**，增加了对 UTF-16&32 的支持
- **重命名了所有 `pc::unicode::UTFxxtoxx` 系列函数**，改为 `UTFtoxx` ，并添加了函数 `Convert<TpFrom,TpTo>`
### 新文件 [`Stream.hpp`](./src/Container/Stream.hpp)
- 包含许多 `std::ios` 衍生类的视图版本，全部将接口包装为链式
- 准备在接下来更改 [`File.hpp`](./src/Utility/File.hpp) 的实现
- ~~[TODO] 还没有注释~~ 已完成
## 26v12a
- 完成 [`Stream.hpp`](./src/Container/Stream.hpp) 的测试工作，补全了注释
## 26v13a
- 重写了 [`Ansi.hpp`](./src/Utility/Ansi.hpp) 中解析的部分
- 修复了 [`Color.hpp`](./src/Container/Color.hpp) 中的错误
### 新文件 [`Parser.hpp`](./src/Utility/Parser.hpp)
- 工具性流式解析器基类，用于被继承
## 26v14a
- 新增 `unicode::Parse(str)`，用于解析带 `\uXXXX` 的字符串
### 新文件 [`TestLib.hpp`](./src/TestLib.hpp)
- PCLib 测试库！  
~~话说是不是早该有了~~
- 以宏的形式提供测试相关功能如计时、错误处理、结果对比等
## 26v15a
- Json 解析器  
接口：`BasicValue::FromJson(str)`
- 更改了 Json 值在持有元组或字典时的接口
## 26v15b
- 更改了部分 demo 适应新接口，使其正确工作
## 26v16a
- 完成弱转强（`pc::json::ToXXX` 系列）
- 完成 `Json` 与 `Weak` 的压力测试
- 重命名 Json 解析器接口 `BasicValue::FromJson(str)` → `Decode(str)`  
新增 Json 序列化器接口 `Encode(val)`
## 26v17a
- 完成`File`重构
# 1.2.2
2026最后一天，我们发布！1.2.2！  
以下是新功能：链式流视图、文件流，Json 容器与序列化器/解析器，反射 Json 弱类型与强类型互转
<!--记得改徽章的版本！-->