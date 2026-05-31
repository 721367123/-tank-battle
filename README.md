#项目名称
坦克大战tank battle

##简介
一款基于Raylib的3D坦克对战游戏，支持不同难度，多关卡挑战

##编译运行
g++ -std=c++11 -O2 -Wno-narrowing -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp game.cpp tank.cpp bullet.cpp -o tank_game.exe -lraylib -lopengl32 -lgdi32 -lwinmm

###环境要求
Cmake>=3.0

操作说明：
WASD：上下左右移动坦克
Q：开启坦克护盾
空格：发射子弹

功能列表：
基础射击
多关卡挑战

开发团队
夏垚垚：游戏逻辑、碰撞检测
方天朗：粒子特效、多关卡设计

AI使用记录
使用deepseek生成了坦克和子弹的碰撞逻辑以及地图设计