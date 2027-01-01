# 五子棋神经网络

离线运行的五子棋神经网络，C++03 写成，不依赖第三方库。

## 文件

- `nn.h`：网络结构（450-256-256-225，ReLU、softmax），梯度自检，权重读写 `nn.w`
- `train.h`：自对弈训练，胜方每步 +lr、负方每步 −lr，并与随机、贪心、AB2、AB3 评估
- `legal.h`：合法性训练，只练“首选别踩已占格”
- `foe.h`：贪心和 Alpha-beta 2/3 层对手
- `play.cpp`：终端人机对弈，人执黑先行
- `cycle.cpp`：训练入口，按周期先 legal 后 train，日志写到 `nn_log.csv`
- `board.html`：读取 `nn_log.csv` 画训练曲线

## 编译运行

Windows 下用 Dev-C++ 或 MinGW g++ 编译 `cycle.cpp` 和 `play.cpp`（用到 `conio.h`）。先运行 cycle 训练生成 `nn.w`，再运行 play 对弈。权重 `nn.w`、日志 `nn_log.csv` 和曲线图片没有放进仓库。
