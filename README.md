<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/batterysentinel-wordmark-dark@2x.png">
    <source media="(prefers-color-scheme: light)" srcset="assets/batterysentinel-wordmark-light@2x.png">
    <img alt="BatterySentinel" src="assets/batterysentinel-wordmark-dark@2x.png" width="320">
  </picture>
</p>

<h3 align="center">电量哨兵 BatterySentinel v1.3.0 · by Leo (LYZ)</h3>

<p align="center">
  Windows 11 无线外设电量监控小工具：鼠标 / 键盘 / 耳机 / 手柄电量常驻系统托盘与任务栏
</p>

<p align="center">
  <img alt="License GPL-3.0" src="https://img.shields.io/badge/license-GPL--3.0-007EC6">
  <img alt="Platform Windows 11" src="https://img.shields.io/badge/platform-Windows%2011-007EC6">
  <img alt="Idle CPU 0%" src="https://img.shields.io/badge/CPU-0%25-44CC11">
  <img alt="Idle RAM <5MB" src="https://img.shields.io/badge/Idle_RAM-%3C5MB-6366F1">
</p>

---

## 这是什么

个人定制分支，基于 [Octans](https://github.com/s0ng1v/Octans)（GPL-3.0）改名、换图标、替换品牌几何而成，
按个人使用需求做了功能裁剪与增强。**不含自动更新服务**。

### 当前功能（v1.3.0）

| 功能 | 说明 |
|---|---|
| 电量常驻 | 托盘图标 + 任务栏胶囊，支持 2.4G / 蓝牙 / 有线，多设备卡片 |
| 全局低电量提示 | 总开关 + 10/20/30/40/50/60 六档阈值，5% 迟滞防抖 |
| 充满电提醒 | 独立开关；**设备处于充电状态且电量到 100%** 时提醒一次 |
| 达尔优 COOL98 | 修复电量误读（静态帧被当成电量）与误报“充电中”，真机复测 81% 放电中 |
| 通知方式 | 仅托盘气泡 / 仅通知中心 / 两者同时（低电量与充满电共用） |
| 开机自启 | 当前用户计划任务，免管理员、不弹 UAC |
| 已移除 | AI 适配助手、工单反馈、自动检查更新 |

### 品牌

LOGO 为 **「LYZ · Leo 哨兵徽记」**：盾牌（Sentinel）+ 电池框（Battery）+ **L** 字母（Leo / LYZ 共用首字母，
横笔末端斜切读作 Z）+ 闪电（充电能量，两股分叉读作 Y）。相关实现见 `ui/ui_brand.cpp` 与 `assets/`。

## 下载

| 交付物 | 路径 |
|---|---|
| 安装包（带卸载） | [`release/BatterySentinel-Setup-v1.3.0.exe`](release/BatterySentinel-Setup-v1.3.0.exe) |
| 便携版主程序 | [`release/便携版/BatterySentinel.exe`](release/便携版/BatterySentinel.exe) |
| 命令行诊断工具 | [`release/便携版/batterysentinel-cli.exe`](release/便携版/batterysentinel-cli.exe) |
| 交付说明 / 哈希 | [`release/README.md`](release/README.md) |
| 品牌预览 | [`release/品牌预览/`](release/品牌预览/) |

安装包为 Inno Setup 6 制作：安装向导、开机自启（可选）、开始菜单含**卸载入口**，免管理员（`PrivilegesRequired=lowest`）。

## 构建

```powershell
# 编译 + 运行全部单元测试（7667 协议 + 284 扫描 + 19 更新器 + 22 充满电断言）
powershell -ExecutionPolicy Bypass -File .\build.ps1

# 打包安装包（输出 dist\BatterySentinel-Setup-v1.3.0.exe）
powershell -ExecutionPolicy Bypass -File .\installer\package.ps1 -AllowMissingFont
```

工具链：LLVM-MinGW (UCRT)、Inno Setup 6。产物零非系统 DLL 依赖、零网络 DLL。

## 目录结构

```
core/        HID 枚举、蓝牙、BLE、XInput、热插拔（C11）
engine/      多厂商协议引擎 + 品牌协议表 + 合并去重（C11）
ui/          原生 Win32 / Direct2D 界面、托盘、任务栏、Toast 通知（C++17）
app/         主程序入口 + 资源脚本
cli/         无头命令行工具（诊断 / 抓包 / 规则测试）
include/     C ABI 头文件 + 版本头
assets/      品牌图标、字标、SVG / PNG / ICO
installer/   Inno Setup 脚本 + 打包脚本
tests/       单元测试
docs/        外设支持清单、回归台账、上游原始 README
release/     当前版本安装包、便携版与说明
```

## 许可证与归属

- 源码遵循 [GNU General Public License v3.0](LICENSE)。
- 版权归原作者 `s0ng1v` 所有；本分支为个人私有定制，未使用原项目商标与更新服务。
- 品牌与美术资产不适用 GPL-3.0，详见 [TRADEMARK.md](TRADEMARK.md)。
- 上游原始文档保留在 [`docs/upstream-README.md`](docs/upstream-README.md) / [`docs/upstream-README_EN.md`](docs/upstream-README_EN.md)。
