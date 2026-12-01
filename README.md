<div align="center">

# 2Player-TdGame

一款由键盘与鼠标玩家共同守卫基地的本地双人协作塔防游戏。

[![GitHub Stars](https://img.shields.io/github/stars/HHN224/2Player-TdGame?style=for-the-badge)](https://github.com/HHN224/2Player-TdGame/stargazers)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/20)
[![SDL2](https://img.shields.io/badge/SDL-2-173B5E?style=for-the-badge&logo=sdl&logoColor=white)](https://www.libsdl.org/)
[![Windows](https://img.shields.io/badge/platform-Windows-0078D4?style=for-the-badge&logo=windows11&logoColor=white)](https://www.microsoft.com/windows)

</div>

## 这是什么？

2Player-TdGame 是一款使用 C++20 与 SDL2 构建的 Windows 塔防游戏。鼠标玩家负责布置和升级防御塔，键盘玩家控制英雄移动并施放技能；两名玩家需要共享金币、抵御连续波次，并在基地生命耗尽前消灭所有敌人。

## 游戏画面

<div align="center">

<img src="docs/screenshots/gameplay-overview.png" alt="2Player-TdGame 完整游戏地图与状态栏" width="100%" />

<sub>完整地图、基地、英雄与状态栏</sub>

<br /><br />

<img src="docs/screenshots/tower-placement.png" alt="战斗中打开建塔面板并预览防御塔攻击范围" width="100%" />

<sub>迎击敌人时选择防御塔，并实时预览攻击范围</sub>

</div>

## 游戏特色

- 本地双人协作：键盘控制英雄，鼠标管理塔防
- 3 类防御塔：弓箭手、斧手与枪手
- 13 类敌人：史莱姆、裂变史莱姆、疾行史莱姆、史莱姆王、堡垒史莱姆、骷髅、再生骷髅、铁甲骷髅、哥布林、狂暴哥布林、影魔哥布林、哥布林祭司与暗祭司
- 波次、金币、掉落、塔升级与基地生命系统
- 波次提示、空格暂停，以及 1/2/3 倍速
- 右键卖塔，并用金币修复基地生命
- 可通过 JSON 和 CSV 调整数值、波次与地图
- 基于 SDL2 的精灵动画、音效、背景音乐与 60 FPS 游戏循环

## 快速开始

### 直接运行

项目已包含 Windows x64 可执行文件和运行时依赖：

```powershell
git clone https://github.com/HHN224/2Player-TdGame.git
cd .\2Player-TdGame\TdGame
.\TdGame.exe
```

> [!IMPORTANT]
> 请从 `TdGame` 目录启动程序。游戏使用相对路径读取 `config.json`、`level.json`、`map.csv` 和 `resources/`。

### 从源码构建

准备以下环境：

- Windows 10 或 Windows 11
- Visual Studio，并安装“使用 C++ 的桌面开发”工作负载
- MSVC v145 工具集与 Windows 10 SDK

依赖头文件、库文件和 x64 DLL 已包含在 `thirdparty/` 中。使用 Visual Studio 打开 `TdGame/TdGame.vcxproj`，选择 `Release | x64` 后构建；也可以在 Developer PowerShell 中运行：

```powershell
msbuild .\TdGame\TdGame.vcxproj /p:Configuration=Release /p:Platform=x64
cd .\TdGame
.\x64\Release\TdGame.exe
```

如果本机没有 v145 工具集，请先在 Visual Studio 中将项目重定向到已安装的 MSVC 工具集。当前项目只有 `Release | x64` 配置完整声明了 SDL2 的包含目录和链接库。

## 操作方式

| 玩家 | 输入 | 操作 |
| --- | --- | --- |
| 开局 | <kbd>W</kbd> <kbd>S</kbd> 或 <kbd>↑</kbd> <kbd>↓</kbd> | 选择地图 |
| 开局 | <kbd>Enter</kbd> 、鼠标再点一次，或 <kbd>1</kbd> 到 <kbd>6</kbd> | 进入选中的地图，数字键会直接开始 |
| 英雄玩家 | <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> | 移动英雄 |
| 英雄玩家 | <kbd>J</kbd> | 向当前朝向释放闪击 |
| 英雄玩家 | <kbd>K</kbd> | 消耗满额能量释放冲击并减速敌人 |
| 双方 | <kbd>Space</kbd> | 暂停或继续，暂停时仍可建塔 |
| 双方 | <kbd>1</kbd> <kbd>2</kbd> <kbd>3</kbd> | 将游戏速度调到 1 倍、2 倍或 3 倍 |
| 双方 | <kbd>R</kbd> | 花费 50 金币，为基地恢复 1 点生命 |
| 双方 | <kbd>N</kbd> | 倒计时期间提前放出下一波，按剩余秒数获得金币 |
| 双方 | <kbd>F</kbd> | 切换防御塔瞄准：最前、殿后、最厚 |
| 塔防玩家 | 鼠标左键点击空地 | 打开建塔面板 |
| 塔防玩家 | 鼠标右键点击防御塔 | 卖掉该塔，返还当前建造价的 60% |
| 塔防玩家 | 鼠标移动并点击面板选项 | 选择弓箭手、斧手或枪手 |
| 塔防玩家 | 鼠标左键点击基地 | 打开防御塔升级面板 |

进入游戏前先选地图。六张图共用同一套敌人波次，差别在路线：平原双径是原来的图，外环绕得更远，窄谷几乎是两条直道，蛇行要来回折返，断桥把两条长路收成基地前的同一座桥，双钩则是左右各自绕一大圈再钩向基地。开局有 60 金币和 7 点基地生命，防御塔更贵，清波奖励也更少。橙色疾行史莱姆和紫色影魔哥布林都很快，漏进去各扣 2 点生命。更大的琥珀色裂变史莱姆从第 4 波开始出现，漏进去扣 2 点；把它打死会在原地裂成两只普通史莱姆，沿着剩下的路继续走。放它进家不会裂开。浅绿色再生骷髅从第 5 波开始出现，每隔两秒给自己回复 8 点生命，漏进去扣 2 点。把它单独留给一座塔会磨很久，集火才能压过回复。浅红色狂暴哥布林从第 6 波开始出现，血量掉到一半以下会突然加速，漏进去扣 2 点。最好在它狂暴之前打死。青灰色铁甲骷髅减免一半伤害，暗红堡垒史莱姆更厚，这两种漏进基地都扣 3 点。洋红暗祭司比普通祭司治疗更快，留着它会把一整队抬回去。影魔哥布林从第 5 波开始穿插，堡垒史莱姆在第 9 波压上来，第 10 波是全部兵种一起围攻。基地掉血后状态栏会出现 `R50`。波次倒计时时会出现 `N+` 和能拿到的金币，按下就会立刻开战。按 `F` 可以让所有防御塔改打离基地最近的、最后面的，或血最多的敌人，状态栏会显示当前瞄准。守住全部 10 波即可获胜。

## 配置

无需重新编译即可调整主要关卡内容：

| 文件 | 用途 |
| --- | --- |
| [`TdGame/config.json`](TdGame/config.json) | 窗口尺寸、英雄、塔与敌人的数值 |
| [`TdGame/level.json`](TdGame/level.json) | 波次间隔、奖励、生成点与敌人编排 |
| [`TdGame/map.csv`](TdGame/map.csv) | 平原双径，原来的地图 |
| [`TdGame/maps/`](TdGame/maps) | 外环、窄谷、蛇行、断桥、双钩。格子格式和 `map.csv` 相同，出生点仍然是 1 和 2 |

修改前建议保留一份原始文件，并确保 JSON 语法和地图标记仍符合加载器预期。

## 项目结构

```text
.
├── docs/
│   └── screenshots/        # README 使用的实机游戏截图
├── TdGame/
│   ├── resources/          # 精灵、界面、字体、音乐与音效
│   ├── x64/Release/        # 已有的 Release 构建产物
│   ├── config.json         # 游戏数值配置
│   ├── level.json          # 敌人波次配置
│   ├── main.cpp            # 程序入口
│   ├── map.csv             # 地图数据
│   └── TdGame.vcxproj      # Visual Studio C++ 项目
├── thirdparty/
│   ├── cJSON/
│   ├── SDL2/
│   ├── SDL2_gfx/
│   ├── SDL2_image/
│   ├── SDL2_mixer/
│   └── SDL2_ttf/
└── .gitattributes
```

## 技术栈

- C++20
- SDL2、SDL2_image、SDL2_mixer、SDL2_ttf、SDL2_gfx
- cJSON
- Visual Studio / MSVC

## 参与贡献

欢迎提交 Issue 或 Pull Request。建议在提交前：

1. 从 `main` 创建功能分支。
2. 使用 `Release | x64` 构建并运行游戏。
3. 确认资源、配置文件和 DLL 可从 `TdGame` 工作目录正常加载。
4. 在 Pull Request 中说明改动内容和验证方式。

<a href="https://github.com/HHN224/2Player-TdGame/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=HHN224/2Player-TdGame" alt="项目贡献者" />
</a>

---

<div align="center">

[![Star History Chart](https://api.star-history.com/svg?repos=HHN224/2Player-TdGame&type=Date)](https://star-history.com/#HHN224/2Player-TdGame&Date)

</div>
