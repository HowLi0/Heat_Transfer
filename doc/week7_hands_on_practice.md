# 第 7 周手把手练习版：导热 + 对流/简化辐射边界

这一周你要把“固体内部导热”和“表面对流散热 + 辐射散热”连起来。

## 物理图景

- 左边：固定高温边界。
- 中间：固体内部靠导热传热。
- 右边：表面与环境通过对流换热，并可叠加简化辐射换热。

## 本周核心公式

导热热阻：

`R_cond = L / (k * A)`

对流热阻：

`R_conv = 1 / (h * A)`

线性化辐射换热系数：

`h_rad = 4 * epsilon * sigma * T_ref^3`

边界总换热系数：

`h_total = h_conv + h_rad`

等效环境温度：

`T_eff = (h_conv*T_air + h_rad*T_sur) / h_total`

边界热阻：

`R_boundary = 1 / (h_total * A)`

总热阻：

`R_total = R_cond + R_boundary`

总热流：

`Q = (T_left - T_eff) / R_total`

表面温度：

`T_surface = T_eff + Q * R_boundary`

## 程序里的 3 个案例

1. `convection only`
2. `convection + moderate radiation`
3. `convection + strong radiation`

## 你要观察什么

1. 加入辐射后，`h_total` 变大，通常总热流会增大。
2. 辐射越强（发射率越高、参考温度越高），`h_rad` 越大。
3. `T_eff` 会影响表面温度和边界传热强度。

## 本周练习

1. 对比 3 个案例的 `heat_flux`。
2. 对比 3 个案例的 `h_rad`、`h_total`。
3. 对比 3 个案例的 `surface_temperature`，解释辐射为什么改变边界散热能力。
