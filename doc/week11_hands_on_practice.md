# 第 11 周手把手练习：最简燃烧模型

这一周开始把“热”与“化学反应”耦合起来，但仍然保持模型很小，便于你看懂每一项变量在做什么。

## 这一周你要学什么

1. 燃烧不是单纯升温，而是反应放热推动温度继续升高。
2. Arrhenius 关系会让反应对温度非常敏感。
3. 冷却项会和放热项竞争，决定系统是缓慢升温还是快速失控。

## 本周核心方程

反应速率：

`w = A * exp(-Ea / (R * T)) * Y`

燃料消耗：

`dY/dt = -w`

温度变化：

`dT/dt = (Q_release / cp) * w - cooling_rate * (T - T_ambient)`

## 程序里的 3 个案例

1. `low-temperature heating, no ignition`
2. `moderate ignition and heat release`
3. `stronger ignition with weaker cooling`

## 你要观察什么

1. 初始温度较低时，反应很慢，温度曲线接近平缓。
2. 初始温度提高后，反应速率上升，温度会明显抬升。
3. 冷却减弱后，峰值温度更高，燃料消耗更快。

## 本周练习

1. 把初始温度改成 480 K、620 K、720 K，对比反应是否被触发。
2. 把 cooling_rate 改大一倍，观察峰值温度是否下降。
3. 把 activation_energy 改大，看看反应是否更难点燃。