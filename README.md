# 赛迹 · 运动员成绩管理系统

2026 年秋季《高级语言程序设计》课程设计｜M3 完整实现阶段

赛迹用于登记和查询体育比赛成绩。同一名运动员可以有多条不同项目、不同日期的成绩。系统把每条成绩保存为单链表中的一个节点，支持文件导入、录入、查询、修改、删除、排序、去重、条数统计和导出。

## 运行已打包的 M3 版本

在 Windows 64 位系统上完整解压 M3。保留两个程序目录各自的 `bin` 文件夹。使用已打包的程序无需安装 Python 或编译器。

| 入口 | 对应文件 |
| --- | --- |
| 图形界面 | `AI生成配套图形化界面/启动成绩系统.bat` |
| 控制台菜单 | `人工编写核心代码/启动控制台版.bat` |
| 完整报告 | `课程设计报告.pdf`，第 13–18 页为测试记录，第 19–20 页为调试问题，第 23–24 页为分工、贡献及 AI 说明 |

程序启动时默认加载 100 条成绩。不同窗口各自维护一份数据，关闭前请导出需要保留的结果。覆盖模式会替换目标文件，追加模式会写入当前全表。建议导出到新文件。

## 功能与实现

| 功能 | 实现方式 |
| --- | --- |
| 查询 | 按项目、姓或名、成绩文本精确匹配，或按年、年月、完整日期查询。查询结果保留原链表序号。 |
| 录入与删除 | 支持头插、尾插、在指定位置后插入，以及按序号删除、按条件批量删除和清空。 |
| 修改成绩 | 图形界面回填选中记录，调用 C++ 的删除和插入功能在原位置重录，再检查结果。控制台可手动完成这两步。 |
| 排序与去重 | 按年份、姓、项目排序；组合排序后比较七个字段，清理完全重复的成绩记录。 |
| 统计 | 显示总记录数和当前结果条数。同一个人的多条成绩分别计数。 |
| 文件读写 | C++ 逐行解析、校验并报告跳过的行。导入会追加到当前链表，导出支持覆盖或追加。 |

图形界面通过标准输入输出与 C++ 子进程通信。每次打开窗口，程序会建立独立会话。单链表、成绩处理和成绩文件的解析与写入由手写的 C++ 程序完成。

## 源码位置

仓库保留原有的根目录文件名，M3 交付包按用途分目录。报告所用的旧路径可按下表对应。

| 内容 | GitHub 仓库 | M3 交付包 |
| --- | --- | --- |
| C++ 主程序 | `main_v005.cpp` | `人工编写核心代码/main_v005.cpp` |
| Python/Tkinter 界面 | `Source/board.py` | `AI生成配套图形化界面/board.py` |
| 初始数据 | `init_athletes_data.csv` | `基础运动员数据/init_athletes_data.csv` |
| 设计报告 | `课程报告.pdf` | `课程设计报告.pdf` |
| AI 声明及构建记录 | `AI使用说明/` | `AI使用说明/` |

## 从源码编译与运行

以下命令适用于 Windows PowerShell。控制台需要 MinGW-w64 的 g++，图形界面还需要带 Tkinter 的 Python 3。测试环境使用 Python 3.13。只编译 V5，其他版本作为历史记录保留。

**从 GitHub 下载源码**后，在仓库根目录执行以下命令。仓库中的两份源码均为 UTF-8。

```powershell
New-Item -ItemType Directory -Force -Path Release/bin
g++ -std=c++17 -O2 -static -s -finput-charset=UTF-8 -fexec-charset=UTF-8 main_v005.cpp -o Release/bin/athletes.exe
Copy-Item init_athletes_data.csv Release/bin/
python Source/board.py
```

**使用 M3 包内的 GBK 源码**时，在 M3 根目录改用下面这组命令。运行目录按 Python 源码所需的相对路径建立，已有的两个中文目录内的发布程序保持不变。

```powershell
New-Item -ItemType Directory -Force -Path Release/bin
g++ -std=c++17 -O2 -static -s -finput-charset=GBK -fexec-charset=UTF-8 "人工编写核心代码/main_v005.cpp" -o Release/bin/athletes.exe
Copy-Item "基础运动员数据/init_athletes_data.csv" Release/bin/
python "AI生成配套图形化界面/board.py"
```

两种方式都可以单独运行控制台。在完成对应编译和数据复制后执行以下命令。

```powershell
chcp 65001
Push-Location Release/bin
./athletes.exe
Pop-Location
```

## 数据格式与测试样例

每行七个字段，依次为项目、成绩、年、月、日、名、姓。示例记录如下。

```csv
track,9.58,2009,8,16,Usain,Bolt
```

| 仓库文件 | M3 中的对应文件 | 用途 |
| --- | --- | --- |
| `init_athletes_data.csv`、`init_athletes_data.txt` | 基础运动员数据中的 CSV 与 05 号 TXT | 两种文件包含相同的 100 条初始成绩。 |
| `sample_athletes1.csv` | 测试用例/01_重复数据测试_200条.csv | 包含初始的 100 条记录，适合追加导入后验证去重。 |
| `sample_athletes2.csv` | 测试用例/02_综合样例_234条.csv | 234 行综合样例。 |
| `sample_athletes3.csv` | 测试用例/03_多项目样例_200条.csv | 多项目查询与排序。 |
| M3 附加样例 | 调试记录/异常复现数据/04_异常输入测试.csv | 231 行异常样例，报告记录为导入 226 条、跳过 5 条。 |

可用初始数据快速核对查询。输入姓氏 `Bolt` 应命中 3 条记录，序号为 1、2、4。输入 `NoMatch` 应提示未找到对应运动员。

## 小组成员与分工

以下分工依据课程设计报告附 1，个人贡献比例和关键函数详见报告第 23 页。

| 成员 | 负责内容 |
| --- | --- |
| 徐翎匀 | 数据层、单链表结构、菜单框架和输入校验 |
| 李铭浩 | 查询菜单、各类条件查询、日期判断和命中条数统计 |
| 尧英铭 | 插入、单条与批量删除、空表和越界处理 |
| 杨家豪 | 排序、组合排序和重复记录清理 |
| 傅谭月 | 文件导入导出、界面集成、打包、测试用例与报告 |

## AI 使用说明

小组手写 C++ 核心。OpenAI Codex 辅助设计和生成 Python/Tkinter 界面、编写启动脚本、核对测试结果及整理文档。具体分工、修改过程和验证范围见 [M3 AI 使用说明](AI使用说明/01_M3_AI使用说明.md)。

[项目仓库](https://github.com/LimushiAnthony/2026-fall-cpp-final-project) · [阶段发布与附件](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/releases)
