# 第 2 章 Linux 下的 C++ 开发环境搭建

在学习 C++ 编程之前，首先需要搭建一个能够编写、编译、运行、调试以及管理 C++ 程序的开发环境。

Linux 提供了丰富的开源软件开发工具，同时也是机器人软件开发中常用的操作系统平台。因此，后续的 C++ 学习将在 Linux 环境下进行。

本章以一台**原生安装 Ubuntu 26.04.1 LTS 桌面版的计算机**为例，介绍从进入操作系统到完成第一个 C++ 项目开发的全过程。

本章采用的开发环境如下。

| 类别         | 选择               |
| ------------ | ------------------ |
| 操作系统     | Ubuntu 26.04.1 LTS |
| 处理器架构   | x86-64             |
| 命令行解释器 | Bash               |
| 编程语言     | C++                |
| 语言标准     | C++17              |
| 编译器       | GCC / g++          |
| 调试器       | GDB                |
| 构建工具     | Make、CMake        |
| 版本控制工具 | Git                |
| 代码编辑器   | Visual Studio Code |

默认计算机已经安装好 Ubuntu 桌面操作系统，能够正常连接网络，并且当前用户具有 `sudo` 权限。

------

## 2.1 C++ 开发环境的基本组成

### 2.1.1 什么是开发环境

开发环境（Development Environment）是指程序员在进行软件开发时所使用的各种软件、工具及其相关配置的集合。

一个完整的软件开发过程通常包括以下几个环节。

- 编写源代码
- 编译与链接
- 运行程序
- 测试程序
- 调试程序
- 管理项目
- 管理代码版本
- 优化与维护

为了完成这些工作，需要使用不同的软件开发工具。

### 2.1.2 C++ 开发环境的组成

| 组成部分         | 英文名称               | 常用工具                  | 主要作用                 |
| ---------------- | ---------------------- | ------------------------- | ------------------------ |
| 操作系统         | Operating System       | Ubuntu                    | 提供程序开发和运行环境   |
| 代码编辑器       | Code Editor            | VS Code、Vim              | 编写和修改源代码         |
| 编译器           | Compiler               | GCC、Clang                | 将源代码转换为目标代码   |
| 汇编器           | Assembler              | GNU Assembler             | 将汇编代码转换为机器代码 |
| 链接器           | Linker                 | GNU ld                    | 将目标文件和库链接起来   |
| 调试器           | Debugger               | GDB                       | 分析程序的运行过程       |
| 构建工具         | Build Tool             | Make、Ninja               | 自动执行项目构建任务     |
| 构建系统生成工具 | Build System Generator | CMake                     | 配置项目并生成构建文件   |
| 版本控制工具     | Version Control System | Git                       | 管理代码的历史版本       |
| 程序库           | Library                | C++ 标准库、Eigen、OpenCV | 提供可以复用的功能       |

### 2.1.3 什么是工具链

工具链（Toolchain）是指在软件开发过程中，相互配合以完成特定任务的一系列工具。

以 Linux 下的 GNU 编译工具链为例，主要包含以下组成部分。

- GCC 编译器
- GNU Assembler 汇编器
- GNU ld 链接器
- 相关头文件
- 相关运行库及开发库
- 其他二进制处理工具

当我们在终端中执行一条 `g++` 编译命令时，实际上可能有多个工具参与整个工作过程。

![2_1]( .\image\02\2_1.png)

在日常开发中，编译器驱动程序会帮助我们自动协调这些工具，无须每次手动执行所有步骤。

### 2.1.4 什么是集成开发环境

集成开发环境（Integrated Development Environment，简称 IDE）是将代码编辑、编译、调试、项目管理等多种功能集成在一起的软件。

常见的 C++ 开发工具如下。

| 软件               | 类型               |
| ------------------ | ------------------ |
| Visual Studio      | 集成开发环境       |
| CLion              | 集成开发环境       |
| Qt Creator         | 集成开发环境       |
| Eclipse CDT        | 集成开发环境       |
| Visual Studio Code | 可扩展的代码编辑器 |
| Vim                | 文本编辑器         |

VS Code 通过安装相应的扩展，并配合系统中的编译器、调试器和构建工具，可以获得接近完整 IDE 的开发体验。

### 2.1.5 Linux 下 C++ 开发工具之间的关系

本章所使用的开发工具之间具有以下关系。

![2_2](.\image\02\2_2.png)

其中，VS Code 为开发者提供统一的操作界面，各种实际的开发任务由相应的工具完成。

**安装 VS Code 并不意味着已经安装了 C++ 编译器。**

即使没有安装 VS Code，只要系统中存在必要的编译工具，也可以通过终端和普通文本编辑器完成 C++ 程序的开发。

------

## 2.2 GCC 与 g++

### 2.2.1 什么是 GCC

GCC 的全称是 GNU Compiler Collection，即 GNU 编译器集合，是 GNU 项目开发的一套开源编译器系统。

GCC 最初主要用于编译 C 语言程序，后来逐渐扩展到其他编程语言。

目前 GCC 支持的编程语言包括以下几种。

- C
- C++
- Objective-C
- Fortran
- Ada
- Go
- D

GCC 是 Linux 系统中常用的编译工具，也是后续 C++ 开发过程中需要重点掌握的工具之一。

### 2.2.2 GCC、gcc 与 g++ 的区别

在 Linux 中，经常可以看到 `GCC`、`gcc` 和 `g++` 三种写法。

| 名称  | 含义                                    |
| ----- | --------------------------------------- |
| GCC   | GNU 编译器集合的名称                    |
| `gcc` | 通常用于编译 C 语言程序的编译器驱动命令 |
| `g++` | 通常用于编译 C++ 程序的编译器驱动命令   |

例如，编译一个 C 语言源文件。

```
gcc main.c -o main
```

编译一个 C++ 源文件。

```
g++ main.cpp -o main
```

**`gcc` 同样可以根据 `.cpp` 文件后缀识别 C++ 源代码，但在链接阶段默认不会自动链接 C++ 标准库，而 `g++` 会自动处理这一工作。**[gcc.gnu.org](https://gcc.gnu.org/onlinedocs/gcc/Invoking-G_002b_002b.html?utm_source=chatgpt.com)

因此，在后续的 C++ 学习过程中，统一使用 `g++` 编译 C++ 程序。

### 2.2.3 g++ 的基本使用

`g++` 命令的基本格式如下。

```
g++ [选项] 源文件 -o 输出文件
```

例如，假设当前目录下存在一个名为 `main.cpp` 的源文件。

```
g++ main.cpp -o main
```

各部分的含义如下。

| 组成部分   | 含义                    |
| ---------- | ----------------------- |
| `g++`      | 调用 C++ 编译器驱动程序 |
| `main.cpp` | 需要编译的源文件        |
| `-o`       | 指定输出文件名称        |
| `main`     | 生成的可执行文件名称    |

编译成功后，可以使用以下命令运行程序。

```
./main
```

其中，`.` 表示当前工作目录，`/` 是路径分隔符。

如果没有使用 `-o` 选项指定输出文件名称。

```
g++ main.cpp
```

通常会生成一个默认名称为 `a.out` 的可执行文件。

```
./a.out
```

**演示：**

```bash
kun@ubuntu:~/cpp-learning/chapter02/01_g++_basic$ g++ main.cpp -o main
kun@ubuntu:~/cpp-learning/chapter02/01_g++_basic$ g++ main.cpp
kun@ubuntu:~/cpp-learning/chapter02/01_g++_basic$ ll
total 44
drwxrwxr-x 2 kun kun  4096 Dec 26 12:38 ./
drwxrwxr-x 3 kun kun  4096 Dec 26 12:37 ../
-rwxrwxr-x 1 kun kun 16264 Dec 26 12:38 a.out*
-rwxrwxr-x 1 kun kun 16264 Dec 26 12:38 main*
```

### 2.2.4 g++ 的常用选项

| 选项         | 作用                      |
| ------------ | ------------------------- |
| `--version`  | 查看编译器版本            |
| `-o`         | 指定输出文件名称          |
| `-std=c++17` | 指定使用 C++17 标准       |
| `-Wall`      | 启用一组常用编译警告      |
| `-Wextra`    | 启用更多编译警告          |
| `-Werror`    | 将警告视为错误            |
| `-g`         | 生成调试信息              |
| `-O0`        | 关闭大部分编译优化        |
| `-O1`        | 启用一级优化              |
| `-O2`        | 启用更多优化              |
| `-O3`        | 启用更加积极的优化        |
| `-E`         | 执行预处理后停止          |
| `-S`         | 生成汇编代码后停止        |
| `-c`         | 生成目标文件，不执行链接  |
| `-I`         | 指定头文件搜索目录        |
| `-L`         | 指定库文件搜索目录        |
| `-l`         | 指定需要链接的库          |
| `-pthread`   | 启用相关的 POSIX 线程支持 |

在学习阶段，推荐使用以下编译命令。

```
g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
```

该命令指定使用 C++17 标准，启用常用编译警告，生成调试信息，并关闭大部分编译优化，方便程序调试。

注意，`-O0` 中的第一个字符是大写字母 O，第二个字符是数字 0。

**演示：**

```
kun@ubuntu:~/cpp-learning/chapter02/02_g++_option$ g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
kun@ubuntu:~/cpp-learning/chapter02/02_g++_option$ ll
total 44
drwxrwxr-x 2 kun kun  4096 Dec 26 12:49 ./
drwxrwxr-x 4 kun kun  4096 Dec 26 12:41 ../
-rwxrwxr-x 1 kun kun 31696 Dec 26 12:49 main*
-rw-rw-r-- 1 kun kun    95 Dec 26 12:42 main.cpp

```

### 2.2.5 C++ 程序的分阶段编译

在第 1 章中，我们已经了解到 C++ 程序通常需要经过预处理、编译、汇编和链接四个阶段。

可以使用 `g++` 分别执行这些阶段。

#### （1）预处理

```
g++ -E main.cpp -o main.ii
```

生成预处理后的文件 `main.ii`。

#### （2）编译

```
g++ -S main.ii -o main.s
```

生成汇编代码文件 `main.s`。

#### （3）汇编

```
g++ -c main.s -o main.o
```

生成目标文件 `main.o`。

#### （4）链接

```
g++ main.o -o main
```

生成可执行文件 `main`。

#### （5）运行

```
./main
```

各个阶段所产生的文件如下。

| 文件名称   | 文件类型            |
| ---------- | ------------------- |
| `main.cpp` | C++ 源文件          |
| `main.ii`  | 预处理后的 C++ 文件 |
| `main.s`   | 汇编代码文件        |
| `main.o`   | 目标文件            |
| `main`     | 可执行文件          |

在实际开发过程中，通常直接使用一条 `g++` 命令完成上述四个构建阶段。

**演示：**

```bash
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ g++ -E main.cpp -o main.ii
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ ll
total 916
drwxrwxr-x 2 kun kun   4096 Dec 26 12:52 ./
drwxrwxr-x 5 kun kun   4096 Dec 26 12:51 ../
-rw-rw-r-- 1 kun kun     95 Dec 26 12:51 main.cpp
-rw-rw-r-- 1 kun kun 924120 Dec 26 12:52 main.ii
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ g++ -S main.ii -o main.s
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ ll
total 920
drwxrwxr-x 2 kun kun   4096 Dec 26 12:53 ./
drwxrwxr-x 5 kun kun   4096 Dec 26 12:51 ../
-rw-rw-r-- 1 kun kun     95 Dec 26 12:51 main.cpp
-rw-rw-r-- 1 kun kun 924120 Dec 26 12:52 main.ii
-rw-rw-r-- 1 kun kun    960 Dec 26 12:53 main.s
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ g++ -c main.s -o main.o
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ ll
total 924
drwxrwxr-x 2 kun kun   4096 Dec 26 12:54 ./
drwxrwxr-x 5 kun kun   4096 Dec 26 12:51 ../
-rw-rw-r-- 1 kun kun     95 Dec 26 12:51 main.cpp
-rw-rw-r-- 1 kun kun 924120 Dec 26 12:52 main.ii
-rw-rw-r-- 1 kun kun   1896 Dec 26 12:54 main.o
-rw-rw-r-- 1 kun kun    960 Dec 26 12:53 main.s
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ g++ main.o -o main
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ ll
total 940
drwxrwxr-x 2 kun kun   4096 Dec 26 12:54 ./
drwxrwxr-x 5 kun kun   4096 Dec 26 12:51 ../
-rwxrwxr-x 1 kun kun  16264 Dec 26 12:54 main*
-rw-rw-r-- 1 kun kun     95 Dec 26 12:51 main.cpp
-rw-rw-r-- 1 kun kun 924120 Dec 26 12:52 main.ii
-rw-rw-r-- 1 kun kun   1896 Dec 26 12:54 main.o
-rw-rw-r-- 1 kun kun    960 Dec 26 12:53 main.s
kun@ubuntu:~/cpp-learning/chapter02/03_g++_staged_compilation$ ./main
Hello world!

```



------

## 2.3 GDB 调试器

### 2.3.1 什么是程序调试

程序调试（Debugging）是指在程序开发过程中，查找、分析并修复程序错误的过程。

程序中的错误通常被称为 Bug。

根据错误发生的阶段和表现形式，可以将常见的程序错误划分为以下几类。

| 错误类型   | 英文名称          | 常见情况                     |
| ---------- | ----------------- | ---------------------------- |
| 编译错误   | Compilation Error | 缺少分号、类型不匹配         |
| 链接错误   | Linker Error      | 找不到函数实现、缺少库       |
| 运行时错误 | Runtime Error     | 非法访问内存、程序异常退出   |
| 逻辑错误   | Logic Error       | 程序能够运行，但计算结果错误 |

例如，机器人小车的设计要求是距离障碍物小于等于 30 厘米时停止。

程序员却写成了以下代码。

```
if (distance < 30)
{
    stop();
}
```

这段代码可能正常通过编译和链接，也能够正常运行。

但是，当距离恰好等于 30 厘米时，机器人不会执行停止操作。

这就属于逻辑错误。

### 2.3.2 什么是 GDB

GDB 的全称是 GNU Debugger，即 GNU 调试器，是 GNU 项目开发的一款开源程序调试工具。

GDB 可以帮助开发者观察程序的实际运行过程。

其主要功能包括以下几个方面。

- 启动和暂停程序。
- 设置和管理断点。
- 单步执行程序。
- 查看变量的值。
- 修改程序运行过程中的部分变量。
- 查看函数调用栈。
- 查看内存中的数据。
- 分析程序崩溃的原因。
- 调试多线程程序。

### 2.3.3 调试中的基本概念

#### （1）断点

断点（Breakpoint）是程序员在程序中设置的暂停位置。

当程序运行到指定位置时，调试器会暂停程序的执行，以便开发者检查程序当前的状态。

#### （2）单步执行

单步执行（Single Stepping）是指让程序按照源代码行等粒度逐步执行，从而观察程序运行过程中数据和执行流程的变化。

#### （3）变量监视

变量监视（Watch）是指在程序调试过程中持续观察某个变量或表达式的值。

例如，观察机器人的当前位置、速度、角度和障碍物距离。

#### （4）调用栈

调用栈（Call Stack）记录当前程序中尚未结束的函数调用及其相关信息。

例如，程序存在以下函数调用关系。

![2_3](.\image\02\2_3.png)

如果程序在 `getDistance()` 函数中出现错误，就可以通过调用栈查看程序是经过哪些函数调用到达当前位置的。

### 2.3.4 GDB 的基本使用

首先，需要在编译程序时加入 `-g` 选项，以生成调试信息。

```
g++ -std=c++17 -g -O0 main.cpp -o main
```

随后使用 GDB 加载可执行文件。

```
gdb ./main
```

进入 GDB 之后，终端中会出现以下提示符。

```
(gdb)
```

此时输入的命令将由 GDB 处理。

### 2.3.5 GDB 常用命令

| 命令               | 简写  | 作用                       |
| ------------------ | ----- | -------------------------- |
| `run`              | `r`   | 启动程序                   |
| `break`            | `b`   | 设置断点                   |
| `info breakpoints` | `i b` | 查看断点                   |
| `delete`           | `d`   | 删除断点                   |
| `next`             | `n`   | 单步执行，通常跳过函数内部 |
| `step`             | `s`   | 单步执行，可以进入函数内部 |
| `continue`         | `c`   | 继续运行                   |
| `print`            | `p`   | 查看变量或表达式的值       |
| `display`          | —     | 每次暂停时自动显示表达式   |
| `list`             | `l`   | 查看源代码                 |
| `backtrace`        | `bt`  | 查看函数调用栈             |
| `info locals`      | —     | 查看当前函数的局部变量     |
| `finish`           | —     | 执行到当前函数返回         |
| `quit`             | `q`   | 退出 GDB                   |

例如，在 `main` 函数处设置断点。

```
break main
```

启动程序。

```
run
```

执行下一行代码。

```
next
```

查看变量的值。

```
print distance
```

继续运行程序。

```
continue
```

退出调试器。

```
quit
```

后续在 VS Code 中使用图形化界面进行 C++ 调试时，也可以在底层使用 GDB 完成这些工作。

------

**演示：**

```bash
kun@ubuntu:~/cpp-learning/chapter02/04_gdb_basic$ g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
kun@ubuntu:~/cpp-learning/chapter02/04_gdb_basic$ gdb ./main
GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1
Copyright (C) 2025 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.

For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from ./main...
(gdb) break main
Breakpoint 1 at 0x11ab: file main.cpp, line 8.
(gdb) run
Starting program: /home/kun/cpp-learning/chapter02/04_gdb_basic/main 

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) y
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at main.cpp:8
8	    int distance{30};
(gdb) next
10	    if(distance <= 30){
(gdb) print distance
$1 = 30
(gdb) continue
Continuing.
STOP！！！
[Inferior 1 (process 7777) exited normally]
(gdb) quit

```

## 2.4 Make 与 CMake

### 2.4.1 什么是项目构建

项目构建（Build）是指将项目中的源代码、头文件、库文件以及其他相关资源转换为最终可执行程序或程序库的过程。

当程序规模较小时，直接使用 `g++` 编译非常方便。

例如，一个项目只有一个源文件。

```
g++ main.cpp -o main
```

但是，随着项目规模扩大，一个项目可能包含多个源文件。

假设一个机器人项目包含以下文件。

| 文件             | 作用           |
| ---------------- | -------------- |
| `main.cpp`       | 程序入口       |
| `robot.cpp`      | 机器人功能实现 |
| `motor.cpp`      | 电机控制       |
| `sensor.cpp`     | 传感器数据处理 |
| `controller.cpp` | 运动控制       |
| `planner.cpp`    | 路径规划       |

此时，手动编译可能需要输入以下命令。

```
g++ main.cpp robot.cpp motor.cpp sensor.cpp controller.cpp planner.cpp -o robot
```

如果项目包含几十甚至上百个源文件，同时还需要管理第三方库、头文件路径和编译选项，手动构建就会变得非常困难。

因此，需要使用专门的构建工具。

### 2.4.2 什么是 Make

Make 是一种自动化构建工具，可以根据预先编写的规则自动执行编译、链接等操作。

Make 通常使用名为 `Makefile` 的文件描述项目的构建规则。

Makefile 中主要包含以下内容。

- 需要生成的目标文件。
- 目标所依赖的文件。
- 生成目标所需要执行的命令。

例如，创建一个简单的 `Makefile`。

```
main: main.o
	g++ main.o -o main

main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o
```

其中，命令行前面的缩进需要使用 Tab 字符。

随后在项目目录中执行以下命令。

```
make
```

Make 就会根据 Makefile 中定义的规则完成构建。

#### 补充：

一、Makefile 的基本语法

Makefile 由一条或多条**规则（Rule）**组成，每条规则的基本结构如下。

```
目标: 依赖项
	命令
```

| 组成部分 | 英文          | 含义                 |
| -------- | ------------- | -------------------- |
| 目标     | Target        | 需要生成什么文件     |
| 依赖项   | Prerequisites | 生成目标需要哪些文件 |
| 命令     | Recipe        | 如何生成目标文件     |

可以通俗地理解为三个问题。

- 我要生成什么？
- 我需要什么？
- 我要怎么生成？

二、添加注释

Makefile 使用 `#` 表示注释。

```
# ========================================
# 第一条规则：链接
# ========================================

# 目标文件：main（可执行文件）
# 依赖文件：main.o（目标文件）
# 执行命令：将 main.o 链接生成可执行文件 main
main: main.o
	g++ main.o -o main

# ========================================
# 第二条规则：编译
# ========================================

# 目标文件：main.o（目标文件）
# 依赖文件：main.cpp（源文件）
# 执行命令：将 main.cpp 编译生成目标文件 main.o
main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o
```

2.1 第一条规则

```
main: main.o
	g++ main.o -o main
```

含义是生成 `main` 需要依赖 `main.o`，通过下面的命令完成链接。

```
g++ main.o -o main
```

| 参数     | 含义                    |
| -------- | ----------------------- |
| `g++`    | 调用 C++ 编译器驱动程序 |
| `main.o` | 输入的目标文件          |
| `-o`     | 指定输出文件名          |
| `main`   | 输出的可执行文件        |

2.2 第二条规则

```
main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o
```

含义是生成 `main.o` 需要依赖 `main.cpp`，通过下面的命令完成编译。

```
g++ -std=c++17 -c main.cpp -o main.o
```

| 参数         | 含义                           |
| ------------ | ------------------------------ |
| `g++`        | 调用 C++ 编译器驱动程序        |
| `-std=c++17` | 使用 C++17 标准                |
| `-c`         | 编译生成目标文件，暂不进行链接 |
| `main.cpp`   | 输入的源文件                   |
| `-o`         | 指定输出文件名                 |
| `main.o`     | 输出的目标文件                 |

三、Makefile 的执行过程

假设当前目录中只有两个文件。

```
Makefile
main.cpp
```

执行：

```
make
```

Make 会按照以下过程处理。

1. 找到默认目标 `main`。
2. 发现生成 `main` 需要依赖 `main.o`。
3. 发现 `main.o` 不存在，寻找生成它的规则。
4. 发现生成 `main.o` 需要依赖 `main.cpp`。
5. 发现 `main.cpp` 存在，执行编译命令。
6. 成功生成 `main.o`，执行链接命令。
7. 成功生成 `main`。

实际执行的命令顺序如下。

```
g++ -std=c++17 -c main.cpp -o main.o
g++ main.o -o main
```

**Makefile 中规则的书写顺序和命令的实际执行顺序可以不同，Make 会根据依赖关系决定构建顺序。**

四、两条规则的顺序可以颠倒吗？

**可以，但是需要注意默认目标的问题。**

4.1 颠倒前

```
main: main.o
	g++ main.o -o main

main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o
```

执行：

```
make
```

相当于执行：

```
make main
```

最终生成 `main.o` 和 `main`。

4.2 颠倒后

```
main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o

main: main.o
	g++ main.o -o main
```

执行：

```
make
```

相当于执行：

```
make main.o
```

此时默认只会构建 `main.o`，不会继续构建 `main`。

这是因为在没有显式指定默认目标的情况下，Make 通常会将遇到的第一个普通目标作为默认目标。

| 规则顺序      | 执行命令    | 构建结果（首次构建） |
| ------------- | ----------- | -------------------- |
| `main` 在前   | `make`      | `main.o`、`main`     |
| `main.o` 在前 | `make`      | `main.o`             |
| `main` 在前   | `make main` | `main.o`、`main`     |
| `main.o` 在前 | `make main` | `main.o`、`main`     |

4.3 如何解决顺序问题？

可以在 GNU Make 中显式指定默认目标。

```
# 指定默认目标
.DEFAULT_GOAL := main

# 编译
main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o

# 链接
main: main.o
	g++ main.o -o main
```

这样即使颠倒两条规则的顺序，直接执行 `make` 也能够生成可执行文件。

不过，**建议你现阶段养成将最终目标写在最前面的习惯**，这也是 Makefile 中常见的写法。

演示：

```
kun@ubuntu:~/cpp-learning/chapter02/04_make_basic$ make
g++ -std=c++17 -c main.cpp -o main.o
g++ main.o -o main
```

### 2.4.3 Make 的增量构建

Make 的一个重要功能是增量构建（Incremental Build）。

假设一个项目包含三个源文件。

```
main.cpp
motor.cpp
sensor.cpp
```

首次构建时，需要分别编译三个源文件。

![2_4](.\image\02\2_4.png)

如果之后只修改了 `motor.cpp`，在依赖关系正确的情况下，Make 可以只重新编译 `motor.cpp`，然后重新链接程序。

其他没有受到影响的目标文件可以继续使用，从而减少重复编译所花费的时间。

### 2.4.4 什么是 CMake

CMake 是一种开源、跨平台的构建系统生成工具。

开发者通过编写名为 `CMakeLists.txt` 的配置文件，描述项目的构建需求。

CMake 可以根据这些信息生成不同平台和构建工具所需要的构建文件。

常见的生成目标包括以下几种。

- Makefile
- Ninja 构建文件
- Visual Studio 工程文件
- Xcode 工程文件

例如，一个简单的 CMake 配置文件如下。

```
cmake_minimum_required(VERSION 3.16)

project(RobotDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(robot main.cpp)
```

各条指令的含义如下。

| 指令                          | 作用                             |
| ----------------------------- | -------------------------------- |
| `cmake_minimum_required()`    | 指定所需的最低 CMake 版本        |
| `project()`                   | 定义项目名称及使用的语言         |
| `CMAKE_CXX_STANDARD`          | 指定 C++ 语言标准                |
| `CMAKE_CXX_STANDARD_REQUIRED` | 要求编译器满足指定标准           |
| `CMAKE_CXX_EXTENSIONS`        | 控制是否启用编译器特有的语言扩展 |
| `add_executable()`            | 定义可执行程序及其源文件         |

### 2.4.5 CMake 的基本使用

假设项目目录中已经存在 `main.cpp` 和 `CMakeLists.txt`。

首先执行以下命令。

```
cmake -S . -B build
```

各部分的含义如下。

| 参数    | 含义                   |
| ------- | ---------------------- |
| `-S`    | 指定源代码目录         |
| `.`     | 当前目录               |
| `-B`    | 指定构建目录           |
| `build` | 用于存放构建文件的目录 |

随后执行构建命令。

```
cmake --build build
```

运行生成的程序。

```
./build/robot
```

这种将构建文件与源代码分开存放的方式称为**源外构建（Out-of-Source Build）**。

**演示：**

```bash
kun@ubuntu:~/cpp-learning/chapter02/06_cmake_basic$ cmake -S . -B build
-- Configuring done (0.0s)
-- Generating done (0.0s)
-- Build files have been written to: /home/kun/cpp-learning/chapter02/06_cmake_basic/build
kun@ubuntu:~/cpp-learning/chapter02/06_cmake_basic$ cmake --build build
[ 50%] Building CXX object CMakeFiles/main.dir/main.cpp.o
[100%] Linking CXX executable main
[100%] Built target main
kun@ubuntu:~/cpp-learning/chapter02/06_cmake_basic$ ./build/main
Hello world!

```

### 2.4.6 Make 与 CMake 的关系

| 对比项目     | Make           | CMake                  |
| ------------ | -------------- | ---------------------- |
| 工具类型     | 自动化构建工具 | 构建系统生成工具       |
| 主要配置文件 | `Makefile`     | `CMakeLists.txt`       |
| 主要作用     | 执行构建规则   | 配置项目并生成构建规则 |
| 管理编译依赖 | 根据规则执行   | 可以自动生成相关规则   |
| 跨平台能力   | 取决于具体规则 | 支持多种平台和构建工具 |

在 Ubuntu 环境下，选择 Make 作为底层构建工具时，整个工作流程如下。

![2_5](.\image\02\2_5.png)

对于后续机器人软件开发，CMake 是需要重点掌握的工程化开发工具。

------

## 2.5 Git 版本控制工具

### 2.5.1 什么是版本控制

版本控制（Version Control）是指对文件内容的修改过程进行记录和管理，以便在需要时查看、比较和恢复历史版本。

假设我们正在开发一个机器人控制程序。

在没有版本控制工具的情况下，可能会通过复制文件的方式保存不同版本。

```
robot_v1.cpp
robot_v2.cpp
robot_v3.cpp
robot_final.cpp
robot_final_new.cpp
robot_final_new2.cpp
```

随着程序不断修改，这种管理方式会逐渐产生问题。

- 难以确定不同版本之间的区别。
- 难以找到某次错误产生的原因。
- 难以恢复之前可以正常运行的版本。
- 难以进行多人协作开发。
- 容易出现文件混乱和重复。

版本控制工具可以帮助开发者系统地管理这些变化。

### 2.5.2 什么是 Git

Git 是一种开源的分布式版本控制系统（Distributed Version Control System）。

Git 由 Linus Torvalds 于 2005 年创建，最初用于管理 Linux 内核的开发过程。

Git 的主要功能包括以下几个方面。

- 记录代码的修改历史。
- 查看不同版本之间的差异。
- 恢复之前的代码版本。
- 管理不同的开发分支。
- 合并不同分支的代码。
- 支持多人协作开发。
- 管理远程代码仓库。

### 2.5.3 Git 的基本组成

Git 在本地开发过程中涉及三个重要区域。

#### （1）工作区

工作区（Working Directory）是实际存放和编辑项目文件的目录。

例如，开发者使用 VS Code 修改的 `main.cpp` 就位于工作区中。

#### （2）暂存区

暂存区（Staging Area）是用于保存下一次准备提交的文件内容的区域。

开发者可以选择将哪些修改加入下一次提交。

#### （3）本地仓库

本地仓库（Local Repository）用于保存项目的提交记录、分支以及其他版本控制信息。

通常位于项目目录下的隐藏目录 `.git` 中。

三者之间的关系如下。

![2_6](.\image\02\2_6.png)

### 2.5.4 Git 与 GitHub 的区别

| 名称   | 含义                           |
| ------ | ------------------------------ |
| Git    | 版本控制工具                   |
| GitHub | 提供 Git 仓库托管等服务的平台  |
| GitLab | Git 仓库托管及软件开发协作平台 |
| Gitee  | Git 仓库托管及软件开发协作平台 |

即使计算机没有连接互联网，也可以使用 Git 完成本地版本管理。

### 2.5.5 Git 常用命令

| 命令            | 作用                     |
| --------------- | ------------------------ |
| `git --version` | 查看 Git 版本            |
| `git config`    | 配置 Git                 |
| `git init`      | 初始化本地仓库           |
| `git clone`     | 克隆仓库                 |
| `git status`    | 查看仓库当前状态         |
| `git add`       | 将文件修改加入暂存区     |
| `git commit`    | 将暂存内容提交到本地仓库 |
| `git log`       | 查看历史提交记录         |
| `git diff`      | 查看文件修改差异         |
| `git branch`    | 管理分支                 |
| `git switch`    | 切换分支                 |
| `git merge`     | 合并分支                 |
| `git push`      | 推送本地提交             |
| `git pull`      | 获取并整合远程仓库的更新 |

现阶段主要掌握本地仓库的创建、代码提交、状态查看和历史记录查看即可。

------

## 2.6 安装 Linux 开发工具

从本节开始进行实际的开发环境搭建。

### 2.6.1 启动 Ubuntu 并打开终端

启动计算机，在 Ubuntu 登录界面中选择当前用户，输入密码并进入 Ubuntu 桌面。

通过以下快捷键打开终端。

```
Ctrl + Alt + T
```

也可以按下键盘上的 Super 键，在应用程序搜索框中输入 `Terminal`，然后打开终端。

假设当前计算机的用户名为 `kun`，计算机名称为 `ubuntu`，此时终端中可能显示以下提示符。

```
kun@ubuntu:~$
```

### 2.6.2 查看操作系统信息

首先确认当前计算机的操作系统版本。

```
cat /etc/os-release
```

**示例:**

```
kun@ubuntu:~$ cat /etc/os-release
PRETTY_NAME="Ubuntu 26.04.1 LTS"
NAME="Ubuntu"
VERSION_ID="26.04"
VERSION="26.04.1 LTS (Resolute Raccoon)"
VERSION_CODENAME=resolute
ID=ubuntu
ID_LIKE=debian
HOME_URL="https://www.ubuntu.com/"
SUPPORT_URL="https://help.ubuntu.com/"
BUG_REPORT_URL="https://bugs.launchpad.net/ubuntu/"
PRIVACY_POLICY_URL="https://www.ubuntu.com/legal/terms-and-policies/privacy-policy"
UBUNTU_CODENAME=resolute
LOGO=ubuntu-logo
```

查看 Linux 内核版本。

```
uname -r
```

示例：

```
kun@ubuntu:~$ uname -r
7.0.0-56-generic
```

查看处理器架构。

```
uname -m
```

对于常见的 Intel 或 AMD 64 位计算机，输出通常为：

```
x86_64
```

查看 Ubuntu 软件包所使用的架构名称。

```
dpkg --print-architecture
```

输出结果。

```
amd64
```

这些信息有助于后续选择适合当前系统的软件安装包。

### 2.6.3 检查开发工具是否已经安装

在安装开发工具之前，可以先检查系统中是否已经存在相关程序。

```
gcc --version
g++ --version
gdb --version
make --version
cmake --version
git --version
```

如果某个工具尚未安装，终端可能会显示类似以下内容。

```
Command 'g++' not found
```

在新安装的 Ubuntu 系统中，部分工具可能已经存在，也可能需要自行安装。

### 2.6.4 更新软件包索引

Ubuntu 使用 APT 软件包管理工具安装和管理软件。

在安装软件之前，首先更新本地软件包索引。

```
sudo apt update
```

执行命令后，系统可能要求输入当前用户的登录密码。

```
[sudo] password for kun:
```

输入密码时，终端通常不会显示任何字符，也不会显示星号，输入完成后直接按回车即可。

等待软件包索引更新完成。

注意以下两条命令的区别。

| 命令               | 作用                       |
| ------------------ | -------------------------- |
| `sudo apt update`  | 更新本地软件包索引         |
| `sudo apt upgrade` | 升级系统中已经安装的软件包 |

本次搭建开发环境只需要先执行 `sudo apt update`。

### 2.6.5 安装基础编译工具

Ubuntu 提供了一个名为 `build-essential` 的基础开发工具元软件包。

安装该软件包时，APT 会自动安装其依赖的基础开发工具，包括 `gcc`、`g++`、`make` 和相关开发文件。[Details of package build-essential in noble](https://packages.ubuntu.com/noble/build-essential?utm_source=chatgpt.com)

执行以下命令。

```
sudo apt install build-essential
```

系统会列出即将安装的软件包，以及需要下载的数据量和占用的磁盘空间。

如果出现以下提示。

```
Do you want to continue? [Y/n]
```

输入：

```
Y
```

按回车并等待安装完成。

安装完成后，分别检查以下工具。

```
gcc --version
g++ --version
make --version
```

如果能够正常显示版本信息，说明基础编译工具已经安装成功。

### 2.6.6 安装 GDB 调试器

执行以下命令。

```
sudo apt install gdb
```

安装完成后查看版本。

```
gdb --version
```

### 2.6.7 安装 CMake

执行以下命令。

```
sudo apt install cmake
```

安装完成后查看版本。

```
cmake --version
```

### 2.6.8 安装 Git

执行以下命令。

```
sudo apt install git
```

安装完成后查看版本。

```
git --version
```



### 2.6.9 配置 Git 用户信息

首次安装 Git 后，需要为后续提交配置用户名和电子邮箱。

设置用户名。

```
git config --global user.name "Kun Zhang"
```

设置电子邮箱。

```
git config --global user.email "your_email@example.com"
```

其中，电子邮箱需要替换为自己的邮箱地址。用户名可以根据个人需要进行设置。

`--global` 表示将配置应用于当前用户的所有 Git 仓库。

这些信息将记录在 Git 提交历史中，后续如果公开仓库，应当注意邮箱的隐私设置。[初次运行 Git 前的配置](https://git-scm.com/book/zh/v2/起步-初次运行-Git-前的配置?utm_source=chatgpt.com)

设置默认分支名称。

```
git config --global init.defaultBranch main
```

查看当前用户的 Git 配置。

```
git config --global --list
```

示例输出。

```
user.name=Kun Zhang
user.email=your_email@example.com
init.defaultbranch=main
```

### 2.6.10 查看开发工具的安装位置

可以使用之前 Linux 基础中学习过的 `which` 命令。

```
which gcc
which g++
which gdb
which make
which cmake
which git
```

通过 Ubuntu 软件源安装时，通常会得到以下结果。

```
/usr/bin/gcc
/usr/bin/g++
/usr/bin/gdb
/usr/bin/make
/usr/bin/cmake
/usr/bin/git
```

也可以直接使用 Bash 内置命令。

```
command -v g++
```

由于 `/usr/bin` 通常已经存在于系统的 `PATH` 环境变量中，因此安装完成后一般无须手动配置环境变量。

可以使用以下命令查看当前的 `PATH`。

```
echo $PATH
```

### 2.6.11 安装操作总结

实际操作过程中，可以将前面的安装命令合并。

```
sudo apt update
sudo apt install build-essential gdb cmake git
```

随后统一检查。

```
gcc --version
g++ --version
gdb --version
make --version
cmake --version
git --version
```

至此，即使暂时没有安装任何图形化代码编辑器，当前 Ubuntu 系统也已经具备基本的 C++ 编译、构建和调试能力。

------

## 2.7 VS Code 的安装与配置

### 2.7.1 什么是 VS Code

Visual Studio Code，简称 VS Code，是由 Microsoft 开发的一款跨平台代码编辑器。

VS Code 支持 Windows、Linux 和 macOS 操作系统。

其主要功能包括以下几个方面。

- 源代码编辑
- 语法高亮
- 自动补全
- 代码导航
- 代码格式化
- 程序调试
- 文件与项目管理
- 集成终端
- Git 版本控制
- 扩展插件支持

通过安装相应的扩展，可以使用 VS Code 开发 C++、Python 等多种语言的程序。

### 2.7.2 下载 VS Code

在 Ubuntu 桌面中打开 Firefox 浏览器，访问 VS Code 官方网站。

https://code.visualstudio.com/

进入下载页面。

https://code.visualstudio.com/download

在 Linux 下载区域中，可以看到不同类型的软件安装包。

| 安装包    | 适用系统                |
| --------- | ----------------------- |
| `.deb`    | Debian、Ubuntu 等       |
| `.rpm`    | Fedora、RHEL 等         |
| `.tar.gz` | Linux 压缩包            |
| Snap      | 支持 Snap 的 Linux 系统 |

对于本章使用的 Ubuntu 桌面系统，选择以下安装包。

**Linux → .deb → x64**

下载完成后，安装包通常保存在当前用户的下载目录中。

英文系统通常为：

```
~/Downloads
```

中文系统可能为：

```
~/下载
```

### 2.7.3 安装 VS Code

打开终端，进入当前用户的下载目录。

```
cd "$(xdg-user-dir DOWNLOAD)"
```

查看当前目录中的文件。

```
ls
```

找到刚刚下载的 `.deb` 安装包，文件名称通常具有以下形式。

```
code_版本号_amd64.deb
```

如果当前目录中只有一个匹配的 VS Code 安装包，可以执行以下命令。

```
sudo apt install ./code_*_amd64.deb
```

也可以输入：

```
sudo apt install ./code_
```

然后按下 Tab 键，自动补全实际的安装包名称，再按回车执行。

安装过程中，如果系统询问是否添加 Microsoft 软件源及签名密钥，可以选择允许，方便后续通过 APT 更新 VS Code。

这种通过官方 `.deb` 软件包安装的方式适用于 Ubuntu 和其他基于 Debian 的发行版。[code.visualstudio.com](https://code.visualstudio.com/docs/setup/linux?utm_source=chatgpt.com)

安装完成后，执行以下命令查看版本信息。

```
code --version
```

查看安装位置。

```
which code
```

通常输出如下。

```
/usr/bin/code
```

### 2.7.4 另一种安装方式——Snap

Ubuntu 桌面版通常也可以直接使用 Snap 安装 VS Code。

```
sudo snap install --classic code
```

这是 Microsoft 官方提供的另一种 Linux 安装方式。[code.visualstudio.com](https://code.visualstudio.com/docs/setup/linux?utm_source=chatgpt.com)

安装完成后执行：

```
code --version
```

`.deb` 安装方式和 Snap 安装方式选择其中一种即可。

本章后续默认采用 `.deb` 安装方式。

### 2.7.5 启动 VS Code

可以通过以下两种方式启动 VS Code。

#### （1）通过图形界面启动

按下 Super 键，在应用程序搜索框中输入：

```
Visual Studio Code
```

单击应用程序图标即可启动。

#### （2）通过终端启动

```
code
```

打开当前工作目录。

```
code .
```

打开指定目录。

```
code ~/cpp-learning
```

打开指定文件。

```
code main.cpp
```

在 Linux 开发过程中，推荐先使用终端进入项目目录，再使用 `code .` 打开整个项目。

### 2.7.6 认识 VS Code 的基本界面

VS Code 的主要界面由以下几个部分组成。

| 界面区域 | 英文名称     | 主要作用                   |
| -------- | ------------ | -------------------------- |
| 菜单栏   | Menu Bar     | 提供各种功能菜单           |
| 活动栏   | Activity Bar | 切换不同功能视图           |
| 侧边栏   | Side Bar     | 显示文件、搜索、扩展等内容 |
| 编辑区   | Editor       | 编写和修改源代码           |
| 面板     | Panel        | 显示终端、输出、问题等信息 |
| 状态栏   | Status Bar   | 显示当前文件及开发环境状态 |

活动栏中常用的功能如下。

| 功能       | 快捷键             |
| ---------- | ------------------ |
| 资源管理器 | `Ctrl + Shift + E` |
| 全局搜索   | `Ctrl + Shift + F` |
| 源代码管理 | `Ctrl + Shift + G` |
| 运行和调试 | `Ctrl + Shift + D` |
| 扩展管理   | `Ctrl + Shift + X` |
| 命令面板   | `Ctrl + Shift + P` |
| 集成终端   | `Ctrl + ``         |

### 2.7.7 安装中文语言包

如果希望使用中文界面，可以安装简体中文语言包。

1. 打开 VS Code。
2. 按 `Ctrl + Shift + X` 打开扩展管理界面。
3. 在搜索框中输入 `Chinese`。
4. 找到 Microsoft 发布的 **Chinese (Simplified) Language Pack for Visual Studio Code**。
5. 单击 Install（安装）。
6. 根据提示切换显示语言并重新启动 VS Code。

如果安装后没有自动切换语言，可以按下：

```
Ctrl + Shift + P
```

搜索：

```
Configure Display Language
```

选择简体中文，然后重新启动 VS Code。

### 2.7.8 安装 C++ 开发扩展

再次打开扩展管理界面，安装以下扩展。

#### （1）C/C++

- 扩展名称：C/C++
- 发布者：Microsoft
- 扩展标识：`ms-vscode.cpptools`

主要功能包括以下几个方面。

- C/C++ 代码智能提示
- 代码自动补全
- 函数定义跳转
- 语法检查
- 代码格式化
- GDB 调试支持

#### （2）CMake Tools

- 扩展名称：CMake Tools
- 发布者：Microsoft
- 扩展标识：`ms-vscode.cmake-tools`

主要功能包括以下几个方面。

- CMake 项目配置
- 编译器选择
- 项目构建
- 构建类型选择
- 可执行程序管理
- CMake 项目调试

也可以直接在 Ubuntu 终端中安装这两个扩展。

```
code --install-extension ms-vscode.cpptools
code --install-extension ms-vscode.cmake-tools
```

现阶段安装以上两个开发扩展，以及可选的中文语言包即可。

暂时不需要安装 Code Runner 等一键运行扩展，方便在学习初期理解程序实际的编译与运行过程。

### 2.7.9 创建 C++ 学习目录

为了便于后续管理学习代码，可以在当前用户的主目录下建立专门的项目目录。

打开 Ubuntu 终端。

回到用户主目录。

```
cd ~
```

创建 C++ 学习目录。

```
mkdir -p cpp-learning
```

进入该目录。

```
cd cpp-learning
```

创建第一个 C++ 项目。

```
mkdir robot_demo
```

进入项目目录。

```
cd robot_demo
```

查看当前工作目录。

```
pwd
```

假设用户名为 `kun`，输出如下。

```
/home/kun/cpp-learning/robot_demo
```

使用 VS Code 打开当前项目。

```
code .
```

如果出现是否信任当前文件夹的提示，确认该目录是自己刚刚创建的目录后，选择信任。

后续可以按照以下方式组织学习目录。

| 目录                         | 用途             |
| ---------------------------- | ---------------- |
| `~/cpp-learning/`            | C++ 学习总目录   |
| `~/cpp-learning/robot_demo/` | 开发环境验证项目 |
| `~/cpp-learning/chapter03/`  | 第 3 章练习      |
| `~/cpp-learning/chapter04/`  | 第 4 章练习      |
| `~/cpp-learning/chapter05/`  | 第 5 章练习      |
| `~/cpp-learning/projects/`   | 综合实践项目     |

建议将自己的学习代码保存在用户主目录下，日常编写和编译程序不需要使用 `sudo`。

### 2.7.10 配置 C++ 智能提示环境

在 VS Code 中打开刚刚创建的 `robot_demo` 项目。

首先，在左侧资源管理器中单击“新建文件”，创建一个名为 `main.cpp` 的文件。

随后按下：

```
Ctrl + Shift + P
```

打开命令面板，输入：

```
C/C++: Edit Configurations (UI)
```

中文界面中可以搜索“编辑配置”。

进入配置界面后，主要检查以下选项。

| 配置项目          | 推荐配置                |
| ----------------- | ----------------------- |
| 配置名称          | Linux                   |
| Compiler path     | `/usr/bin/g++`          |
| IntelliSense mode | `linux-gcc-x64`         |
| C standard        | `c17`                   |
| C++ standard      | `c++17`                 |
| Include path      | `${workspaceFolder}/**` |

其中，编译器路径可以通过以下命令进行确认。

```
which g++
```

完成配置后，VS Code 可能会在当前项目目录下生成一个隐藏文件夹 `.vscode`，其中包含相应的配置文件。

例如 `c_cpp_properties.json`。

```
{
    "configurations": [
        {
            "name": "Linux",
            "includePath": [
                "${workspaceFolder}/**"
            ],
            "compilerPath": "/usr/bin/g++",
            "cStandard": "c17",
            "cppStandard": "c++17",
            "intelliSenseMode": "linux-gcc-x64"
        }
    ],
    "version": 4
}
```

如果扩展已经自动识别了正确的编译器和头文件路径，可以保留自动配置。

需要注意，`c_cpp_properties.json` 主要用于配置代码分析和智能提示。程序实际采用的编译标准仍然由编译命令或 CMake 项目配置决定。

### 2.7.11 VS Code 中常见的配置文件

| 配置文件                | 主要作用                     |
| ----------------------- | ---------------------------- |
| `settings.json`         | 编辑器及工作区设置           |
| `c_cpp_properties.json` | C/C++ 智能提示及代码分析配置 |
| `tasks.json`            | 配置编译等自动化任务         |
| `launch.json`           | 配置程序的运行与调试方式     |
| `CMakeLists.txt`        | 配置 CMake 项目的构建规则    |

前四个文件通常可以存放在项目的 `.vscode` 目录中。

对于简单的学习项目，无须在一开始就手动编写全部配置文件。

### 2.7.12 使用 VS Code 集成终端

在 VS Code 顶部菜单栏中选择：

**终端 → 新建终端**

也可以使用快捷键 `Ctrl + ``。

打开终端后，执行以下命令。

```
pwd
```

确认当前目录为：

```
/home/kun/cpp-learning/robot_demo
```

查看当前文件。

```
ls
```

此时应该可以看到刚刚创建的文件。

```
main.cpp
```

VS Code 中的集成终端与之前单独打开的 Ubuntu 终端一样，都可以使用 Bash 执行 Linux 命令。

------

## 2.8 开发环境的验证

开发工具安装完成之后，需要通过实际编写、编译、运行、调试和管理一个 C++ 程序，验证整个开发环境是否能够正常工作。

### 2.8.1 编写第一个 C++ 程序

在 VS Code 中打开 `main.cpp`，输入以下代码。

```
#include <iostream>

int main()
{
    std::cout << "Hello, World!" << std::endl;

    return 0;
}
```

按下 `Ctrl + S` 保存文件。

程序中各部分的含义如下。

| 代码                  | 含义                     |
| --------------------- | ------------------------ |
| `#include <iostream>` | 引入标准输入输出头文件   |
| `int main()`          | 定义程序的主函数         |
| `{}`                  | 定义函数体               |
| `std::cout`           | 标准输出流对象           |
| `<<`                  | 此处用于向输出流写入内容 |
| `std::endl`           | 输出换行并刷新输出流     |
| `return 0;`           | 表示程序正常结束         |

现阶段只需要对这些代码具有初步认识，具体语法将在后续章节中详细学习。

### 2.8.2 验证 g++ 编译器

在 VS Code 中打开集成终端。

检查当前目录。

```
pwd
```

检查源文件。

```
ls
```

执行编译命令。

```
g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
```

编译成功后，终端通常不会输出任何内容，而是重新显示命令提示符。

再次查看当前目录。

```
ls -l
```

示例输出。

```
-rwxr-xr-x 1 kun kun 33168 Dec 25 10:30 main
-rw-r--r-- 1 kun kun    98 Dec 25 10:29 main.cpp
```

其中，`main.cpp` 是源文件，`main` 是生成的可执行文件。

运行程序。

```
./main
```

预期输出。

```
Hello, World!
```

如果能够正常输出，说明 C++ 编译工具链和程序运行环境可以正常工作。

**演示：**

```
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ls
main.cpp
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ./main
Hello world!
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ll
total 48
drwxrwxr-x 3 kun kun  4096 Dec 26 18:51 ./
drwxrwxr-x 9 kun kun  4096 Dec 26 18:29 ../
drwxrwxr-x 2 kun kun  4096 Dec 26 18:44 .vscode/
-rwxrwxr-x 1 kun kun 31696 Dec 26 18:51 main*
-rw-rw-r-- 1 kun kun    96 Dec 26 18:49 main.cpp
```



### 2.8.3 查看生成的可执行文件

使用 Linux 中的 `file` 命令查看文件类型。

```
file main.cpp
```

可能输出：

```
main.cpp: C++ source, ASCII text
```

查看可执行文件。

```
file main
```

可能输出类似以下内容。

```
main: ELF 64-bit LSB pie executable, x86-64,
dynamically linked, with debug_info, not stripped
```

其中包含以下信息。

| 信息               | 含义                         |
| ------------------ | ---------------------------- |
| ELF                | Linux 下常见的可执行文件格式 |
| 64-bit             | 64 位程序                    |
| x86-64             | 目标处理器架构               |
| dynamically linked | 使用动态链接                 |
| with debug_info    | 包含调试信息                 |
| not stripped       | 未剥离相关符号信息           |

通过这个实验，可以进一步理解源代码文件与可执行文件的区别。

```bash
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ file main.cpp
main.cpp: C source, ASCII text
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ file main
main: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=cf35acdcac2c8c1379a10b82fb49ffa9e71386f8, for GNU/Linux 3.2.0, with debug_info, not stripped
```

### 2.8.4 验证源代码修改与重新编译

将 `main.cpp` 中的输出内容修改为：

```
#include <iostream>

int main()
{
    std::cout << "Hello, Robot!" << std::endl;

    return 0;
}
```

保存文件。

此时先不要重新编译，直接运行之前生成的可执行文件。

```
./main
```

输出仍然为：

```
Hello, World!
```

随后重新编译。

```
g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
```

再次运行。

```
./main
```

此时输出结果变为：

```
Hello, Robot!
```

通过这个实验，可以直观地理解 C++ 程序的开发流程。

**修改源代码 → 保存源文件 → 重新编译与链接 → 运行新的可执行文件。**



```
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ./main
Hello world!
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ./main
Hello Robot!
```



### 2.8.5 验证 GDB 调试器

接下来，将 `main.cpp` 中的内容替换为一个简单的机器人测距判断程序。

```
#include <iostream>

bool should_stop(int distance_cm)
{
    return distance_cm <= 30;
}

int main()
{
    int distance_cm = 30;

    if (should_stop(distance_cm))
    {
        std::cout << "STOP" << std::endl;
    }
    else
    {
        std::cout << "GO" << std::endl;
    }

    return 0;
}
```

该程序模拟机器人根据前方障碍物的距离决定是否停止。

| 障碍物距离 | 预期输出 |
| ---------- | -------- |
| 29 cm      | STOP     |
| 30 cm      | STOP     |
| 31 cm      | GO       |

这里的距离为模拟数据，程序只输出判断结果，不控制真实硬件。

#### 第一步：编译带有调试信息的程序

```
g++ -std=c++17 -Wall -Wextra -g -O0 main.cpp -o main
```

#### 第二步：启动 GDB

```
gdb ./main
```

进入调试环境后，将出现：

```
(gdb)
```

#### 第三步：设置断点

在 `should_stop()` 函数处设置断点。

```
break should_stop
```

#### 第四步：运行程序

```
run
```

程序运行到断点位置后暂停。

可能显示以下内容。

```
Breakpoint 1, should_stop (distance_cm=30) at main.cpp:5
5       return distance_cm <= 30;
```

#### 第五步：查看变量的值

```
print distance_cm
```

输出结果。

```
$1 = 30
```

查看条件表达式的结果。

```
print distance_cm <= 30
```

输出结果。

```
$2 = true
```

#### 第六步：查看调用栈

```
backtrace
```

可以看到当前程序经过 `main()` 函数调用了 `should_stop()` 函数。

#### 第七步：继续运行

```
continue
```

程序继续执行，并输出：

```
STOP
```

#### 第八步：退出 GDB

```
quit
```

如果能够完成上述操作，说明 GDB 调试器可以正常工作。

```bash
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ gdb ./main
GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1
Copyright (C) 2025 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.

For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from ./main...
(gdb) break should_stop
Breakpoint 1 at 0x1174: file main.cpp, line 4.
(gdb) run
Starting program: /home/kun/cpp-learning/chapter02/07_rebot_demo/main 

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) y
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, should_stop (distance_cm=30) at main.cpp:4
4	    return distance_cm <= 30;
(gdb) print distance_cm 
$1 = 30
(gdb) print distance_cm <= 30
$2 = true
(gdb) backtrace 
#0  should_stop (distance_cm=30) at main.cpp:4
#1  0x000055555555519a in main () at main.cpp:10
(gdb) continue 
Continuing.
STOP!!!
[Inferior 1 (process 7891) exited normally]
(gdb) quit

```

### 2.8.6 验证 Make 与 CMake

在当前项目中保留刚刚编写的机器人测距程序。

在 VS Code 左侧资源管理器中新建一个文件。

```
CMakeLists.txt
```

注意文件名称的大小写。

输入以下内容。

```
cmake_minimum_required(VERSION 3.16)

project(RobotDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(robot main.cpp)
```

保存文件。

#### 第一步：生成构建文件

在项目根目录中执行：

```
cmake -S . -B build-cli -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
```

其中，`-G "Unix Makefiles"` 明确指定使用 Make 作为底层构建工具，`Debug` 表示生成用于调试的构建配置。

配置成功后，终端通常会显示类似以下内容。

```
-- The CXX compiler identification is GNU
-- Configuring done
-- Generating done
-- Build files have been written to:
   /home/kun/cpp-learning/robot_demo/build-cli
```

查看构建目录。

```
ls build-cli
```

通常可以看到以下文件及目录。

```
CMakeCache.txt
CMakeFiles
Makefile
cmake_install.cmake
```

其中，`Makefile` 就是 CMake 自动生成的构建文件。

#### 第二步：使用 Make 构建项目

```
make -C build-cli
```

可能输出如下。

```
[ 50%] Building CXX object CMakeFiles/robot.dir/main.cpp.o
[100%] Linking CXX executable robot
[100%] Built target robot
```

也可以使用 CMake 提供的统一构建命令。

```
cmake --build build-cli
```

在当前配置下，两种方式都会使用 Make 进行构建。

#### 第三步：运行程序

```
./build-cli/robot
```

预期输出。

```
STOP
```

#### 第四步：验证增量构建

在没有修改任何源文件的情况下，再次执行以下命令。

```
cmake --build build-cli
```

通常会看到：

```
[100%] Built target robot
```

此时，Make 检查依赖关系之后发现不需要重新编译源文件。

随后将 `main.cpp` 中的距离修改为：

```
int distance_cm = 31;
```

保存并重新构建。

```
cmake --build build-cli
```

运行程序。

```
./build-cli/robot
```

预期输出。

```
GO
```

如果能够正常完成上述操作，说明 Make 和 CMake 可以正常工作。



```bash
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ cmake -S . -B build-cli -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
-- The CXX compiler identification is GNU 15.2.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (0.2s)
-- Generating done (0.0s)
-- Build files have been written to: /home/kun/cpp-learning/chapter02/07_rebot_demo/build-cli
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ls build-cli
CMakeCache.txt  CMakeFiles  Makefile  cmake_install.cmake
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ make -C build-cli
make: 进入目录“/home/kun/cpp-learning/chapter02/07_rebot_demo/build-cli”
[ 50%] Building CXX object CMakeFiles/robot.dir/main.cpp.o
[100%] Linking CXX executable robot
[100%] Built target robot
make: 离开目录“/home/kun/cpp-learning/chapter02/07_rebot_demo/build-cli”
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ./build-cli/robot
STOP!!!
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ cmake --build build-cli
[100%] Built target robot
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ cmake --build build-cli
[ 50%] Building CXX object CMakeFiles/robot.dir/main.cpp.o
[100%] Linking CXX executable robot
[100%] Built target robot
kun@ubuntu:~/cpp-learning/chapter02/07_rebot_demo$ ./build-cli/robot
NO!!!
```





### 2.8.7 验证 VS Code 图形化编译与调试

前面已经通过终端完成了编译、运行和调试。

接下来，通过 VS Code 的 CMake Tools 扩展完成相同的工作。

#### 第一步：选择编译工具链

按下：

```
Ctrl + Shift + P
```

搜索：

```
CMake: Select a Kit
```

选择系统中已经安装的 GCC 编译工具链。

例如：

```
GCC 13.x.x x86_64-linux-gnu
```

实际版本以当前计算机显示的结果为准。

#### 第二步：选择构建类型

打开命令面板，搜索：

```
CMake: Select Variant
```

选择：

```
Debug
```

CMake 常见的构建类型如下。

| 构建类型       | 主要用途                             |
| -------------- | ------------------------------------ |
| Debug          | 调试程序，通常包含调试信息并关闭优化 |
| Release        | 正式发布，通常启用较高等级的优化     |
| RelWithDebInfo | 启用优化并保留调试信息               |
| MinSizeRel     | 优先优化程序体积                     |

在学习阶段，主要使用 Debug 模式。

#### 第三步：配置项目

打开命令面板，搜索并执行：

```
CMake: Configure
```

CMake Tools 会根据当前项目中的 `CMakeLists.txt` 完成配置。

默认情况下，扩展通常会使用项目下的 `build` 目录，与之前手动创建的 `build-cli` 目录分开。

#### 第四步：构建项目

打开命令面板，搜索并执行：

```
CMake: Build
```

等待项目构建完成，检查输出窗口中是否存在错误。

#### 第五步：设置断点

打开 `main.cpp`。

找到以下语句。

```
return distance_cm <= 30;
```

在该行代码左侧的行号旁单击鼠标左键。

如果出现一个红色圆点，说明已经设置断点。

也可以将光标移动到该行，按下 `F9` 设置断点。

#### 第六步：启动调试

打开命令面板，搜索：

```
CMake: Debug Target
```

部分版本中显示为 `CMake: Debug`。

选择需要调试的目标程序 `robot`。

程序运行到断点后会自动暂停，此时可以在调试面板中查看变量、监视表达式和函数调用栈。[code.visualstudio.com](https://code.visualstudio.com/docs/cpp/cmake-linux?utm_source=chatgpt.com)

可以将鼠标移动到 `distance_cm` 上，查看变量当前的数值。

由于上一步已经将距离修改为 31，因此此时变量的值应为 31。

#### 第七步：使用调试快捷键

| 快捷键              | 作用               |
| ------------------- | ------------------ |
| `F5`                | 启动调试或继续运行 |
| `F9`                | 设置或取消断点     |
| `F10`               | 单步跳过           |
| `F11`               | 单步进入           |
| `Shift + F11`       | 跳出当前函数       |
| `Shift + F5`        | 停止调试           |
| `Ctrl + Shift + F5` | 调试过程中重新启动 |

如果可以正常设置断点、查看变量并单步运行，说明 VS Code 的图形化调试环境已经配置成功。

### 2.8.8 验证 Git 版本控制

返回项目根目录。

```
cd ~/cpp-learning/robot_demo
```

#### 第一步：初始化 Git 仓库

```
git init
```

查看当前目录中的所有文件。

```
ls -a
```

可以发现项目目录下新增了一个隐藏目录。

```
.git
```

该目录用于保存 Git 仓库的相关信息。

#### 第二步：创建 .gitignore 文件

项目中存在一些由编译器、构建工具和编辑器自动生成的文件，这些文件通常无须纳入版本管理。

在项目根目录中新建：

```
.gitignore
```

输入以下内容。

```
# Build directories
/build/
/build-cli/

# VS Code local settings
/.vscode/

# Executable files
/main
/robot
/a.out

# Intermediate files
*.o
*.ii
*.s
```

保存文件。

这样可以避免将当前练习项目中的构建产物和本地编辑器配置提交到 Git 仓库。

#### 第三步：查看仓库状态

```
git status
```

此时应该能够看到需要进行版本管理的文件。

```
.gitignore
CMakeLists.txt
main.cpp
```

#### 第四步：将文件加入暂存区

```
git add main.cpp CMakeLists.txt .gitignore
```

再次查看仓库状态。

```
git status
```

#### 第五步：提交第一个版本

```
git commit -m "完成第一个 C++ 机器人测距判断程序"
```

#### 第六步：查看提交历史

```
git log --oneline
```

示例输出。

```
a3f82d1 完成第一个 C++ 机器人测距判断程序
```

其中，前面的字符串是本次提交的缩写标识，每台计算机上实际生成的内容可能不同。

#### 第七步：查看代码修改

将程序中的距离由 31 修改为 29。

```
int distance_cm = 29;
```

保存文件并执行：

```
git diff
```

此时可以看到类似以下内容。

```
-    int distance_cm = 31;
+    int distance_cm = 29;
```

这说明 Git 已经能够正常识别源代码的修改。

重新构建并运行程序。

```
cmake --build build-cli
./build-cli/robot
```

预期输出。

```
STOP
```

确认结果正确后，可以提交第二个版本。

```
git add main.cpp
git commit -m "将模拟测距数据修改为29厘米"
```

再次查看提交历史。

```
git log --oneline
```

至此，Git 本地版本控制功能验证完成。

------

### 2.8.9 最终项目目录

完成上述所有操作之后，当前项目目录中可能包含以下内容。

| 文件或目录       | 作用                         | 是否需要纳入本例的 Git 管理 |
| ---------------- | ---------------------------- | --------------------------- |
| `.git/`          | Git 本地仓库                 | Git 自行管理                |
| `.vscode/`       | VS Code 本地配置             | 否                          |
| `build/`         | VS Code CMake Tools 构建目录 | 否                          |
| `build-cli/`     | 手动执行 CMake 的构建目录    | 否                          |
| `.gitignore`     | Git 忽略规则                 | 是                          |
| `CMakeLists.txt` | CMake 项目配置               | 是                          |
| `main.cpp`       | C++ 源文件                   | 是                          |
| `main`           | 手动使用 g++ 生成的程序      | 否                          |

需要特别注意，同一个项目现在可能存在多个可执行文件。

```
./main
./build-cli/robot
./build/robot
```

它们分别由不同的构建操作生成。修改源代码后，如果只重新构建了其中一个程序，其他可执行文件仍然可能保留旧版本的逻辑。

### 2.8.10 常见问题与解决方法

| 问题                                  | 可能原因                           | 解决方法                  |
| ------------------------------------- | ---------------------------------- | ------------------------- |
| `g++: command not found`              | 未安装编译器                       | 安装 `build-essential`    |
| `gdb: command not found`              | 未安装 GDB                         | 安装 `gdb`                |
| `cmake: command not found`            | 未安装 CMake                       | 安装 `cmake`              |
| `code: command not found`             | VS Code 未正确安装或命令路径不可用 | 检查安装结果及 `PATH`     |
| `main.cpp: No such file or directory` | 当前目录错误或文件名错误           | 使用 `pwd`、`ls` 检查     |
| `undefined reference`                 | 缺少实现文件或链接库               | 检查编译命令及链接配置    |
| `Permission denied`                   | 文件或目录权限不足                 | 使用 `ls -l` 检查权限     |
| `iostream` 出现红色波浪线             | 智能提示配置异常或缺少开发文件     | 检查编译器路径和开发包    |
| GDB 无法显示源代码                    | 缺少调试信息                       | 使用 `-g` 重新编译        |
| 断点无法生效                          | 调试目标错误或缺少调试信息         | 检查 Debug 配置和目标程序 |
| 修改代码后运行结果不变                | 没有重新构建或运行了旧程序         | 检查保存、构建和运行路径  |
| Git 提交失败并要求身份信息            | 未配置用户名和邮箱                 | 使用 `git config` 配置    |

------

### 2.8.11 开发环境验收清单

完成本章学习后，应当能够独立完成以下操作。

**基础环境**

- 查看 Ubuntu 操作系统版本和处理器架构。
- 使用 APT 安装开发工具。
- 查看开发工具的版本和安装位置。
- 理解 GCC、g++、GDB、Make、CMake 和 Git 的区别。

**编译与运行**

- 独立创建 C++ 源文件。
- 使用 g++ 编译 C++ 程序。
- 指定 C++17 语言标准。
- 在终端中运行可执行文件。
- 理解源代码与可执行文件的区别。

**程序调试**

- 使用 GDB 加载程序。
- 设置断点。
- 查看变量的值。
- 单步执行程序。
- 查看函数调用栈。

**项目构建**

- 创建简单的 `CMakeLists.txt`。
- 使用 CMake 生成构建文件。
- 使用 Make 或 CMake 构建项目。
- 理解增量构建的基本原理。

**开发工具**

- 安装并配置 VS Code。
- 使用 VS Code 打开项目目录。
- 使用集成终端。
- 使用图形化界面进行断点调试。
- 使用 Git 创建仓库并提交代码。

------

## 本章学习建议

考虑到你后续的目标是成为机器人软件开发工程师，我建议本章按照以下要求掌握。

| 章节                       | 掌握程度               | 建议学习时间 |
| -------------------------- | ---------------------- | ------------ |
| 2.1 C++ 开发环境的基本组成 | 理解                   | 30 分钟      |
| 2.2 GCC 与 g++             | 熟练使用基础命令       | 60 分钟      |
| 2.3 GDB 调试器             | 掌握基础调试           | 60 分钟      |
| 2.4 Make 与 CMake          | 理解原理，掌握基本操作 | 60 分钟      |
| 2.5 Git 版本控制工具       | 掌握本地版本管理       | 45 分钟      |
| 2.6 安装 Linux 开发工具    | 独立完成               | 30 分钟      |
| 2.7 VS Code 的安装与配置   | 独立完成               | 45 分钟      |
| 2.8 开发环境的验证         | 独立完成全部实验       | 120 分钟     |

总计约 **7.5 小时**，可以安排在 1～2 天内完成。

GDB、CMake 和 Git 后续都值得单独安排专门的章节深入学习，现阶段掌握基础使用方法即可。

**本章最终的验收标准，是给你一台刚刚安装好 Ubuntu 的电脑，你能够独立搭建 C++ 开发环境，从空文件夹开始创建一个项目，完成编译、运行、调试和版本提交，并且知道每一步为什么这样做。**