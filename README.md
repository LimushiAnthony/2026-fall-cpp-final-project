# 2026-fall-cpp-final-project
高级程序语言设计期末作业
# 赛迹 · 运动员成绩管理系统

2026 年秋季《高级语言程序设计》课程设计

本项目用于管理不同运动项目的比赛成绩。每条记录对应一名运动员在某一天取得的一项成绩。小组用 C++ 手写单链表组织记录，支持按运动员、领域、成绩或日期查询，也可以批量导入、排序和去重。

**想直接运行程序，请先到 [Releases](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/releases) 查看版本附件。** 需要图形界面时，请选包含 `Release/` 目录的项目压缩包。只下载仓库源码的读者可以按下文编译控制台版。

## 版本选择

| 版本 | 如何识别 | 功能范围 |
| --- | --- | --- |
| 仓库根目录的控制台版 | `main_v005.cpp` 主菜单到“5. 导入数据” | 录入、查询、删除、排序、去重和导入。此版没有导出菜单 |
| 完整项目包的控制台版 | `Source/main_v005.cpp` 主菜单含“6. 导出数据” | 增加覆盖写入和追加写入，查询结果显示链表序号 |
| 最新图形界面 | 窗口中有“修改成绩”和“统计” | 调用完整控制台版，支持原位重录，显示总记录数与当前显示条数 |

两份 C++ 文件同名，内容不同。较早的发布附件可能使用旧界面，请以实际菜单和对应版本说明为准。

## 快速运行

在 Windows 64 位系统上完整解压项目包，找到 `Release` 文件夹。保留其中的 `bin` 和 `data` 子目录。

- **图形界面**　双击 `Release/启动成绩系统.bat`。
- **原始控制台**　双击 `Release/启动控制台版.bat`。

已打包的程序无需另装 Python 或编译器。启动时程序从 `bin/init_athletes_data.csv` 载入 100 条初始成绩。

> **关闭前请主动导出。** 程序不会自动保存。覆盖写入会替换目标文件的全部内容，追加写入会把当前整张表写到文件末尾。建议使用新文件名，保留原始样例。

### 用样例验证功能

1. 在初始数据中按姓名查询 `Bolt`，应找到 3 条记录。点击“显示全部”恢复 100 条。
2. 选择“导入数据”，从 `Release/data/` 选取编号 01 的样例。导入采用追加方式，此时共有 300 条。
3. 选择组合排序并去重，依次设置姓、年份和领域的排序方向。程序应删除 100 条完全重复的记录，保留 200 条。
4. 将结果导出为新 CSV 文件。要单独查看已保存的数据，请先清空当前会话，再导入该文件，避免叠加默认记录。

## 功能与实现

| 操作 | 说明 |
| --- | --- |
| 录入 | 支持头插、尾插和指定序号后插入 |
| 查询 | 按领域、姓或名、成绩、日期精确匹配，日期可指定到年、月或日 |
| 删除 | 按序号删除单条记录，按领域、年份或姓名批量删除，也可清空整表 |
| 修改 | 最新界面回填原记录，确认后调用 C++ 单条删除和插入函数，在原位置重新录入，再核对结果。控制台需分步操作 |
| 统计 | 显示总记录数和当前查询条数。查询使用匹配计数，组合去重后读取 `countNodes()` 的结果 |
| 排序与去重 | 按日期、姓名或领域升降序排列。组合排序后比较全部七个字段，仅删除完全相同的记录 |
| 文件读写 | 导入逗号分隔的 CSV 或 TXT 文件，完整版本可将全表导出为 CSV |

查询结果中的序号表示当前链表位置。排序或增删后，序号可能发生变化。批量删除、排序、去重和导出均作用于全表。

## 数据格式与样例

每行一条成绩，字段顺序为 `domain,score,year,month,day,first_name,last_name`。以 `#` 开头的行是注释。建议使用 UTF-8，字段内不含逗号，手动录入时不要使用空格。

```csv
track,9.58,2009,8,16,Usain,Bolt
```

成绩按文本保存，以兼容计时和比分等格式。查询时 `9.90` 与 `9.9` 会匹配不同的记录。手动录入遵循控制台提示的姓、名顺序，导入文件时按原列顺序读取。不同来源的姓名排列可能不同，按姓或名批量删除前应先查询确认。

| 完整项目包中的文件 | 用途 |
| --- | --- |
| `Release/bin/init_athletes_data.csv` | 启动时默认加载的 100 条记录 |
| `Release/data/01_重复数据测试_200条.csv` | 与初始数据有 100 条重叠，用于验证去重 |
| `Release/data/02_综合样例_234条.csv` | 测试批量导入 |
| `Release/data/03_多项目样例_200条.csv` | 测试不同领域的查询和排序 |
| `Release/data/04_异常输入测试.csv` | 测试缺失字段及非法日期，当前版本实测读入 226 条、跳过 5 条 |
| `Release/data/05_初始数据_100条.txt` | 验证 TXT 格式导入 |

## 从源码构建

以下命令在 Windows PowerShell 中运行。C++ 使用 MinGW-w64 g++ 和 C++17。源码采用 GBK 编码，程序输出采用 UTF-8。每次只编译一个主程序文件。

### 仓库根目录版

在包含 `main_v005.cpp` 和 `init_athletes_data.csv` 的仓库根目录执行以下命令。

```powershell
g++ -std=c++17 -O2 -static -s -finput-charset=GBK -fexec-charset=UTF-8 main_v005.cpp -o athletes.exe
chcp 65001
.\athletes.exe
```

### 完整项目包

在含 `Source` 和 `Release` 的目录执行。构建前关闭正在运行的程序。仅重新打包图形界面时，可跳过第一条编译命令。界面打包环境为 Python 3.13、Tkinter 和 PyInstaller 6.22.3。

```powershell
g++ -std=c++17 -O2 -static -s -finput-charset=GBK -fexec-charset=UTF-8 Source/main_v005.cpp -o Release/bin/athletes.exe
python -m pip install pyinstaller==6.22.3
python -m PyInstaller --onefile --windowed --distpath Release/bin --name ScoreBoard Source/board.py
```

构建完成后，使用 `Release` 下的 BAT 文件启动。请勿将 `Archive` 中的历史版本与主程序一同编译。

## 小组成员与分工

下表按 [GitHub 提交记录](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commits/main/) 列出各账号提交的阶段成果。多人协作部分以小组贡献表和个人讲解为准。

| 成员（GitHub） | 可核对的工作 | 代表提交 |
| --- | --- | --- |
| @LimushiAnthony | 初始化仓库，提交单链表与查询原型、功能模块图 | [查询原型](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/8b0364a8eb036baacc19c9b3e9ed7bcc05b58ebf)、[模块图](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/c3bedfcdea87b93c0089660dd966585be7e7aadc) |
| @Der0f1k | 提交 v002，包含头插、尾插和中间插入 | [v002](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/36d54d3cfa70012519e5bcc5c757661ca248a56a) |
| @yangjiahao07-bot | 提交 v003，包含单条删除及批量删除 | [v003](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/1c2acbeffff0fc06335e01bf7f088498e1fcf012) |
| @annie3115-cmyk | 提交 v004，包含日期、姓名和领域排序 | [v004](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/0f5a49fbaafcd8f83e5016b3990433bd23320db2) |
| @Jimara311 | 提交场景定义、样例数据及含文件导入和去重的 v005 | [场景定义](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/3611dc2b9d42621d7e652b84968d047fdc72a86e)、[数据](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/1756ef4264a6c106443a5b7d88080b1702427d59)、[v005](https://github.com/LimushiAnthony/2026-fall-cpp-final-project/commit/63dc0c36e9c011c336b25513024c8cfdf0dd9ffc) |

## 项目资料与 AI 使用说明

完整项目包的 `Docs/` 目录收录场景定义书、功能模块图、测试用例、原文件对照表和 AI 使用说明。`Archive/` 保留早期源码和数据副本。

小组成员使用 C++ 手写单链表、节点操作和文件读写逻辑。OpenAI Codex 协助检查项目、整理资料、测试功能，并编写 Python/Tkinter 图形界面与启动脚本。

图形界面通过标准输入输出驱动同一个 C++ 进程。界面负责表单、输入检查、结果展示和文件选择。新增的“修改成绩”操作还包括自动回填、按原序号重插、核对结果和失败时尝试恢复。C++ 程序负责实际的链表操作、排序去重和文件解析。界面开发期间保留了原有 C++ 业务逻辑。
