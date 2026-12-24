# 电量哨兵 BatterySentinel v1.3.0

Windows 11 无线外设电量监控小工具：把鼠标 / 键盘 / 耳机 / 手柄的剩余电量常驻显示在系统托盘与任务栏。

基于 Octans（GPL-3.0）定制的**独立品牌分支**：已改名、换图标、替换品牌几何，源码与许可证继承 GPL-3.0。按个人使用需求做了功能裁剪：**移除 AI 适配助手、工单功能、自动检查更新**，新增**全局低电量提示**；v1.1.1 修复了达尔优 COOL98 键盘被误判为鼠标的问题；v1.2.0 新增**通知中心（Toast）提示**与**通知方式三选一配置**；v1.2.1 修复了**雷蛇 HyperPolling 接收器 + 同一鼠标 USB 充电时重复显示两张卡**的问题；v1.3.0 新增**充满电提醒**（独立开关，与低电量共用通知方式），并完成**品牌焕新**：关于窗口作者改为 **Leo**，LOGO 重新设计为「盾牌 + 电池框 + L 字母 + 闪电」的 **LYZ · Leo 哨兵徽记**。

---

## 一、版本更新内容

| 项目 | 变化 |
|---|---|
| 电量提示 | 新增**全局统一**的低电量提示：一个总开关 + 六档阈值（10% / 20% / 30% / 40% / 50% / 60%），对所有外设生效；带 5% 迟滞，避免临界值反复弹窗；配置写入 `config.ini` 持久保存 |
| AI 适配助手 | 已移除：设置入口、源码编译引用、UI 调用全部删除 |
| 工单功能 | 已移除：设置入口、反馈发送模块、demo 参数全部删除 |
| 诊断功能 | **保留**：诊断报告仍可生成并手动复制到剪贴板，不再依赖反馈模块 |
| 自动检查更新 | 已取消：设置页开关移除、后台检查线程早退、网络请求在最终构建中编译为空操作；二进制中无 `winhttp` / `atomgit.com` / `issues/new` / `CheckForUpdates` 字符串（保留的 `github.com` 仅用于“关于”窗口打开项目主页） |
| 关于窗口更新按钮 | 已移除：主按钮改为“关闭”，说明文字改为“私人版本，无更新功能”，不再触发任何检查或下载 |
| 显示样式（全局） | 四个样式名改为中文：**电量哨兵 / 星云 / 脉冲 / 类星** |
| **v1.1.1 设备识别修复** | 达尔优 COOL98（`260D:0042`）此前被通用 `260D` 通配条目判为鼠标、且只显示接收器名 `USB 2.4G Receiver`；现按精确 PID 绑定为键盘，型号名固定为 `Dareu COOL98`，电量读取（78%）不变。雷蛇炼狱蝰蛇 V3 识别不受影响 |
| **v1.2.0 通知中心提示** | 新增 Windows 通知中心（Toast）通知：低电量时在系统通知中心留下可回看条目，不再只是托盘一闪而过的气泡。基于系统 WinRT COM ABI 实现（`api-ms-win-core-winrt-*.dll`），无 C++/WinRT、无第三方运行库、无网络访问 |
| **v1.2.0 通知方式配置** | 全局设置新增"通知方式"下拉，三选一：**仅托盘气泡 / 仅通知中心 / 托盘 + 通知中心**（默认后者），写入 `config.ini` 的 `General\NotifyMode` 持久保存。标题与正文做 XML 转义，设备名含 `<>&` 也不会破坏通知 |
| **v1.2.1 雷蛇充电去重** | `1532:00B3`（Razer HyperPolling Wireless Dongle）是通用接收器，此前只带接收器名，与同批 `1532:00B6`（Razer DeathAdder V3 Pro 有线充电）被判为两个设备。现仅当同批恰好有一只通电的 Razer 有线鼠标、且无其他具名 Razer 无线设备时，让接收器读数采用该型号名，两路读数归一为**一张卡**（显示 2.4G + 保留充电/满电状态）。拔线后不受影响，两只 Razer 设备共存时不会误合并 |
| **v1.3.0 充满电提醒** | 全局设置新增**充满电提醒**独立开关（默认开启，`config.ini` 的 `General\FullAlertEnabled` 持久保存）。触发条件为**设备处于充电状态（`CHARGING`）且电量达到 100%**：充满只按 `battery_percent >= 100` 判定（不依赖 `PWR_FULL`，接收器常常不报满电状态），但仍要求正在充电，因此拔线后的 100% 放电状态、未知状态、`PWR_FULL` 状态都不会误报。边沿触发：本轮会话需先观测到"充电中且 <100%"再到达"充电中 100%"，启动时已插线且满电不补发，持续满电不重复弹窗，拔线掉电后重新充满可再次提醒。多台设备同时充满时自动合并为一条通知 |
| **v1.3.0 品牌焕新（作者 + LOGO）** | 关于窗口元信息由“作者 BatterySentinel”改为 **作者 Leo**（六语言同步）。LOGO 重新设计为 **LYZ · Leo 哨兵徽记**：盾牌（Sentinel 守护）+ 电池框（Battery 电量）+ **L 字母**（Leo / LYZ 共用首字母，横笔末端斜切形成 **Z** 的折线）+ **闪电**（充电能量，两股分叉形成 **Y**）。关于窗口、面板空态、面板头部字标、托盘单色徽记、EXE/安装包图标（7 分辨率 ICO）与全部 SVG/PNG 资源统一为新设计。应用内“关于”窗口的项目主页链接已指向 `https://github.com/lyz97644/BatterySentinel`（公开仓库）。面板头部字标按反馈调过比例：**盾牌占满 24 DIP 高度**（更醒目），`LYZ` 字母高度由约 15 DIP 缩到约 11 DIP 并垂直居中，字标总宽由 76 DIP 收到 64 DIP |
| **v1.3.0 达尔优 COOL98 电量修复** | 真机反馈：未充电却显示 25% 且误报“充电中”。根因是接收器在 `rid=0x00` 上返回**静态帧**（`12 0C 03 04 …` / `12 36 03 04 …`，`curr` 恒为 1、`max_lvl` 在 0–5 间漂移），旧解析器只校验 `d[0]&0x0F==2` 就放行并按档位换算，于是得到 20%–100% 的假电量与错误充电状态；且通用查询流程等待 25 ms 后再读，应答帧已被静态帧覆盖。现改为：**只接受回显查询命令（`d[2]=0x07, d[3]=0x80`）的应答帧**、`curr=0` 视为该槽位无设备；查询时**立即读取**（不再等待），并把 feature rid 探测范围扩展到 `0x00..0x0F`（真实电量只在 `rid=0x01/0x02/0x04/0x06…` 上回显）。真机复测：**81% · 放电中**，与达尔优驱动一致 |
| **v1.3.0 共用通知方式** | 充满电提醒与低电量提示共用"通知方式"三档配置（仅托盘气泡 / 仅通知中心 / 两者同时）。托盘气泡使用信息图标 `NIIF_INFO`（低电量仍为 `NIIF_WARNING`），通知中心文案按中文/多语言本地化，含设备名与 100% 提示 |
| 版本号 | 1.0.0 → 1.1.0 → 1.1.1 → 1.2.0 → 1.2.1 → **1.3.0** |

> 说明：`BatterySentinel-Setup-v1.0.0.exe` ~ `v1.2.1.exe` 仅作历史留存，**请安装 v1.3.0**。

---

## 二、技术选型

| 维度 | 选择 | 理由 |
|---|---|---|
| 语言 | 纯 C11（后端）+ C++17（UI） | 无 .NET / Electron / WebView2 运行时，空闲 0% CPU、内存 <5MB |
| UI | Win32 + Direct2D / DirectWrite | 不加载 D3D11/GPU 驱动，托盘图标与任务栏胶囊原生渲染 |
| 电量采集 | HID（hid.dll）+ 蓝牙 DEVPKEY + XInput + BLE 广播 | 覆盖 2.4G 接收器、蓝牙、有线手柄，110+ 品牌协议表 |
| 自启 | 当前用户计划任务 | 免管理员、不弹 UAC，比注册表 Run 更可靠 |
| 打包 | Inno Setup 6 | 标准安装向导 + 桌面快捷方式 + 卸载入口 |
| 编译 | LLVM-MinGW (UCRT) 23.1.8 | 生成零非系统 DLL 依赖的独立 exe |

**为什么不用 Python/Electron**：那会带来 100–300MB 体积、浏览器内核常驻内存、杀软误报率上升，与"低内存小应用"目标冲突。

## 三、目录结构

```
Octans/                       定制后的完整源码仓库（品牌已改为 BatterySentinel）
├── core/          HID 枚举、蓝牙、BLE、XInput、热插拔（C11）
├── engine/        多厂商协议引擎 + 119 品牌协议表 + 规则引擎（C11）
├── ui/            原生 Win32/Direct2D 界面 + 托盘 + 任务栏（C++）
├── app/           主程序入口 + 资源脚本（batterysentinel.rc）
├── cli/           无头命令行工具（诊断/抓包/测试规则）
├── include/       C ABI 头文件 + 版本头
├── assets/        全新 BatterySentinel 品牌图标（盾牌+电池框+L 字母+闪电，LYZ · Leo 哨兵徽记）
├── installer/     Inno Setup 脚本 + 一键打包脚本
├── tests/         协议/扫描/更新器/充满电提醒单元测试（7667 + 284 + 19 + 22 断言）
├── build.ps1      一键构建脚本
└── dist/          安装包输出目录
```

## 四、完整源码

全部源码位于 `D:/Agent/WorkBuddy/2026-12-19-10-35-09/Octans/`，可完整编译。品牌定制涉及的关键改动：

- 全局标识 `OCTANS/Octans/octans` → `BATTERYSENTINEL/BatterySentinel/batterysentinel`（115 文件内容 + 24 文件名）
- `ui/ui_brand.cpp`：**全量重写**为新徽记几何（`BuildShieldGeometry` / `BuildMonogramGeometry` / `RenderBolt` / `DrawEmblemCore` / `DrawMonogramLetters`）；字标改为徽记 + `LYZ` 描边字母；托盘走单色变体（盾描边 + L + 闪电）；旧的 O 环采样几何与 `BS` 字母已移除
- `ui/ui_i18n.cpp`：`STR_ABOUT_META_FMT` 作者由 BatterySentinel 改为 **Leo**（六语言同步）
- `assets/`：重新生成的 ICO（7 分辨率）与托盘 SVG
- 版本号独立为 1.3.0；AppId 换新 GUID；更新源地址已不再被最终构建使用
- 测试中断言的品牌字符串与版本号同步更新（含 `sizeof()` 长度魔数修正）
- `engine/prototable.h`：为 `260D:0042` 新增精确 PID 键盘条目，修正 COOL98 的类型与型号名
- `engine/merge.c`：新增 `normalize_razer_charging_batch()`，合并雷蛇 HyperPolling 接收器与同机有线充电读数
- `ui/ui_api.cpp`：新增 `EvaluateFullChargeAlerts()` + `DispatchBatteryAlert()` + `ActionSetFullAlert()`；满电判据为 `battery_percent >= 100` 且 `power_state == CHARGING`，用 `DeviceAlertLatch::below_full_seen` 做"充电未满 → 充电满"边沿触发；`ui/ui_tray.cpp` 扩展 `TrayShowBalloon()` 支持 `NIIF_INFO` / `NIIF_WARNING`；`ui/ui_settings_dlg.cpp` 新增充满电提醒开关行与键盘 Tab 导航；`ui/ui_i18n.*` 补齐 7 条充满电文案并修正通知方式说明

**源码归档**：`BatterySentinel-源码-v1.3.0.zip`（133 个源文件，约 2MB），含 core / engine / ui / app / cli / include / assets / installer / tests / docs / build.ps1 等，含 `ui/ui_toast.cpp` / `ui/ui_toast.h`（通知中心模块）与 `tests/test_full_alert.cpp`（充满电提醒状态机测试），已排除 `.git` 与编译产物。完整可编辑源码目录也保留在工作区 `D:/Agent/WorkBuddy/2026-12-19-10-35-09/Octans/`，两处内容一致（v1.0.0 ~ v1.2.1 源码包留存作历史）。

## 五、开发运行步骤

```powershell
# 1. 安装工具链（已在本机完成）
winget install MartinStorsjo.LLVM-MinGW.UCRT
winget install JRSoftware.InnoSetup

# 2. 编译（含 7667 + 284 + 19 + 15 项单元测试 + PE 导入检查）
cd D:\Agent\WorkBuddy\2026-12-19-10-35-09\Octans
powershell -ExecutionPolicy Bypass -File .\build.ps1

# 3. 打包
powershell -ExecutionPolicy Bypass -File .\installer\package.ps1 -AllowMissingFont
```

## 六、便携版（单文件 exe）

`便携版/` 目录下三个文件可直接复制到任意 Win11 电脑运行，无需安装：

- `BatterySentinel.exe` — 主程序（1.1MB）
- `batterysentinel-cli.exe` — 命令行诊断工具（327KB）
- `BatterySentinel-Diagnostics.cmd` — 设备诊断快捷入口

验证命令：
```cmd
batterysentinel-cli.exe --version
batterysentinel-cli.exe --json
```

## 七、安装包（带卸载）

`BatterySentinel-Setup-v1.3.0.exe`（2.75MB）

- 安装向导（Inno Setup modern 风格）
- 可选任务：开机静默自启（默认勾选）、创建桌面快捷方式（默认不勾）
- 开始菜单：主程序、设备诊断、**卸载 BatterySentinel** 三个入口
- 标准卸载：清理程序文件、计划任务、注册表卸载项
- 免管理员：`PrivilegesRequired=lowest`

SHA256：`FC8A8144FA0BE752DC361700C3E9CC571EC326B73FD0140A20A99360C173CE10`

便携版 SHA256：
- `BatterySentinel.exe`：`E9800ACE389579682E67F783B6961D7ED3DA7F1FB87740194465FB72CF5A2288`
- `batterysentinel-cli.exe`：`D03FA3914C879F7C4E801F96AB423E315A2787E74D8566B97A37F4B9DAAB16E6`

源码包 SHA256：`C0817FA2FF84A1A17F1929EFBADF75131D243944230CCE6530070CF0C6A92464`

## 八、测试与排错

**已验证（v1.3.0）**：
- 7672/7672 协议断言 + 284/284 扫描断言 + 19/19 更新器断言 + **22/22 充满电提醒断言**通过
- 充满电提醒自动化验证（`tests/test_full_alert.cpp`，隔离 APPDATA + 链接器拦截通知调用）：充电中不弹、**充电且 100% 弹一次**（托盘 `NIIF_INFO` + 通知中心，标题"已充满电"含设备名）、持续满电不重弹、新充电周期再提醒、开关关闭静默、重开不补发、三档通知方式分发、低电量回归（`NIIF_WARNING`）全部通过；并覆盖"仅 100% 不足以触发"的反例：`100% DISCHARGING` / `100% UNKNOWN` / `100% PWR_FULL` 均静默，以及满电状态短暂翻转不产生重复通知
- 修复了 `ui_i18n.cpp` 文案表与 `StrId` 枚举的历史对齐校验盲区：261 个枚举项与 261 条六语言文案逐项对齐，确保通知与设置文案索引正确
- PE 导入零网络 DLL / 零 D3D11 / 零浏览器内核
- 主程序二进制：无 `Octans` / `s0ng1v` / `winhttp` / `atomgit.com` / `issues/new` / `CheckForUpdates` 残留；仅保留 `github.com` 用于“关于”窗口打开项目主页
- 中文字符串：`电量提示` / `充满电提醒` / `已充满电` / `多台外设已充满电` / `全局设置` / `通知方式` / `仅托盘气泡` / `仅通知中心` / `托盘 + 通知中心` / `电量哨兵` / `星云` / `脉冲` / `类星` / `关闭` / `私人版本，无更新功能` 均已写入
- **通知中心验证（本次）**：WinRT Toast 全链路（激活工厂 → XmlDocument → CreateToastNotification → Show）真机跑通，HRESULT 全为 0；实际 `ToastShowWarning()` 封装含 XML 转义测试通过；主程序新增 `api-ms-win-core-winrt-l1-1-0.dll` / `api-ms-win-core-winrt-string-l1-1-0.dll` 两个系统导入，仍未引入任何网络/浏览器内核 DLL
- 通知方式三档与 `General\NotifyMode` 配置读写、按档分发（托盘 / 通知中心 / 两者）均已接入
- **真机验证（本次）**：真机同时枚举 `1532:00B3`（Razer HyperPolling Wireless Dongle）与 `1532:00B6`（Razer DeathAdder V3 Pro 有线），单元测试覆盖两者合并为单张卡（`Razer DeathAdder V3 Pro | 2.4G | Full`）及防误合并；当前机器无线接收器电量暂未上报（`batt=-1%`），故真机仅显示有线卡，插回 2.4G 在线状态即可复现去重效果 ✓
- v1.0.0 已通过静默安装 → 卸载全流程验证；v1.1.x 起在本机因沙箱安全策略拦截，未能重复执行静默卸载验证，安装包本身已通过 Inno Setup 编译校验
- 本机当前仍有旧版 v1.0.0 残留（`D:\SOFT\BatterySentinel`、计划任务 `BatterySentinel-S-…`、运行中进程），安装 v1.3.0 前请先手动卸载旧版
- 早期真机命中：`AJAZZ 2.4G (VID 0xA8A5 / PID 0x2266)` 读出 59% 电量 ✓

**四品牌真机实测方法**（你有实物，按此校准）：
```cmd
:: 1. 生成只读诊断报告（插拔接收器/开关设备时按提示操作）
batterysentinel-cli.exe diag --brand 雷蛇 --model 型号 --conn 24g
:: 2. 抓取 HID 原始报文
batterysentinel-cli.exe probe --dump --raw
:: 3. 若某型号读不到电量，用外部规则文件校准字节偏移
batterysentinel-cli.exe test-rule devices.ini
```
诊断报告不会自动上传，也没有工单入口；需要时手动复制报告内容自行保存即可。

**Windows Defender 误报处理**：
- 本项目零静态网络 DLL、零混淆壳、纯 Win32 API，误报概率低
- 若 SmartScreen 提示：点"更多信息 → 仍要运行"
- 若杀软误报：对 `BatterySentinel.exe` 与安装包加白名单；正式发布建议代码签名（EV 证书可立即消除 SmartScreen 警告）

**常见问题**：
- 托盘图标被折叠进 `^`：直接拖出到任务栏即可常驻
- 电量不刷新：确认设备电量确实变化（部分设备只在状态变化时上报），默认轮询 15 秒
- 低电量提示不想弹：设置 → 全局设置 → 电量提示，关闭总开关即可
- 充满电提醒不想弹 / 没弹：设置 → 全局设置 → 充满电提醒，可独立开关；触发条件是**设备正在充电（CHARGING）且电量读到 100%**，不依赖 `PWR_FULL` 状态。要求本次运行中先观测到"充电中且 <100%"再到 100%（开机或启动软件时已插线且满电不会补发）；拔线后 100% 放电状态不提醒。重新插拔充电即可正常触发
- 低电量与充满电的通知渠道：设置 → 全局设置 → 通知方式，两者共用同一档（仅托盘气泡 / 仅通知中心 / 托盘 + 通知中心）
- 只想要能在通知中心回看的通知：设置 → 全局设置 → 通知方式，选"仅通知中心"；想两者都要就保持默认"托盘 + 通知中心"
- 通知中心不显示：确认 Windows 通知总开关与"专注助手/免打扰"未屏蔽本应用；Win11 通知中心提示不会因托盘气泡的免打扰设置而消失
- 达尔优 COOL98 显示成“USB 2.4G Receiver”鼠标：请升级到 v1.1.1，已按 VID/PID `260D:0042` 精确绑定键盘型号
- 雷蛇鼠标同时插 2.4G 接收器和 USB 充电线，出现“Razer HyperPolling Wireless Dongle”和“Razer DeathAdder V3 Pro”两张卡：请升级到 v1.2.1，已归一为一张卡并显示 2.4G + 充电状态
- 飞智冰原狼 3：目前仅支持 USB 有线 DInput 模式，待真机复测

## 九、许可证与原项目

本软件基于 [Octans](https://github.com/s0ng1v/Octans) 定制，遵循 **GPL-3.0**。原项目版权归原作者所有；BatterySentinel 为个人私有品牌分支，未使用原项目商标与更新服务。
