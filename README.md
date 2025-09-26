# Storage Optimization Based on Huawei Cloud

## 项目简介

本项目为2025华为软件精英挑战赛复赛项目，专注于基于华为云的存储优化算法设计与实现。

## 项目结构

```
├── include/                 # 头文件目录
├── src/                    # 源代码目录
├── demos/                  # 示例代码
│   ├── c/                  # C语言示例
│   ├── cpp/                # C++示例
│   ├── java/               # Java示例
│   └── python/             # Python示例
├── code_craft_2025/        # 可执行文件
├── interactor/             # 交互器
├── 软挑绘图/                # 数据分析和可视化工具
├── main.cpp               # 主程序入口
├── CMakeLists.txt         # CMake构建配置
└── run.py                 # 运行脚本
```

## 编译与运行

### 使用CMake编译

```bash
mkdir build
cd build
cmake ..
make
```

### 使用g++直接编译

```bash
g++ -o code_craft main.cpp src/*.cpp -Iinclude
```

### 使用Python脚本运行

```bash
python run.py
```

## 主要功能模块

- **存储单元管理**: StorageUnit, Disk, Partition
- **请求处理**: ReadRequest, WriteRequest, DeleteRequest  
- **策略优化**: ReadStrategy, 垃圾回收策略
- **服务器管理**: Server, ReplicaInfo
- **性能监控**: 各类事件输入输出处理

## 开发环境

- 编程语言: C++
- 构建系统: CMake
- 编译器: g++ (MinGW-w64)
- 操作系统: Windows/Linux/macOS

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。

## 许可证

本项目仅用于学习和竞赛目的。