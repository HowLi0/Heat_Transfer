# C++ 教学版代码逐段讲解

本文对应工程中的每个文件，按“从上到下”顺序解释每一段代码做什么、为什么这么写。

## 1. 构建文件

文件：`CMakeLists.txt`

1. `cmake_minimum_required(VERSION 3.20)`
   - 指定最低 CMake 版本，避免旧版本行为不一致。
2. `project(heat_transfer_solver ... LANGUAGES CXX)`
   - 定义项目名和语言，告诉 CMake 这是 C++ 项目。
3. `set(CMAKE_CXX_STANDARD 17)`
   - 使用 C++17，确保语法和库可用。
4. `add_executable(...)`
   - 把 `main.cpp`、`Heat1DProblem.cpp`、`TridiagonalSolver.cpp` 编译成一个可执行程序。
5. `target_include_directories(... include)`
   - 让编译器能找到 `include/` 下的头文件。

## 2. 参数与求解器接口

文件：`include/Heat1DProblem.h`

1. `struct Heat1DConfig`
   - 集中保存所有输入参数，避免参数散落在代码里。
2. `length`
   - 一维计算域长度，单位米。
3. `thermal_conductivity, density, specific_heat`
   - 分别是导热系数、密度、比热容，用来计算热扩散率。
4. `left_temperature, right_temperature`
   - 两端固定温度边界。
5. `initial_temperature`
   - 初始时刻整根杆的温度。
6. `time_step, final_time`
   - 时间推进步长和总仿真时间。
7. `node_count`
   - 空间离散节点数，包含两端边界点。
8. `class Heat1DProblem`
   - 封装了“初始化 -> 时间推进 -> 输出结果”的完整流程。
9. `run()`
   - 运行时间循环。
10. `save_profile_csv(...)`
   - 把最终温度分布导出到 CSV。
11. `step_explicit()`
   - 显式有限差分核心算法。
12. `alpha()`
   - 计算热扩散率，公式是 `k/(rho*cp)`。

## 3. 三对角解法接口

文件：`include/TridiagonalSolver.h`

1. `class TridiagonalSolver`
   - 准备给后续隐式格式使用的线性方程组求解器。
2. `solve(lower, diagonal, upper, rhs)`
   - 传入三对角矩阵的三条对角线和右端项，返回解向量。

## 4. 热传导实现

文件：`src/Heat1DProblem.cpp`

1. 构造函数
   - `validate_config()`：先防止非法参数。
   - `node_spacing_ = L/(N-1)`：得到均匀网格步长。
   - `initialize_temperature()`：建立初始温度场。
2. `validate_config()`
   - 对几何、材料和离散参数做基本检查。这样出错时会更早、更明确。
3. `alpha()`
   - 返回热扩散率，数值越大，热扩散越快。
4. `initialize_temperature()`
   - 先把所有节点设为初始温度，再单独覆盖左右边界。
5. `step_explicit()`
   - 先计算稳定参数 `r = alpha*dt/dx^2`。
   - 如果 `r > 0.5`，显式格式可能发散，所以直接抛错阻止错误结果。
   - 用公式
     `T_i^(n+1)=T_i^n+r*(T_(i+1)^n-2T_i^n+T_(i-1)^n)`
     更新内部节点。
   - 最后重新施加边界温度。
6. `run()`
   - 不断调用 `step_explicit()`，直到到达结束时间。
7. `save_profile_csv()`
   - 输出两列：`x` 和 `temperature`，用于 Excel 或 Python 画图。

## 5. 三对角解法实现

文件：`src/TridiagonalSolver.cpp`

1. 参数检查
   - 所有数组长度必须一致。
2. 前向消元
   - 计算修正系数 `c_prime` 和 `d_prime`。
3. 回代
   - 从最后一个节点往前恢复全部未知量。
4. 用途说明
   - 当前显式求解器还没用到它，但第 6 周做隐式法时就会直接接上。

## 6. 程序入口

文件：`src/main.cpp`

1. 组装 `Heat1DConfig`
   - 设置几何、材料、边界、初值和时间参数。
2. `Heat1DProblem problem(config)`
   - 创建模型对象。
3. `problem.run()`
   - 启动求解。
4. `save_profile_csv("output.csv")`
   - 写出结果文件。
5. `try/catch`
   - 捕获异常并输出可读错误信息，防止程序直接崩溃。
