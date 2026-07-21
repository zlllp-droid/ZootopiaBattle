# 🐇🦊 ZootopiaBattle

> 2D 俯视角生存射击游戏 | Qt 6 + C++17

## 📖 简介

ZootopiaBattle 是一款以动物角色为主题的 2D 俯视角生存射击游戏。玩家操控角色在场景中移动，射击不断生成的敌人，拾取道具强化自身，坚持存活到游戏结束即为胜利。

## 🎮 玩法

- **移动**：键盘控制角色移动
- **射击**：自动/手动发射子弹消灭敌人
- **道具系统**：击杀敌人掉落道具，拾取后获得属性加成（射速、伤害等）
- **积分系统**：击杀敌人获得分数，游戏结束后显示排行榜
- **多种敌人**：虫型、奇美拉型、大型Boss、气泡型等多种敌人类型

## 🛠 技术栈

| 类别 | 技术 |
|------|------|
| 语言 | C++17 |
| 框架 | Qt 6 |
| 构建 | qmake |
| 图形 | QGraphicsView / QGraphicsScene |
| 音频 | Qt Multimedia |
| 资源管理 | Qt Resource System (.qrc) |

## 📂 项目结构

```
├── main.cpp              # 程序入口
├── gamewidget.cpp/.h     # 游戏主窗口（核心调度）
├── player.cpp/.h         # 玩家类
├── bullet.cpp/.h         # 子弹类
├── playerbullet.cpp/.h   # 玩家子弹
├── enemybase.cpp/.h      # 敌人基类
├── enemyinsect.cpp/.h    # 虫型敌人
├── enemychimera.cpp/.h   # 奇美拉型敌人
├── enemybig.cpp/.h       # Boss型敌人
├── enemybubble.cpp/.h    # 气泡型敌人
├── enemybullet.cpp/.h    # 敌人子弹
├── expball.cpp/.h        # 经验/道具球
├── gamecontrol.cpp/.h    # 游戏控制器
├── itemchoose.cpp/.h     # 道具选择界面
├── scoredialog.cpp/.h    # 计分对话框
├── scoremanager.cpp/.h   # 分数管理器
├── mybutton.cpp/.h       # 自定义按钮
├── mygraphicsview.cpp/.h # 自定义图形视图
├── img/                  # 图片资源
├── sounds/               # 音效资源
└── ZootopiaBattle.pro    # Qt 项目文件
```

## 🔧 构建与运行

### 环境要求
- Qt 6.x
- C++17 编译器（GCC / MSVC / Clang）
- qmake

### 编译
```bash
qmake ZootopiaBattle.pro
make
```

### 运行
```bash
./ZootopiaBattle
```

或在 Qt Creator 中直接打开 `ZootopiaBattle.pro` 运行。

## 📝 开发日志

- **2026.06** — V1.0 完成，包含完整的敌人系统、道具系统、积分排行榜、音效

## 👤 作者

zdn

## 📄 许可

本项目仅用于学习和展示目的。
