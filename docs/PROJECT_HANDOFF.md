# IC-705 项目接续记录

**2026-12-20 · FT8/FT4 PSKReporter development checkpoint (not release-ready).** Based on public v1.10.0 / J140 and E140; new independent IPFIX core and optional decoder hooks, inspired by SQ6EMM's documented `@SPOT` architecture (loader reporter source not public). See [design, tests, and remaining platform work](FT_PSKREPORTER.md). Host tests: 12, including local UDP loopback; opt-in and default decoder syntax checks passed. No public spots or firmware artifact. Next acceptance: verify regional UDP ABI, slot UTC/date and actual dial capture, persistent consent, independent worker/socket and memory bounds; then integrated E/J image replay and real radio test. The macro stays disabled; no release registration until integration passes.

**2026-12-10 · v1.9.1 · J140 / E140 正式修复已上线，固件和地图转换恢复。** [发布提交 fd0165b](https://github.com/BI1BIF/IC-705-Firmware/commit/fd0165b09a1dad89f2d458146d0453766d29c7c5)。修复 APRS FUNCTION／BCN、地图返回与图形资源释放，调整箭头和缺图罗盘，并修复网页高密度地图转换。APRS 地图和 iGate 为试验功能 / APRS maps and iGate are experimental features。两区最终 A/B、旧槽冷启动更新入口、字库／FT／键盘／数字信息、120 次资源及 20 次 UI 循环通过；公网原厂 DAT 实际生成的安装 ZIP 中 DAT 与四 BIN 均逐字节匹配。广东公网实转约 61 秒，ZIP CRC／地图格式通过，双语与主页演示／赞赏回归通过。保留实卡、LCD、长时运行及现场偶发冻结的真机确认范围。 [正式页](https://bi1bif.github.io/IC-705-Firmware/) · [Release](https://github.com/BI1BIF/IC-705-Firmware/releases/tag/v1.9.1) · [两区摘要与边界](RELEASE_V1_9_1.md)。


**2026-12-10 · v1.9.0 · J140 / E140 正式发布。** 发布提交 [0aa2a96](https://github.com/BI1BIF/IC-705-Firmware/commit/0aa2a96c34d5b060db00f1be7a4ecea0aa739767)。两区正式 DAT、A/B 和 SSTV 行为已验收，公网生成的安装 ZIP 逐项匹配最终 DAT 与四个 BIN。浏览器内多选 PBF 转图、Agent 提示词、草桥地图／iGate 首屏、Ko-fi 主入口和微信独立赞赏及爱心通过公网回放；23 个获准前端文件、原始二维码与发行包均验证摘要。未发布桌面转换器或私测包。 [正式转换页](https://bi1bif.github.io/IC-705-Firmware/) · [v1.9.0 Release](https://github.com/BI1BIF/IC-705-Firmware/releases/tag/v1.9.0) · [版本／两区摘要及验收边界](RELEASE_V1_9_0.md) · [地图流程](IC705_MAPS.md)。


## 待发布清单

当前尚无已登记的待发布项。功能会话就绪后在此登记。

## 发布记录

**2026-11-22 · v1.4.0 · J140／E140 四功能整合版已上线。** 原厂底包 Icom 1.40，公开整合基线 v1.3.2。首次发布 APRS 收发、台站与接收列表、消息、固定周期和 SmartBeaconing，含普通 FM 异频回发及 FT 工作期间暂停 APRS。合入 FT 原厂音量窗、20 字符报文与归属地排版、时隙栏、灰色 CQ／应答键，以及 SSTV 长文件名重发和半屏扫描线，保留 CW 译码。

[发布提交](https://github.com/BI1BIF/IC-705-Firmware/commit/1eaec63622990042ab9255ffda4eb0069649eb08) · [公开转换页](https://bi1bif.github.io/IC-705-Firmware/) · [GitHub Pages 部署](https://github.com/BI1BIF/IC-705-Firmware/actions/runs/44995325111) · [中英文日志](converter/release-notes.json) · [APRS 操作说明](IC705_APRS.md#aprs-简明使用说明)。

- 两区重建均复得候选哈希。模拟原厂 1.40 和公开 v1.3.2 升级及双槽冷启动通过，CW 均解出 `CQ`，SSTV Robot 36 均为 240 行零丢块，长文件名选图与 SEND 快照通过，FT 本台呼号能从模拟 SD 保存及读回。两区的 FT 收听页、APRS 短消息、调度和信标有对应 DAT 的回放报告。
- 已用 Chrome 从公开转换页分别选入日／欧原厂底包并实际下载。两份 DAT 均与已验收固件逐字节一致，损坏底包均被拒绝，中英文功能列表、日期、版本及地区显示通过。
- J140 DAT SHA-256 `d17a9bb40555b8faebd9dc22cad6412eed45495f64973099d4b82dd5946fbaa6`。
- E140 DAT SHA-256 `3863d5372d0649e638d66dd2b372b1b8d3643f849dafbae745ceb45bfe7c17d6`。
- 本地证据见 [线上浏览器](../.analysis/release-v1.4.0/browser-live.json)、[日版升级](../.analysis/release-v1.4.0/upgrade-from-v1.3.2-J.json)、[欧／美版升级](../.analysis/release-v1.4.0/upgrade-from-v1.3.2-E.json)、[SSTV 重发](../.analysis/release-v1.4.0/sstv-picker-final.json)及 [APRS／FT 的两区原始报告](../.analysis/aprs-hop/smart-final/)。
- 下一项真机验收为移动信标发报时机、异频发射后返回、FT 工作期间 APRS 射频静默，以及 SSTV 用原卡长文件名选图、发射线显示和中止行为。继续跟进 FT 新版归属地和灰色按键实机反馈。

## 接续记录

**2026-11-21 跨对话发布约定。** 已将整包编号、发布日、地区、中英文日志与上线核验要求写入[项目根规则](../AGENTS.md#公开补丁发布标准)。以后各对话从公开版本记录读取当时的最新号。当前固件仍为 v1.3.2，真机验收沿用下项。

**2026-11-21 转换页 SSTV RX4-TX4.1。** 日版和欧／美版分别基于各自当前的 FT8/FT4 TX2j.1 生成，保留呼号和 SD 日志更新。待机峰值 A/B 两区均为 32→0 次多余重绘，双槽启动和浏览器逐字节转换通过。下一项真机验收为进 SSTV 后待机频谱和转动拨盘流畅度。构建与报告见 [脚本](../tools/build_705_sstv_refresh_test.py) 和 [.analysis/sstv-refresh-tx2j1](../.analysis/sstv-refresh-tx2j1/)。

**转换页语言与更新日志。** 顶栏切换中英文并记住选择，选文件前显示刷机风险。后续发布先更新 `docs/converter/release-notes.json` 中的当前功能，在 history 顶部添加新版本与中英文变更说明，再运行原构建命令并提交生成文件。构建器校验首条版本与目标版本一致，将功能与日志写入同一版本清单。

**2026-11-19 浏览器转换页。** 应用户要求，GitHub Pages 以 main 的 docs 目录发布，[固定入口](https://bi1bif.github.io/IC-705-Firmware/)从官网日版 1.40 DAT 在本地生成 CW D6 / SSTV RX4-TX4。网页重新公开差分数据。以后用 tools/build_705_pages_patch.py 传入原厂 DAT、已验收目标 DAT、版本名和已知目标 SHA-256，提交生成的版本清单和补丁，入口沿用。

**2026-11-19 首页已加入中英 AI 创作说明。** GitHub Pages 浏览器本地转换方案仅作可行性评估，固件与差分补丁继续暂停分发。

**2026-11-19 已撤下 GitHub 固件发布。** 已移除 RX4-TX4 差分附件和 Release，GitHub 当前仅提供项目源码和研究资料。仓库首页与 About 已改为中英对照，首页已加入本期内测微信群二维码。以下发布信息为历史记录。

**2026-11-19 发布许可复核。** [日版 1.40 下载页](https://www.icom.co.jp/support/drivers/8603/)在「ご利用の注意・制限事項」中列明个人使用、不得更改下载文件内容及禁止再分发下载文件。当前发布差分需用户提供原厂 DAT，本次未找到 Icom 允许公开提供此类补丁的书面授权。已检查致谢清单的上游仓库元数据、Git 跟踪清单和本项目测试工具的导入关系；F4JTV 仓库根目录未见许可证，电脑端测试直接导入 colaclanth/sstv。这些结果不是逐文件代码来源鉴定。扩大补丁分发前，优先确认 Icom 授权范围及电脑测试代码的许可安排。

**GitHub 项目交付（2026-11-19）。** 仓库使用 [BI1BIF/IC-705-Firmware](https://github.com/BI1BIF/IC-705-Firmware)，仓库已公开，已匿名访问[固定发布入口](https://github.com/BI1BIF/IC-705-Firmware/releases/latest)并下载核对补丁 SHA-256。首版基线为 J140 / CW D6 / SSTV RX4-TX4。发布差分包已用原厂日版 1.40 还原，并逐字节对照当前整包。来源见[分阶段致谢](ACKNOWLEDGEMENTS.md)。固件下一项验收仍为 TX4 新增模式的真机互收。

**当前断点（2026-11-19）为 RX4-TX4 新增发射模式的真机互收。** 依用户新指示，全部 23 种 RX 模式已进入六页 TX 选择器。相对 TX3，主程序和静态数据合计增加 3,488 字节，距原厂全局区还有 9,672 字节，DAT 仍为 12,259,086 字节。每个模式均通过原厂触屏菜单选择、模拟 ARM 调制输出的完整时长、VIS 和图像频率对照。Robot 36 和 Martin M1 的原厂 DMA 整帧 WAV 与 TX3 逐字节相同。下一项为实体机从卡选山景图，优先互收 Scottie S1、PD120、BW 8，核对对端模式识别、图底和自动回到接收。[交付 ZIP](../.analysis/j140-sstv-rx4-tx4/705J140-CW-D6-SSTV-RX4-TX4.zip) · [波形对照](../.analysis/j140-sstv-rx4-tx4/tx-multimode.json) · [菜单验收](../.analysis/j140-sstv-rx4-tx4/tx-picker.json) · [整包回放](../.analysis/j140-sstv-rx4-tx4/verification.json)。DAT SHA-256 为 `5297e2581cdeb8f48af1ba6dd9b1bb33704675673c49b9448383f8d9a383c039`。

**2026-11-19 真机反馈与下一步。** 用户反馈本轮 SSTV、CW 实测整体良好，未逐项报告模式、弱信号样本或对端收图。当前 TX3 发送菜单为 Robot 36 和 Martin M1（见 [TX 编码器](../samples/sstv-j140-tx.h)）。建议下一版先加 Martin M2，验收同一张卡内 JPEG 的完整发射、独立解码和对端收图，再扩展 Scottie S1。群分享拟采用固定发布入口，具体地址待发布者确定。

RX4-TX3 同一交付 DAT 的 23 种模式[整帧回放](../.analysis/j140-sstv-rx4-tx3/multimode.json)和[中途起收回放](../.analysis/j140-sstv-rx4-tx3/mid-frame.json)均通过。

**当前断点（2026-11-19）为 RX4-TX3 真机复测。** 用户已刷入 TX2，实机点发显示 `TX BUSY`；Robot 36 弱信号时约三分之一处提示 `COLOR`，随后从顶部重新起收。TX3 已将 `SEND` 放到原 P 数字处，修正原始手咪按键位单独导致的误忙。已收到 VIS 的 Robot 36 在失去行同步时按此前行时钟续画，恢复同步后保留行号。山景图第 81–104 行静音对照：TX2 重锁后只画了 131 行，TX3 只有一次锁定，第 109 行至底部与干净对照逐像素相同；同段换成噪声，TX3 也走完 240 行。下一项是实体 705 不接手咪点下方 SEND，用另一台设备确认发射和自动回收，再反向发送山景图并在约三分之一处制造短暂衰落，检查恢复后图底位置。[现场包](../.analysis/j140-sstv-rx4-tx3/705J140-CW-D6-SSTV-RX4-TX3.zip) 内 DAT 的 SHA-256 为 `e99d348be6587dc37e472d9240e0d62c3b06a6fda31754c7f5e336603d2cfb51`。[操作](IC705_SSTV_PICTURE.md#rx4-tx3-弱信号续画与下方-send) · [整包验收](../.analysis/j140-sstv-rx4-tx3/verification.json) · [山景对照记录](../.analysis/j140-sstv-rx4-tx3/landscape.json) · [TX2 收图](../.analysis/j140-sstv-rx4-tx3/landscape-fade-TX2.png) · [TX3 收图](../.analysis/j140-sstv-rx4-tx3/landscape-fade-TX3.png)。

**当前断点（2026-11-19）：RX4-TX2 一键发图。** 用户希望不接手咪，点屏幕发一张。沿用原厂 `PICT TX` 触区、选图和模式设置，按钮现在把临时请求送到原厂收发判定。模拟机身 PTT 松开、外部 CI-V 请求为零时，原厂任务发布 TX，模拟 DSP 确认后出声；末尾等待双缓冲播完，自动撤销请求并恢复 RX。二次点击、退出待发页、DSP 无反馈超时均已在电脑验证。Robot 36 和 Martin M1 完整回读的 WAV 各自与 TX1 逐字节相同。下一项为用实体 SD 卡选图，在不接手咪的真机上点发，观察 TX 指示自动熄灭并对照另一接收端的图底。[操作](IC705_SSTV_PICTURE.md#rx4-tx2-屏幕一键发图) · [点按与整帧记录](../.analysis/sstv-tx2-current/evidence.json)。

[RX4-TX2 交付 ZIP](../.analysis/j140-sstv-rx4-tx2/705J140-CW-D6-SSTV-RX4-TX2.zip) 中 DAT 的 SHA-256 为 `e2d715f0db338618c5b47454f3529a160359b21078157eabe2c0570d0246323c`。同一 DAT 的发送、接收、CW、存图及启动槽回放已通过。[整包验收](../.analysis/j140-sstv-rx4-tx2/verification.json)。

现场互收可用[山景测试图 SSTV02.jpg](../.analysis/j140-sstv-rx4-tx1/SSTV02.jpg)，已核对为 320×240 基线 JPEG（32,279 字节）。将它放入卡的 `IC-705/Picture/`，两种发射模式选用同一文件，对照山脊、太阳、底边刻度和灰阶。待对端实收图。

**当前断点（2026-11-19）：RX4-TX1 已打包，等待真机互收。** 用户要求发射功能接入后直接和 RX4 合包。日版 1.40 现场候选包含 CW D6、RX4 和 SSTV 发射；[下载 ZIP](../.analysis/j140-sstv-rx4-tx1/705J140-CW-D6-SSTV-RX4-TX1.zip)，其中 DAT 的 SHA-256 为 `a9966f880a2043db3114d56bd5017abb791caae67cf691698635e44daa8625f6`。从该 DAT 解出的主程序已通过原厂图片浏览与确认、TX 模式选择、SSI0 双缓冲发射音频回读。模拟 IRQ 159 下两个 DMA 块的 72 个样本吻合；完整 Robot 36 和 Martin M1 在原厂增益后分别 1,771,680 和 5,529,608 个采样，逐样本对上，独立软件解出两张整图。松 PTT 中止、长按只发一张、发后收音恢复、原厂 WLAN 输入和 DV 大图 `BLOCK` 通过。实体 SD、实际 DSP 调制及射频互收留待机测。**下一项**用同一张 JPEG 先发 Robot 36，再发 Martin M1，保存对端解码图；RX4 原定行对齐、MID RX、保存重启回读仍待用户实测。[操作](IC705_SSTV_PICTURE.md#rx4-tx1-收发合包) · [发射回读](../.analysis/j140-sstv-rx4-tx1/tx/evidence.json) · [整包验收](../.analysis/j140-sstv-rx4-tx1/verification.json) · [双槽启动](../.analysis/j140-sstv-rx4-tx1/boot-slots.json)。

同一交付 DAT 的 23 种接收模式逐项比较，[整帧](../.analysis/j140-sstv-rx4-tx1/multimode.json)与[中途起收](../.analysis/j140-sstv-rx4-tx1/mid-frame.json)两组记录全部与 RX4 相同。CW 解出 `CQ`；模拟卡 SAVE/HIST 写入、回读、损坏和槽位占用处理通过。ZIP SHA-256 为 `6cf7a18b39a0cd2689ce64988f0d0a84601c6253888430d1132865d73c0b55af`。

**发射原型（2026-11-19）。** 已确认原厂 SD 浏览、JPEG 预览、`SET` 和 `EXIT` 逻辑。最初由电脑直接读取编码器 PCM，随后在上述 RX4-TX1 接通原厂调制支路。原型[证据](../.analysis/sstv-tx-picture/accepted/evidence.json)和 [RX4 对照](../.analysis/sstv-tx-picture/rx4-control/control.json)保留。

**RX4 真机验收材料（2026-11-18）。** 已核对当前 DAT 的 SHA-256，并从同一份 Robot 36 色条制作 `.analysis/j140-sstv-rx4/RX4-Robot36-field.zip`。内含完整帧 `01-full.wav`（38.16 秒）、从第 121 行起播的 `02-mid.wav`（19.00 秒）及 `reference.png`。已验证中段音频逐采样等于完整帧从 19.16 秒起的尾段。当前断点仍是真机验收。先用原发射端播完整帧，观察两半色条交界的上下边缘是否对齐，并保存这张整图；重新进入 SSTV 后单独播中段，看能否出现 MID RX 并画出后半段；最后重启电台，从 SAVE/HIST 选刚保存的槽位核对整图。等真机照片或 SD 卡 BMP 后记录结果。

**当前现场收图包 RX4（2026-11-18）。** 用户真机确认 RX3 模式能收纯净音频，报告没收到帧头就不出图、Robot 36 逐行向左倾和缺少存图历史。RX4 加入逐行识别中途接收、Robot 36 时钟校正及 `SAVE/HIST`。包为 `.analysis/j140-sstv-rx4/705J140-CW-D6-SSTV-RX4.zip`，DAT SHA-256 `e5a62a32c62da21bc9e992c4c746750fe62c1e1da0f888d87a73958a2cd3c94c`。±2% 扫描时钟偏差均解出 240 行，抽查色条边界差不超过 2 像素。模拟 SD 文件服务通过原生面板的 SAVE/HIST 读写 BMP、无卡、截断文件、保留占用槽。下一项用同一发射端重测 Robot 36 的首末扫描对齐，从图像中段开始播验证 MID RX，最后以实体 SD 卡保存、重启并从 HISTORY 回读。保留 CW D6。证据在上述目录的 `multimode.json`、`mid-frame.json`、`rx3-lines.json`、`verification.json` 和 `boot-slots.json`。[操作](IC705_SSTV_PICTURE.md#rx4-中途接收行时钟与-sd-保存)。

**当前现场收图包（2026-11-18）。** 日版 1.40 的 CW D6 + SSTV RX3 多模式包已完成。DAT SHA-256 `3fd3bf4fd91eea1a76fb22ccfe1b8ab500ee4a42ccedca6d18fa6ff0d5ea163d`。23 种模式逐个独立生成整图 WAV 对应的 PCM，ARM 回放各收满全部源行，零丢块，验证画面包含底部。Robot 36 短暂行同步断裂及单个色差分隔音损坏均能恢复。识别出整段同步丢失时显示 SYNC，分隔音连续损坏或确认反转时显示 COLOR。CW 保留 D6，在合包回放中译出 CQ。下一项为原发射端以同一条件重发 Robot 36 观察是否连续出图，再测 Scottie S1、PD120，记录异常时的模式、P 和 SYNC/COLOR/GAP。发射端另行接续。证据位于 `.analysis/j140-sstv-rx3-multi/{multimode.json,rx3-lines.json,verification.json,boot-slots.json}`。[模式和验证](IC705_SSTV_PICTURE.md#rx3-多模式接收)。

**RX2 真机更新（2026-11-18）。** 用户确认 Martin M1 可以识别接收；Robot 36 首声结束后开始画一行，随后显示 LOST。当前问题是锁定后的持续扫描。尚无本次接收录音，无法判定现场损坏的具体音段。模拟中分别给第三条源行的行同步音制造 2 ms 中断、替换该行色差分隔音，交付 RX2 都停在 2 个源行（半屏约一行），锁定 1 次、音频零丢块。对照数据 `.analysis/j140-cw-sstv-rx3-line/rx2-lines.json`。

**RX2 真机 FM 已走到 VIS 奇偶校验（2026-11-18）。** 用户观察到 P 数字上方从 RX ONLY 变为 PARITY。RX2 只有在音频块被处理、候选帧头通过前导音及起止音检查、七个数据位和一个校验位均得到判值且偶校验失败后才写入此状态。在此次进页期间提示可保留，收到另一份可判定的 VIS 或重新进页才更新；显示 PARITY 当时没有优先级更高的 GAP。未知发射模式、实际 P 值和位错位置。下一项为同条件从头发送已验收的 Robot 36 WAV，若重复 PARITY，取 IC-705 接收侧从发图前至开始后约三秒的音频与参考帧头逐位比对。保持 RX2 用于此对照。证据见 `samples/sstv-j140-rx.c` 的 `read_vis`、`sstv_picture_text` 及 `.analysis/j140-cw-sstv-rx2-field/verification.json`。

**RX2 真机接续（2026-11-18）。** 用户确认 RX1 在 FM 下半屏始终为 SSTV AUTO。发送模式、图传音是否可听、机内采音状态未确认。已复现并修复 RX1 对低幅度 PCM 的帧头识别问题；现场成因仍待区分。当前日版 CW D6 + SSTV 收测包是 `.analysis/j140-cw-sstv-rx2-field/705J140-CW-D6-SSTV-RX2-DIAG.zip`，DAT SHA-256 `0a518763d530fbaca19d35436bc22e839441e394c5634469a3d1298975195303`。低峰值 700 的 50,880 块完整收满 240 行，零丢块；常规 Robot 36、M1、CW 及双槽引导已回归。下一项请在同样 FM 条件下发完整 Robot 36，记录发图期间半屏右侧两行及能否听到图传音。若 NO PCM / QUEUE 持续，优先排查机内取音或线程；P 有数值仍停 AUTO，则需核对真实录音中的帧头。[验收与证据](IC705_SSTV_PICTURE.md#rx2-低电平接收与现场诊断)。

**RX1 首次真机反馈（2026-11-18）。** 用户用另一台电台发 SSTV，IC-705 设为 FM，进入 SSTV 后未见反应。本次未确认发送端的 SSTV 图像模式、705 扬声器能否听到帧头，以及半屏显示 SSTV AUTO 还是 RX unavailable。复核 RX1 源码，接收器不按 RF 模式筛选，只在有效 VIS 8 或 44 后出图；现有模拟回放显式开启原厂音频通路并馈入 PCM，不能证明真机 FM 到取音点的路由。下一项用既有 Robot 36 参考音频从帧头重试并记录半屏提示和可听音频；若仍不锁定，检查真机采音块、幅度、丢块和 VIS 识别。参考音频 `.analysis/sstv-robot36-v1/robot36.wav`。

**当前真机接收测试包（2026-11-18）。** 已交付日版 1.40 的 CW D6 + SSTV RX1 合包，DAT SHA-256 `a05d5968e28babd1a162872ba02d8d233be4949cd49cbfefc69a7999f4834692`。两种接收功能共用原厂音频入口，保留 D6 默认 WIDE 和原厂 DV 入口。下一项是首次真机核对 SSTV 半屏进图、点 RX 放大、EXIT 回到半屏时同图继续，以及退出 SSTV 后 CW 能收到文字。如出现「RX unavailable」需记录入页前界面。发送端选图和模式选择排在本次收测之后。[实测与证据](IC705_SSTV_PICTURE.md#日版-140-合并接收测试包)。

**SSTV 当前断点（2026-11-18）。** 日版 1.40 ARM 模拟器已通过 Robot 36 / Martin M1 自动识别和连续守候。第一张正常收完或在第 17 行中断，随后都能自动收全 M1 的 256 行，两次成图逐字节一致，队列零丢块。半屏报模式，大图报源尺寸与模式，第 80、160 行切页不重置接收。后 16 个源行已逐行核对目标画布写入。错误校验和不支持的 VIS 不会替换成图。下一项是从半屏 TX 区打开带图片的模拟 SD 卡，取得与预览一致的像素，再做模式选择、机内编码和独立 PCM 回读。真机内存与实时性待测。[验收记录](IC705_SSTV_PICTURE.md) · [半屏](../.analysis/sstv-auto-rx/complete-then-m1-160.png) · [双模式数据](../.analysis/sstv-auto-rx/evidence.json)

**SSTV 多模式调研（2026-11-18）。** 已核对本地 RX 固定匹配 VIS 8、TX 固定使用 Robot 36，并查明多模式自动识别和可选编码的上游源码。参考与界面建议见 [多模式调研](IC705_SSTV_PICTURE.md#多模式调研2026-11-18)。

更新：2026-11-18。对象是日版 IC-705 1.40 (`705J140.dat`)。CW 和 SSTV 分别接续。CW 保留 KEYER、RTTY DECODE 和机身 EXIT，D5 真机整体正常、仍轻微掉帧；同一 RX3 已静态导出 D6 唤醒测试 DAT，默认不变，等待真机反馈。FT8、本机选星及多普勒、整机简体中文保留在路线图。不操作电台、不绕过安全机制。完整原板备份、独立恢复仍待验收。

**SSTV 前一阶段（2026-11-18）。** 日版原厂 1.40 独立回放已经通过 MENU → PICTURE → DV / SSTV、选择器取消、RX 页 EXIT。DV 首帧与原厂对照相同。电脑端参考解码器解出 240 行，电脑端 Robot 36 编码 WAV 已回读。TX 接续点是带卡选图回放及模拟音频发射接口。证据 `.analysis/sstv-picture-start/accepted/{evidence.json,codec.json}`。下文 D 系列断点属于 CW。

**最新真机反馈（2026-11-18）：D5 测试整体正常，掉帧略有改善，仍稍有掉帧，用户未报告明显大问题。** 记录 `.analysis/cw-audit-d5-1118/field-d5.json`。没有实体 FPS、测试时长或逐项 HOLD/CLR/KEYER/提示音验收，不据整体反馈补造专项结果。D4 已通过肉眼撕裂验收，D2 已通过收音；不重开采音或更新/启动排查。

**CW 当前交付：D6 日版 1.40 黑屏唤醒 DAT（2026-11-18）。** 用户已明确授权打包同一 RX3、默认保持 D5 WIDE，禁止加入失败默认、不重测升级/开机。已导出 `.analysis/cw-reacquire-1118/delivery-d6/705J140-CW-WAKE-D6-TEST.dat`，12,259,086 字节，SHA-256 `c50899d0931a81d46b145f21e30c876344effa428491e50961511e1ee7869b41`。主程序逐字节等于已验收 RX3 `8a5aa8c6083fb49dc6889871357dcd4cdb98eb7bda70d384c0f00f321d9c4aa6`，默认仍 WIDE；保留手选 AUTO 的长静默规则，不加入 RX1/RX2 失败默认。静态封装和独立解包复核通过，原包头/1.40、64 KiB 引导、B/C/D/记录与尾部保留。未重新编译、未重测更新/启动、未操作电台。证据 `delivery-d6/{verification.json,independent-review.json,SHA256SUMS.txt,README.md}`；打包前 acceptance 原快照不改。屏上仍 1.40、无 D6 标记，以文件名和摘要辨认。下一项为用户电池超时后的上下唤醒/首击防误触真机反馈；不再重复打同一包。

**上一轮 CW 电脑修复结论：默认方案未通过，已回退，保留局部修复。** [RX 修复记录](IC705_CW_RX_REACQUIRE.md)。RX1 默认 AUTO 在独立强信号伴 QSB 实录上增加总错，失败；来源更正保留。RX2 默认 FIX 跟随原厂 Pitch，36 项合成及整合/画面通过，但新独立弱信标冷启相对 D5 AUTO 多漏 1 字、总错多 2，独立 RFI 冷启多报 5 字，默认 2/4 失败，AUTO 控制 4/4 与 D5 AUTO 相同。新集仅一份可靠转写的 VHF 弱信标，不是 HF 弱应答；490 Hz 是独立测音后模拟对准中心，未知原接收机设置。完整失败 `.analysis/cw-reacquire-1118/holdout-next/{REPORT.md,comparison.json}`，没有调参或改参考。源码已撤回 FIX helper 和两个入口赋值，恢复 D5 默认 WIDE；默认音调覆盖仍未解决。当前局部候选 `CW-RX3-WAKE2-PC` 仅保留 AUTO 长静默规则（开发误字 15→6，保留速度/首字）及下述唤醒修复；22 项实际进入/手选/队列整合通过。六个输入与编译器记录见该候选 `build.json`。该电脑分析阶段未打 DAT；后续已按用户新指示静态导出 D6，见上文。未操作电台、不重测升级/开机。

**新增黑屏问题已定位并修复，最终 RX3 电脑专项通过，真机待测。** [唤醒记录](IC705_CW_BACKLIGHT.md)：CW 先吞下方触摸，绕过原厂唤醒及闲置计时。新触点先走原厂 `0x20090630`/`0x20090a80(0)`，唤醒首击整次消费；原厂 `0x20380721` 恢复中仍拦隐藏按钮。WAKE1 的恢复中重复点击反例保留，不算通过。RX2 默认 FIX 独立失败后已恢复 D5 WIDE；最终 RX3 的 17 手势、30 原厂/CW phase、15 原厂 UI、22 整合及 25 AUTO 开发控制均通过，证据 `.analysis/cw-backlight-1118/wake3/` 和 `.analysis/cw-reacquire-1118/acceptance-partial.json`，后者明确 `PARTIAL_PC_FIX_ONLY`。旧 WAKE2 成绩原样保留，没有把 36 项默认 FIX 算给 RX3。睡眠起点和完成通知由电脑提供，未证明实体背光或实际超时时序；默认覆盖也未解决。候选 bundle `e5aed9437d46df0835fe9350f6ec9eac027cdae03ed653b6e433d104bce71c88`，main `8a5aa8c6083fb49dc6889871357dcd4cdb98eb7bda70d384c0f00f321d9c4aa6`。六源与归档一致、官方/D5 DAT 摘要未变。SSTV 分支独立保留。

**上一轮：D5 只读内测审核完成，交付包保持不变。** [综合审核](IC705_CW_D5_AUDIT.md)：精确 D5 确认两项解码缺口——默认 WIDE 的九点检测约 450–850 Hz，300/1000/1250 Hz 干净 CQ TEST 空白，而 FILTER AUTO 同 PCM 正确；AUTO 正常收过 CQ TEST、再静默 10 秒，同相位的 30 秒无来报干扰由未训练 0 误字变为 15，诊断性只清译码状态又为 0。不是 D5 显示修改新回归，不能再把有声无字都归因于 PCM。内存/队列/计数回绕/退出竞态及原厂侧栏组合未找到新硬故障。证据 `.analysis/cw-audit-d5-1118/{package-audit.json,decoder/targeted-evidence.json,memory/evidence.json,ui/verified.json}`。当次只读审核没有改代码、编译或打包；随后本轮修复的进展以上文为准。

**上一交付 D5 DAT 保持不变，现由 D6 接续测试。** [D5 交付](IC705_CW_RELEASE.md#d5-显示与四行译文测试版)：`.analysis/cw-smooth-1118/delivery/705J140-CW-UI-D5-TEST.dat`，12,259,086 字节，SHA-256 `0021d61f937dbfb05ca4c63b42c95404e5dc637e9f26b849dd0e87221c3e1f54`。直接使用已验收 TEXT3，没有重新编译固件；主程序逐字节一致，原包头/版本、64 KiB 引导、B/C/D 及尾部保留，全部记录校验有效。屏上不再有 Dn/RX/RAW/TAP 白字，版本仍为 1.40，以文件名/摘要和无白字、四行滚动辨认。证据 `delivery/{verification.json,independent-review.json,SHA256SUMS.txt}`；打包前 acceptance 保持原快照。原交付记录不改写。

**D5 电脑验收来源：** [改动及验收](IC705_CW_DISPLAY.md#d5-四行译文与绘图优化)。精确候选 `.analysis/cw-smooth-1118/text/CW-TEXT3-PC.ic705sim`，bundle SHA-256 `5ac48137bf83b6149eb76e6c9b4ea661968c453f583c073846f8f2c9a6b8d20d`，main `e96d1ffc67200ebda10321ead42bf6a3546f48b906e9d6197f0ec4747415105f`。TEXT2 是中间版本，不得交付。正文沿用原厂字体、四行整行滚动；HOLD 后台续收、长按 CLR 和退出通过，同时修复 CLR 抢占后旧译文回写的问题。状态块仅增加 1 KiB，原线程栈仍为 4 KiB。证据 `text/{verification3.json,REVIEW.md,native-font/evidence.json}`，其中三张原厂字库裁图可查看四行填满→上移→底行继续。

**D5 显示优化边界：** 普通小窗刷新门限从 120 ms 缩至 80 ms，收音和译码速率不变。15,000 样本、41 快照与 D4 和独立参考逐像素相同；单次重画组合的光栅指令合计减少 44.27%，缓存清理/提交顺序保留。同一 2,827 组 CQ 在外部 30/60 Hz 绘图下，小窗重画 16→21/26 次，完整片段光栅总指令减少 25.59%/6.97%，零丢组；毫秒回绕及关键状态立即更新也通过。两行白字的删除每帧省两次文字调用，但整面板 140,160 字节逻辑像素上传和其余文字/按钮仍每帧执行，满屏窄字可能增加字形工作，不能宣称实体 FPS 已恢复。证据 `profile/{final-inputs.json,cadence-final-80.json,raster-final-ab.json,draw-final-vs-d4.json}` 和 `final-budget-wrap.json`。本轮只做受改动影响的电脑测试，未重测更新/开机、未操作电台。

**已关闭的真机采音验收：D2 已有音频、波形和译文。** 用户明确确认“声音已经进来了，并且解码目前看是正常的”；照片 `fb544aba6d8454f4d589762088426899cb6b89aae306ecffb3ec741524e49bae.png` 显示 `D2 RX: AUDIO OK / RAW 667 TAP 667 IN 667 OUT 668`、接收文字与双窗信号。采音入口/PTT 误拦已关闭，不重查换源、录音或原厂更新/启动。照片中的译文无独立参考正文，不能据此量化正确率。各计数跨窗口不必逐帧相等。

**上一版真机包：D4 DAT，现场反馈见本页开头。** [D4 交付记录](IC705_CW_RELEASE.md#d4-显示测试版)：`.analysis/cw-tear-d3-1118/delivery/705J140-CW-UI-D4-TEST.dat`，12,259,086 字节，SHA-256 `12fabbc5ba5e77e99da71b909dc24c8d9735ca366ab16a2449a2fcf110bd8243`。原包头/版本、引导及 B/C/D 保留，各记录校验有效；历史交付证据保持不变，不重新打同一包。

**历史真机断点：D3 双窗撕裂和上方频谱掉帧未通过。** 见 `.analysis/cw-tear-d3-1118/field-d3.json`；后续 D4 已通过撕裂验收、流畅度仍未通过。提示音、KEYER 点按的新真机结果未提供，不默认成功。D3 原交付保持不变。

**D4 新发现与修正：** [原厂像素上传及实际重画节流](IC705_CW_DISPLAY.md#d3-真机反证与-d4-显示路径专项)。原厂 CPU 像素上传先逐 32 字节清理数据缓存，CW 漏了这一步；候选补齐整块画布清理及屏障。D3 仅限制主动重绘请求，原厂 RF 帧仍可带动每次新音频重画双窗；D4 在实际画布生成处限普通音频更新最短 120 ms，代次/收发/配色/音调仍立即更新，解码速度不变。根据原厂 RTTY/AUDIO 的生产/复制顺序，只移除 CW 复制后的重复等待，保留离屏生产和原厂最终完成等待。未改 LCD bank、原厂 RF 任务或输入命中框。

**D4 精确镜像与已过验收：** `.analysis/cw-tear-d3-1118/CW-D4-BUDGET-PC.ic705sim`，bundle SHA-256 `7b39a8efcacbca75e0a8187794ec7e58591bc5de633a7ee31f6c537ac7894413`，main `a0d936a2746213526f2a0e5e0374f97c0199e6cefafc957ccdc3a7554cbb99e4`，标记 `D4 RX`。2 bank×2 画布地址的 16 次调用检查了 691 条缓存行及 119/120 ms 边界；两 bank 均按生产完成→复制→恢复离屏→原厂最终完成→VDC→bank 切换。外部 30/60 Hz 绘图调用、同一 2.12 秒 CQ，D3 重画 63/127 次，D4 均 16 次；普通音频更新每秒约 8 次。四组含毫秒回绕均处理全部 2,827 组、零丢组、CQ 不变，六种状态变化立即更新。独立原厂 DMA 短回归也全部进入和处理并输出 CQ。证据在同目录 `native/cache-d4-budget.json`、`commit/budget-bank-order.json`、`wave/canvas-throttle-fullcount.json`、`d4-budget-cq-smoke.json`；维护探针 `tools/probe_705_cw_scope_budget.py`。这些是精确指令/队列/画布/提交顺序验收，不是物理 GPU、缓存或帧率模型。

**D3 历史电脑检查保留，不重复无关项。** [改动、对照及局限](IC705_CW_DISPLAY.md#d2-真机收音通过与-d3-电脑界面修订)：提示音、20组反馈、12组像素、PTT/CQ、六种诊断及侧栏通过；KEYER和CW选择各3/3、15次CW按键各一次反馈，RF回归48次频谱/12行瀑布。这些结果没有证明实体时序正确，后续真机已反证D3撕裂/掉帧仍在。本轮D4只检查受显示修改影响的路径。D3的`.analysis/cw-ui-polish-1118/acceptance.json`及交付清单保持原历史快照；新结论见本页开头，不再当成等待用户首次测试。

**历史真机断点（收音已由 D2 解决）：NATIVE-UI 的原厂录音有 CW，解码仍平线。** 用户确认同一时段在 CW 页里原厂录到来报；MULTI 和主旋钮调谐有效。音量按键菜单和 TWIN PBT 提示被盖、顶部模式键不响应。电脑回放已为原厂 AF 菜单保留左下角和触摸，首次 EXIT 关闭 AF、保留 CW；TWIN 提示在两块 LCD 缓冲都能显示，原厂提示消失后恢复完整 CW；顶部模式键能走原厂选择、切到 SSB。这些修正已合入 D1，等待实机复测。证据 `.analysis/cw-field-native-ui-1116/pbt-verified/evidence.json`，[界面对照](IC705_CW_DISPLAY.md#音量侧栏与原厂模式选择)。

**换源电脑对照已完成：** [原厂 AUDIO SCOPE 与早一站的 PCM](IC705_RX_AUDIO.md#换到-audio-scope-取样点的-ab-对照)和现有 CW 接点共源；替换为早一站后，2,827 个模拟块照常解出 `CQ`，但同一发射反馈下两种接点仍会拒收。独立的 WLAN/SSIF5 增益前在电脑可取样，增益后的网络缓冲在许可关时静音，暂不视为真机备选。证据 `.analysis/cw-field-native-ui-1116/{native-source-ab,pbt-source-ab}.json`；同一电脑版的 MULTI 回归通过，证据 `pbt-multi/evidence.json`。

**已导出 D1 诊断测试版。** 屏幕左下每约半秒可区别 `NO PCM`、`PCM ZERO`、`NO TAP SIGNAL`、`TX BLOCK`（附触发条件）、`QUEUE STALL` 和正常 `AUDIO OK`；正常回放屏幕同时显示实解 `CQ`。本轮合入 TWIN、音量和模式修正；MULTI、SET 和旋钮调频回归也通过。证据 `.analysis/cw-rx-diagnostics-1116/{lcd,controls,multi}/evidence.json`。[D1 文件和同包原厂更新、冷启动、音频及再读校验](IC705_CW_RELEASE.md#d1-收音诊断测试版)均通过；按模拟音频时长走原厂毫秒计时，冷启动后四项计数同为 672，`AUDIO OK` 与 `CQ` 同屏。41 系列独立恢复仍未证实。

**D1 真机已定位：原始 PTT 判定误拦收音。** 用户照片是 `D1 RX: TX BLOCK PTT / RAW 666 TAP 666 IN 000 OUT 000`，并确认没按手咪或电键且扬声器仍有接收声音。用同一个 D1 主程序在电脑精确复现，原厂程序仍报告接收；只修正 CW 接收筛选后，同样的原始输入下收音、波形和 `CQ` 全部恢复。原厂 CI-V 发射请求、DSP 发射反馈和键控三项仍拦截，解除后继续解出 `CQ`。详见 [D1 现场记录](IC705_RX_AUDIO.md#真机-d1ptt-误拦收音)，证据 `.analysis/cw-rx-diagnostics-1116/field-ptt-{baseline,candidate}.json`。

**上次真机版本：D2 同包仿真通过，DAT 已落盘复核。** [交付与复现记录](IC705_CW_RELEASE.md#d2-收音修正测试版)。从 D1 虚拟 A 槽走原厂更新，写 B 并用同一份 NOR 冷启动。模拟 GPIO 保持原始 PTT 置位，原厂仍是接收：LCD 显示 `D2 RX: AUDIO OK`、`672/672/672/672`、波形和 `CQ`；SET、AUTO/WPM、实体 EXIT 均可用。六种诊断及三项发射条件也已专项复测。证据 `.analysis/cw-rx-ptt-d2-1116/{delivery/verification.json,delivery/cw_decoded.png,field-ptt.json,lcd-replay/evidence.json}`。系统版本仍是 1.40；未增加手动 A/B，41 系列独立恢复仍未验证。

**下一项验收：** D6 已静态导出且独立核对通过，等待用户在电池超时后点上下区域，确认均唤醒、首击不误按、醒后新触摸正常，调频和译文继续；不把电脑状态请求当成实体背光已经通过。已验收 RX3 的手势/UI/AUTO 控制、升级/开机不重跑，不重复封装同一 DAT，不自动操作电台。默认保持 D5 WIDE，默认覆盖的首个未通过关口仍在；后续需区分未覆盖、初始点划被拒和估速，提出窄改动，不能再整体切 AUTO/FIX。两轮已评分实录只作回归，新独立验收另冻可靠转写来源，不能用少乱码换漏抄。六个传递输入/工具链已固定；轻微掉帧、KEYER 偶发点按及约定时长的连续接收仍待专项。显示缓存另见 `.analysis/cw-smooth-1118/surface/README.md`，跨帧缓存、负 pitch、两 bank 像素及回退尚未验收，未合入；不要把共用 target18 当永久私有画布。SSTV 下一项以文首独立断点为准。

**历史候选：`705J140-CW-NATIVE-UI-TEST.dat`，现由 D1 诊断版接替。** [文件、摘要、同包仿真](IC705_CW_RELEASE.md#native-ui-测试版)。这份 DAT 已做电脑原厂更新、冷启动和模拟音频 `CQ`，其真机收音验收未通过。版本页仍是 `1.40`。

**历史候选：`705J140-CW-RX-TOUCH-TEST.dat`，已被 NATIVE-UI 接替。** [版本、哈希和限制](IC705_CW_RELEASE.md#rx-touch-修订版)。修正原厂松手报告（坐标 `9999,9999`）被过滤导致软键不响应；保留 RX-FIX 收音修复。已通过同包更新、冷启动、SET／AUTO、波形及 `CQ` 仿真。证据 `.analysis/cw-touch-native-release-1116/{integrated-before-audio/evidence.json,delivery/verification.json}`。

**历史候选：`705J140-CW-RX-FIX-TEST.dat`，已被 RX-TOUCH 接替。** [原验收与哈希](IC705_CW_RELEASE.md#rx-fix-候选同包仿真验收)。电脑从上次 KEYER 版在 B 运行开始，原厂更新程序写 A 和选择记录，保留引导、B、共享区；从同一份转存冷启动后由原厂任务收音译出 `CQ`。没有手动 A/B；不重测旧版升级与开机。

**原厂自然关闭音频许可时，RX-FIX 仍可解码。** 同一份更新器写成的虚拟 NOR，模拟 EEPROM 静噪设为 `255`、PTT 松开，原厂指令自行维持录音相关许可为 `0`，没有脚本改门。送入的 2,827 组模拟音频全部经原厂任务处理，零丢组，波形有 19 行起伏，显示 `CQ` 并退出；CW 面板与开放许可时逐像素一致。证据 `.analysis/cw-field-fix-1116/cold-stock-sql/{evidence.json,cw_decoded.png}`。旧的 `0`／`2` 受控用例已关闭，`2` 仅是边界值；不再追加同类模拟，不重跑更新、不另打包。现象与真机静噪／手咪状态不能直接对应。

**真机入口：** 第一次单选 CW DECODE 时选择框关闭但面板没出来；先开 KEYER 按 EXIT 再选可以进入，旋钮可调。原厂实际输入处理器 A/B 受控保留上一帧弹窗状态一轮：交付版出现选择框关了却没面板，RX-FIX 用原厂实时状态后首次打开。候选保留 KEYER、EXIT、QUICK；真机是否同因待验证。证据 `.analysis/cw-field-fix-1116/exact-{old,new}-lag/result.json`。

**音频主线：MK2 两版第一段解包未通过，公开加载器排查未取得镜像。** [本轮结果](IC705_CW_MK2_PICTURE.md#两版第一段解包与原厂加载器核查)：初代 7300 1.42 与 705J140 正对照通过；MK2 1.02、1.03 的 `0x38` 主控候选用两种已知旧格式和五种常见压缩均无有效输出及启动入口。初代解法的定长输出留下约 1.8 MB 未读输入，无启动表；不得把这个候选当成程序。已查四个 GitHub 仓库、官方 ZIP、USB／控制软件清单和日方更新服务；未找到可验证的 MK2 加载器或已解包镜像。证据 `.analysis/mk2-load-1116/{first-payload,public-loader-audit,rea-entropy}.json`；[CPU 段交叉证据](IC705_CW_MK2_PICTURE.md#第一段与主控载荷的交叉证据)仍有效。下次只有取得匹配的原厂加载器、经授权的可读镜像或新的已验证解包实现，才继续这条二进制线：先确认启动映射，再追 CW 音频和 DSP 返回类型。不要重复一轮旧格式猜测或已过的 705 更新／开机。不打包、不刷机。

**已排除 REA 的 Windows 限制是 MK2 提取的当前卡点。** [两版 WSL2 整包提取实测](REA_ANALYSIS.md#ic-7300mk2-两版原厂包的提取边界)中 Unblob 26.6.4 正常运行，1.02／1.03 都是 0 文件、0 区段，输入全长未分类；原件哈希一致。证据 `.analysis/mk2-rea-extract-1116/`。同版同引擎不重复扫描，不把 DAT 本体送入反汇编。

**真机音频对照已确认：原厂 AUDIO SCOPE 有波形、扬声器有声，CW 波形平。** [RX-FIX 故障 A/B](IC705_RX_AUDIO.md#原厂-audio-有波形后定位-cw-收音与软键)：同源 2,827 组模拟音频，原厂有取样，录音状态为 0 或 2 时旧版零入队，RX-FIX 全部入队、波形有峰值并解出 `CQ`，保留原厂录音及所有 TX 保护。原厂真实触摸处理器的回放中，连续全零代表松手时旧版按一下后不再理会触摸；候选左右软键与速度选择正常提交，旋钮和实体退出正常。尚未取得真机录音状态及触控数据；不要求用户重复已做的原厂 AUDIO 对照。

**上次交付：MK2 式单入口日版 1.40 测试包。** [同包电脑验收](IC705_CW_RELEASE.md#单入口的日版-140-构建)：`MENU → 原厂 KEYER 图标 → KEYER / CW DECODE`，保留已有 `EDIT/SET`；日英原厂 SET 在两块 LCD 缓冲均恢复四行文字，全屏瀑布开着时可经 MENU 走两条分支。电脑原厂更新器写虚拟 NOR，再从该 NOR 冷启动、用模拟录音槽输入解出 `CQ` 并 EXIT。文件 `.analysis/cw-mk2-merged-1115/delivery/705J140-CW-KEYER-TEST.dat`，12,259,086 字节，SHA-256 `da596f0ba9d201165a90f51816018f960280633b9f665cf3f27ffc023407e8da`。未新增手动 A/B。旧 QSB 版仍暂停交付。

旧独立入口缺字根因保留作为回归依据：[原厂驱动复现](IC705_CW_RELEASE.md#原厂驱动复现-set-缺字并验证画布切换)中旧按钮和位图按钮都在 MENU 最后留错画布，英文四行字体查找报 `0x1000`；撤掉补画或恢复原厂画布后恢复。不继续在旧独立入口上改绘图。证据 `.analysis/cw-field-triage-1115/native-vg-context-summary.json`。

| 状态 | 已有证据与操作约定 |
| --- | --- |
| **用户已定范围：CW 只解国际摩尔斯** | [新版验收](IC705_CW_DISPLAY.md#和文日语摩尔斯接收)：删除「和文」按键、译码和片假名绘制；第 1 页原位置留空。日英显示语言／系统语言四种组合均在点过空位后解出 `CQ`，语言配置不变。证据 `.analysis/cw-no-wabun-1115/languages/language-evidence.json`。不继续复刻 MK2 的和文功能。 |
| **历史 RF 对照：后续绘图减负已由 D3 完成** | [同场射频验收](IC705_CW_RELEASE.md#原厂射频频谱和瀑布开关-cw-对照)：两组经 705 原厂 DMA、接收、绘图与 LCD 各显示 48 次频谱、12 次新增瀑布行，最长相邻间隔同为 12／48 个模拟循环；开 CW 时解出 `CQ`，总 LCD 提交 50→78。无板级耗时模型。后续已量化并减少重复绘图和自动提交，见本页开头 D3；不再把该量化当成下一项。历史证据 `.analysis/cw-rf-live-1115/acceptance/evidence.json`。真机卡顿改善仍待实测，不重复升级或开机。 |
| **当前 CW 连续操作电脑回归通过** | [同场操作验收](IC705_CW_RELEASE.md#电脑连续操作验收)：不靠脚本强制刷新，原厂任务完成 `SET`、`AUTO/WPM → LOCK`、旋钮调谐、接收波形／`CQ`、实体 `EXIT` 和原厂 QUICK 不被遮挡。移除和文后同样通过。`20 WPM` 来报在此操作回放中估成 `17 WPM`，速度另行核对。证据 `.analysis/cw-no-wabun-1115/live/evidence.json`。 |
| **QSB 测试 DAT 已退回：电脑回放通过，真机运行未通过** | [真机与电脑对照](IC705_CW_RELEASE.md#qsb-版真机退回)。历史测试 DAT：`.analysis/cw-fade-1115/delivery/705J140-CW-QSB-TEST.dat`，SHA-256 `10cd23ffcc579006d832bccfc3e35ef0405f3b2ba0bc59e0f15aac246a4925a4`。同包电脑安装和冷启动通过，证据 `.analysis/cw-fade-1115/stock-dat/`；不重复。优先核对原厂菜单文字与接收、旋钮和软键，41 系列独立恢复仍未验证。 |
| **跨机型省工点：复用 705 原厂 475 点频谱** | [两机接口对照与局部实跑](IC705_CROSS_MODEL_REUSE.md#cw可以沿用的原厂部件)。705 和 MK2 对外共用 475 点格式；日版原厂 ARM 对相符且齐备的模拟块发布全部 475 点，错标记和少一块都不发布。借用初代 7300 的测试刺激思路，未照搬不同板级协议，也未重写原厂瀑布。仅在发现可对齐的原厂 DSP 核心时评估替换译码。 |
| **真机断点：日版 41 可进出 CW，盖菜单已在电脑修正** | [真机观察与专项对照](IC705_CW_RELEASE.md#cw-页软键及波形未通过)：退出全屏瀑布后有入口；实体 `EXIT` 正常，`SET` 和 `AUTO/WPM` 无反馈、波形平、试转主旋钮未见频率变化；照片证实 CW 遮住原厂 `MENU/QUICK`，另观察到频谱偶尔卡顿。[源码修复](IC705_CW_RELEASE.md#cw-遮挡原厂菜单已在电脑修正)通过原厂四键分派和 31 帧回归；未生成新 DAT。全零触摸间隔只在电脑复现软键症状，实体触摸格式、原厂自动提交、收音和帧率仍待核对。 |
| **MK2 原厂操作已核实；705 单入口实验通过** | [原厂操作与固件对照](IC705_CW_MK2_PICTURE.md#cw已取得两版-mk2-原厂固件)：CW 模式在 MENU 内共用一个 `KEYER/DECODE` 图标，选 KEYER 或 CW DECODE；也可短点直达、长按选择。705 实验只做默认的两项选择，尚未改原厂图标文字。两份 MK2 官方 `DU3` 与初代解析器不兼容；没有证据能直接移植 MK2 的 DSP。 |
| **已导出：与电脑验收字节一致的候选 DAT** | [打包记录](IC705_CW_RELEASE.md#同一-cw-dat-的-rza1-仿真)。`.analysis/cw-dat-delivery-1115/705J140-CW-TEST.dat`，12,259,086 字节，SHA-256 `c512cc0916f4a99f563a63a13f6052b9e01bc44712719d7badb4c62f0626c545`，已落盘读回和独立核验。保留原厂引导和版本值；没有 SQ6EMM 手动 A/B。后续构建可加界面标记 `CW TEST 02` 区分版本。电脑更新和启动验收不重跑。 |
| **当前断点：SQ6EMM 外置编程器路线尚未匹配 41 系列** | [首帖、Flash 文档和器件对照](IC705_THIRD_PARTY_PRECEDENT.md#sq6emm-的外置编程器路线与日版-41-系列)。事故原帖确认需直接写 Flash；同型号文档详述板外读写，未确认事故机或用户机的板版及原板恢复结果。下一项验收是核对用户实际板号、主 NOR、只读双读，并取得同修订板不开机恢复的证据；不重复电脑仿真或用唯一的电台制造故障。 |
| **已通过：同一日版 CW DAT 由原厂更新器安装、重启并解出 CQ** | [RZ/A1 仿真](IC705_CW_RELEASE.md#同一-cw-dat-的-rza1-仿真)：运行中的未改 J140 自行验包、写备用 B 和选择记录、请求复位。引导、原在用 A 和共享区无擦写。用写成的同一份虚拟 NOR 从空应用 RAM 冷启动，LCD 显示 `CQ`／20 WPM，EXIT 回首页。证据 `.analysis/cw-stock-dat-1115/evidence.json` 与 `cw_decoded.png`。这条电脑验收已关闭，无需重跑。 |
| **已验明：现有 CW 电脑包不能供原厂更新器使用** | [同版本只读对照](SAFETY_AND_RECOVERY.md#同版原厂预检拒绝-cw-电脑包)在相同的日版 1.40 虚拟版本状态下，原厂程序接受官方 DAT 文件头，却在读到 CW 电脑镜像的前四个字节后立即拒绝。无 NOR、无写入。证据 `.analysis/cw-release-header-1115/stock-vs-pc.json`。 |
| **已区分：原厂更新有条件保留引导，没有保证只换主程序的官方入口** | [原厂双向逐区写入](IC705_CW_RELEASE.md#保留原厂引导的安装核查)：引导匹配时两向均无引导、在用主程序或共享资源擦写，只擦写待用位置和选择记录；引导不匹配时同一官方更新器可擦除引导。证据 `.analysis/j140-stock-write-scope-1115/evidence.json`。同一 CW DAT 已通过引导匹配条件的电脑验收；真机仍另需独立恢复。 |
| **已排除：CW 主程序占用的存储空间不足** | [原厂包实测](IC705_CW_RELEASE.md#日版-140-原厂包主程序空间实测)：已在虚拟闪存启动的 CW 主程序压缩后多占 172,231 字节；按 64 KiB 取整后，离下一处原厂数据仍有 139,264 字节。该空间测量见 `.analysis/cw-dat-capacity-1115/evidence.json`；原厂更新器接受同一 CW DAT 的新证据见首行。 |
| **第三方日版先例已复核** | [论坛、仓库与原厂文件对照](IC705_THIRD_PARTY_PRECEDENT.md)：日版有用户自述跑过改版，其中实测新功能的一台以前做过硬件地区改动。作者自己的 IC-705 开发事故需要直接处理 Flash。本地重算原厂日、欧两版共六个摘要，与其基准一致；引导相同、主程序不同，清单仅给欧版列 SD 应用。证据 `.analysis/cw-precedent-1115/official-inputs.json`。未找到日版接收 CW 的安装入口或同版整板恢复实证。 |
| **已核实：第三方日版发布清单明确列出开机手动 A/B** | [A/B 的适用与边界](IC705_THIRD_PARTY_PRECEDENT.md#开机手动切换-ab)：`705J140.dat` 的 `20261113v1` 可作为“CW 主程序失败时仍能手动选回原厂”的设计参考；公开报告未复验未改日版 41 系列从损坏主程序切回。首次刷写其引导失败、引导自身损坏仍须独立恢复；不采用含发射范围改动的公开构建。 |
| **已核实：A/B 共用区在九份日版都一致，较早包的外围组件仍有差异** | [只读对照](IC705_THIRD_PARTY_PRECEDENT.md#原厂-ab-共用区实测)的 60 个共用扇区逐字节一致，原厂 1.32→1.40 对照回放未擦写该区。部分较早版本的 DSP／WLAN 内容与 1.40 不同；手动选 A 不等于恢复整机旧版。接收 CW 优先以同版 1.40 为基准、保留共用区及外围组件。证据 `.analysis/cw-ab-shared-1115/evidence.json`。 |
| **已通过：在同一块虚拟闪存从日版 1.40 原厂升级到 CW 电脑版** | [完整试验](IC705_BOOT_CW_JOIN.md#同一块虚拟闪存从原厂升级到-cw)：原厂版实跑到首页并打开 KEYER；电脑版安装器拒绝坏包，写好新区但未切换时原厂引导仍选原厂区。切换后，原厂引导从新写入的闪存装入 CW 程序。LCD 显示 `CQ`，KEYER 仍在，EXIT 回到与旧版相同的首页。证据 `.analysis/cw-upgrade-1115/evidence.json`。写入由电脑版安装器执行；原厂 SD 更新器还没有可验证的 CW 安装路径。 |
| **已通过：B 主程序头不可读时，模拟器改选 A 仍回到原厂** | [同一虚拟 NOR 回退实测](IC705_BOOT_CW_JOIN.md#b-读失败时退回原厂-a)：B 健康时解出 `CQ`；封住 B 的头部读取后，选 B 停在引导。故障留在 B，由宿主只改选 A，原厂主程序摘要及 HOME、KEYER、EXIT 画面均与安装前相同。证据 `.analysis/cw-ab-rollback-1115/evidence.json`。未验收原厂 SD 安装 CW 或引导坏后的独立恢复。 |
| **已排除：原厂日版 1.40 的电源键可以改选 A/B** | [12 组原厂引导实跑](IC705_BOOT_CW_JOIN.md#原厂电源键不会改选-ab)：长按设置供电保持，但默认 A/B 保持不变。默认 B 且主程序头不可读时，短按和长按同样停在 B，应用 RAM 仍为空。证据 `.analysis/cw-ab-stock-power-key-1115/evidence.json`；不开机的独立恢复仍是门槛，不再重复原厂长按试验。 |
| **已复现：共享引导擦除后，A 和 B 都无法从原厂路径启动** | [原厂更新器擦除后的复位实测](SAFETY_AND_RECOVERY.md#共享引导被擦除时两份完好的主程序都无法启动)：让原厂 1.40 擦除引导扇区后取快照，两个默认区均在执行首条指令时停下；两份主程序和标记均完好。只在模拟内存补回引导，两组都到达原厂应用入口。证据 `.analysis/j140-boot-sector-cut-1115/evidence.json`。引导故障的电脑验收关闭；实机独立恢复仍需新证据，无可刷写包。 |
| **已通过：原厂更新完成与复位请求，外围版本相同时只更新主控** | [同一官方包的组件、提示与复位对照](SAFETY_AND_RECOVERY.md#组件版本对照完成提示与复位请求)：原厂预检选 A，写任务关闭文件并正常返回，UI 请求完成提示，原厂关机末段发出看门狗复位。电脑收到该请求后用写成的 NOR 开到同一个原厂首页。模拟了任务应答和计时；未画完成框、未模拟实体介质或完整关机。只改某个模拟版本的对照分别选中了 C 和 D，但没有执行这两个写入分支。证据 `.analysis/j140-stock-virtual-install/complete-restart.json`。 |
| **已通过：官方 1.40 正向及反向更新的六个启动检查点** | [用原厂更新器写出的虚拟 NOR 冷启动](SAFETY_AND_RECOVERY.md#原厂写入中断后的两向冷启动)：目标首扇区刚擦完，两组仍选旧位置；启动标记刚擦完则都选第一位置，在反向更新中它已是写好的目标。六次都解出与官方 1.40 一致的主程序。未证明擦写中途掉电安全，或存在独立的真机恢复。证据 `.analysis/j140-stock-power-cut-1115/final.json`。不再重复这组官方包检查点来替代 CW 同包验收。 |
| **已通过：原厂日版 1.40 写主控并从实写结果冷启动** | [安装与启动证据](SAFETY_AND_RECOVERY.md#用原厂日版-140-写入-虚拟-nor-并冷启动)：原厂代码读取未经修改的 DAT，擦写 A 组和启动标记并通过原厂 MD5；独立对比全部 16 MiB 一致。从起初为空的应用内存，原厂引导用写出的同一块虚拟闪存开到首页，KEYER 和 EXIT 均通过。仅模拟文件接口与所需外设；未验证原厂菜单发起、其他组件的选择与写入或自动重启。证据 `.analysis/j140-stock-virtual-install/evidence.json`。 |
| **已通过：原厂版和 CW 版从虚拟闪存冷启动** | [同一次模拟启动、命令和对照](IC705_BOOT_CW_JOIN.md#虚拟闪存冷启动验收)。从空应用内存开始，原厂引导直接读取压缩程序并解包到 RAM，两版均通过字节校验并上屏。原厂版的 KEYER、CW 版的 `CQ`／20 WPM，以及两版的 EXIT 回首页均通过。缺少模拟闪存中的主程序头时没有上屏。证据 `.analysis/cw-nor-cold-boot/`。 |
| **已通过：含 CW 的日版 1.40 打包镜像从主 CPU 复位启动** | [镜像、代码复用检查与命令](IC705_BOOT_CW_JOIN.md#打包镜像启动验收)。在模拟器启动前装入 `.ic705sim`，由来宾创建 CW 线程。原厂音频任务读完 2,827 组模拟 DMA，LCD 显示 `CQ`，机身 EXIT 返回原首页。旧的 HOME 后挂接回放是对照，不代表这次的启动方式。证据 `.analysis/cw-packaged-boot-1115/run/`。 |
| **已确认：CW 不改顶部状态栏** | 打包启动图的顶部状态栏与未改原厂 1.40 对照逐像素相同。用户图对应 `.analysis/cw-style-current/native/05-receiving-again.png`，仍为 CW 布局参考（旧图中的「和文」已从新版移除）。无线图标遵循原厂状态。 |
| **关闭：用原厂 TX 标志的状态控制 CW** | 日版 1.40 的原厂实心 TX 和 CW 共用发射回报；按键与请求可以早于图标。电脑回放验证按键时立即停收、拉平连续波形、保留文字；松键后等发射回报清除再恢复，首个单点 `E` 正常。灰色图标始终不变时仍正确暂停和恢复；接收静音虽是平线，仍继续处理音频。证据见 [收发与波形](IC705_RX_AUDIO.md#用原厂-tx-图标的状态停解码) 和 `.analysis/cw-stock-tx-source-acceptance/evidence.json`（19,142 组模拟 DMA，17 帧）。仅在 TX 相关逻辑变更、出现反证或用户明确重开时复验。 |
| **已通过专项验收：原厂 HOME → MENU → CW → EXIT** | [原厂调度回放](IC705_RX_AUDIO.md#用原厂界面任务绘制-cw-译文和右侧波形)由原厂任务选 HOME、MENU，新增按钮和 CW 页使用原厂图形/字形接口；波形是解调 PCM 的连续曲线。[共用挂接函数](IC705_BOOT_CW_JOIN.md)已验证保留原厂任务上下文，后续无需重建系统和原厂任务。目前仍是隔离调度回放。 |
| **原厂 HOME → MENU → EXIT 的旧配置对照已通过** | [双组只读验证](IC705_SD_RESOURCES.md#冷启动后用机身-menu-和-exit-导航)：以原厂默认屏保修正仿真配置，只送原厂键样本，不改来宾页号。原厂识别 MENU、绘制并提交菜单；EXIT 回到字节相同的 HOME。无键对照保留 HOME，无持久写入。该对照仍显示合成 `WX-00`。 |
| **连续冷启动已通过 VFO A／7.030 MHz／CW → 原厂 KEYER 菜单 → EXIT** | [原厂首页、菜单与退出](IC705_BOOT_CW_JOIN.md)从模拟 EEPROM 读入 VFO 有效位、WX 关闭、MENU 第一页，原厂自行生成频率和 CW 图标。MENU 实际画出 `KEYER`，EXIT 返回完全相同的 LCD 帧。未操作电台、未写持久存储。仍未加载 CW 扩展。 |
| **连续冷启动通过原厂 VFO → MENU → CW → EXIT** | [接合实跑与命令](IC705_BOOT_CW_JOIN.md)：CW 沿原厂路径关闭菜单；首帧上部保留 VFO 全部像素、底栏在第一页。机身 EXIT 返回逐字节相同的首页。串口仅模拟发送入口，无对端、无持久写入；该界面专项未送测试音。 |
| **IC-7300MK2 原厂布局与三档速度通过电脑专项验收** | [原厂操作、界面与 1.03 固件对照](IC705_CW_MK2_PICTURE.md)和 [J140 实跑](IC705_CW_DISPLAY.md#自动估速与锁速)：原厂风格的绿字左栏与右侧连续波形、点 WPM 选择 `AUTO/LOCK/MANUAL`；24 WPM 来报时自动跟到 24，锁定保持 20；手动读取 705 原厂的电键速度，冷启 `T 0` 正确，不改原厂设置。保留机身 EXIT、KEYER、RTTY 和已验收的 TX 行为。MK2 与 705 同为 SHARC 家族；尚无可直接移植的组件。 |
| **MK2 五键、HOLD/CLR 和右侧双窗已在 PC 接通** | [原厂底栏与双窗](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)使用 705 原厂 RTTY 边框和字库。HOLD 只冻结译文，1 秒清除。右边绿线显示连续接收音频，旁边是音频频谱和蓝色瀑布。600/900 Hz 新旧轨迹在两路结果位置相同，见 `.analysis/cw-native-dual-window-1115/evidence.json` 及截图。键位现状见本页末尾。 |
| **同一次冷启动已从音频解出并显示 `CQ`** | [静噪对照与连续回放](IC705_BOOT_CW_JOIN.md)：修正模拟手咪和模拟 EEPROM 静噪后，原厂自行打开收音门。`--startup-cw-rx-test` 正式复跑逐字节核对 2,827 组模拟 DMA，212 个完整块后 LCD 显示 `CQ`/20 WPM；机身 EXIT 返回进入前的同一画面。保存请求只进模拟器内存，无持久写入。证据 `.analysis/ic705-emulator/j140-cold-rx-cq-final-1115/`。 |
| **词间变速已通过；手键初步改善，可刷写交付未通过** | 两组跨 12/28 WPM 的词间突变为零错字；[短间隔手键优化](CW_BASELINE.md#缩短直键字母分隔门槛)将同一人工直键样本从 50 降至 20 个错误／282 字，ARRL 仍为零错字／670 字。手键需另一位发报者的样本；词中突变与冷启单独一划仍未通过。日版可部署入口及[独立恢复](SAFETY_AND_RECOVERY.md#独立恢复的验收项)仍未验证，目前无可交付刷机包。 |

**底栏与双窗已复验：**五格沿用 705 原厂 RTTY 的按钮素材和位置，CW 页按 MK2 的次序和 `HOLD/CLR` 操作，保留机身 `EXIT`。右侧固定为连续接收音频和音频频谱／蓝色瀑布。[电脑截图与两机对照](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)（`.analysis/cw-layout-visual-1115/`）：面板 19,661 组、原厂任务 21,464 组均通过。除非用户要改外观或补实际功能，不再重做布局。

底栏和右窗最新复验（`.analysis/cw-user-visual-check/`）：CW 两页的五格边框和间距均与同次回放的 705 原厂 RTTY 一致；PC 面板跑过 19,661 组模拟音频，原厂界面任务跑过 23,148 组、26 张画面。新版 640 ms 波形同时显示一划、空白和一点；同一次回放核对了 600→900 Hz 的新旧瀑布轨迹。看图用 `native/05-receiving-again.png`，原厂底栏对照用 `panel/stock-rtty.png`。验收限电脑；下一项仍是接收译码质量及安装、恢复两个独立关口。

底栏和双窗的用户验收口径已补入[界面记录](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)：底栏用 705 的五格原厂外观，按键职责参考 MK2；保留实体 EXIT，不加 ACCESS；右窗用连续接收音频和独立的音频频谱／瀑布。灰键是否接通、能否真机安装另行验收，不按外观通过计入。

**定频与门限已接进 705 实验 `ADJ`：**[同一次原厂 DMA、线程和 LCD 对照](IC705_CW_DISPLAY.md#adj频率和门限)，61,440 组输入、4,608 次解码。宽带 `~~~`，定频固定门限仍有错，定频自适应显示 `CQ TEST 123 DE IC705`／20 WPM。频谱标线可移动，原厂 7.030 MHz、KEYER 20 WPM 不变，机身 EXIT 丢弃本次设置。证据 `.analysis/cw-adj-j140-final-1115/evidence.json`；面板三档速度、默认布局和收发回归已通过。独立滤波实验 `.analysis/cw-filter-final-1115/evidence.json` 的 ARRL 0/670；NW6V 直键仍需较高门限，同频未通过。

**`FILTER AUTO` 已接入日版 1.40 电脑回放：**[自动跟音实跑](IC705_CW_DISPLAY.md#auto-跟音与-fix-对照)在背景噪声和较弱邻台下从 600 跟到 900 Hz，完整显示 `CQ TEST DE IC705`；同一双台样本中 `AUTO` 抄强台、`FIX` 抄指定弱台。原厂音频调度验收 97,440 组无丢失，新增缓冲在模拟 TX 期间清除，冷启动、底栏、三档速度和重绘复跑通过。ARRL 练习录音直送 ARM 队列 670 字零错；整段模拟 DMA 遇宿主异常，不能计作长录音整链通过。证据 `.analysis/cw-auto-track-1115/`。

**恢复取证已缩小范围：**[逐线复核](SAFETY_AND_RECOVERY.md#维修图核实主控时钟两套-flash-与日版适用范围)排除 `CP706` 是 JTAG，确认 WLAN 模块另有 4 MiB Flash；所查板版批次表不能用于匹配用户日版。证据 `.analysis/recovery-board-map-1115/`。第三方同型号已有主控 NOR 实物记录，同修订原板的独立恢复仍缺。[日文维修核对单](IC705_REPAIR_INQUIRY.md)留档，未发送。

**已补 40 米真实实收和独立转写：**[两次通联验收](CW_BASELINE.md#40-米通联实收验收)，第 7 课一组片段 `FIX 580`、门限 3400 为 1/120（忽略空格），第 3 课同一门限为 47/61，不能默认使用。用 J140 收音任务和原厂界面回放第 7 课 22,000 组无丢组，正确显示两组呼号的字母数字，仍有呼号内空格；没有资料确认是直键。宽带能量纯度方案伤及已验收的弱台和干净样本，已撤回；原弱台、ARRL、NW6V 和 J140 `ADJ` 回归复验通过。证据 `.analysis/cw-offair-varc/`。

**局部噪声调整已通过电脑回归；连续慢漂移已验收：**[两课实收与空格专项](CW_BASELINE.md#局部噪声门限与空格评分)固定 580 Hz 与同一个低门限，错字 36→19／61、64→34／120，背景误字 67→35。弱台、100/200 Hz 强邻台、ARRL 0/670、NW6V 20/282 不回退，第 4 课未参与调参的练习片段仍为 0/49，但有 39 个多余空格。原厂任务 `--adjust-screen` 148,960 组无丢失，600→800 Hz 慢漂移全过程 `AUTO` 抄对，`FIX` 漏收；屏幕常规 `--screen` 和 22,000 组实收面板复跑通过。证据 `.analysis/cw-local-noise-1115/`。呼号屏幕仍有 6 个多余空格；拉长统一分词门槛会连词，独立分词试验也未作为默认改动。

**自适应分词进入电脑版：**[实收停顿与逐项评分](CW_BASELINE.md#按发报节奏分词)第 7 课 3400 门限同一正文 61→11 个多余空格、另失 3 个词间空格，字符与背景误字不变；J140 屏幕两组呼号从 6→2 个多余空格。意大利独立桨键录音选中的两段呼号 0/27、空格也正确；未覆盖该录音全段。原厂调度、电脑面板的 TX/RX 恢复、三档速度、合成变速、ARRL 和 NW6V 通过或保留原成绩；冷启动仍从原厂收音显示 `CQ`，机身 EXIT 回原厂首页。证据 `.analysis/cw-gap-training-1115/*-v6/`。第 4 课长停顿练习和冷启孤立 `T/0` 仍未解决。

**冷启 `0` 和独立实收复验完成：**[评分和证据](CW_BASELINE.md#冷启识别-0-与侧摆键实收)：15/20/25 WPM 的 `0`、`5` 均正确；20 WPM 单独 `T` 与慢三倍的 `E` 可有完全相同的波形，AUTO 仍报 `E`，不再尝试只用一个音硬猜。ARRL 0/670、NW6V 20/282 保持；日版 `--screen` 21,464 组，冷启显示 `CQ` 及 EXIT 通过。40 米 SSN 实收开场 `FIX 640` 0/34、空格全对，J140 面板 64,600 组无丢；自动落在 650 Hz，把第二个 `AA7FV` 抄成 `AA7FU`（1/34），同样错于固定 650。另一个电键明确的 N1EA 侧摆演示 4/18，不能当成实收。证据 `.analysis/cw-initial-1115/` 和 `.analysis/cw-sideswiper-1115/`。

**AUTO 细化和长行不盖波形均通过：**[自动选音](CW_BASELINE.md#自动选音细化)复用频谱从 50 Hz 选点细化到 10 Hz；SSN 的 34 字及空格从 1 错到全对，两个其他实收截段结果保持。原厂调度 148,960 组无丢、换台及慢漂移通过，常规回放和冷启 `CQ` 也通过。[长行](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)沿用原厂字宽，实收和三种宽窄组合均不侵入右窗。证据 `.analysis/cw-refine-1115/`。

**布局要求已确认并复跑：**[三张对照图与电脑入口](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)。705 原厂 RTTY 五格底栏两页边框逐像素一致，保留机身 EXIT；右侧中间是连续接收音频，最右是频谱和瀑布。新录音音调覆盖旧轨迹时，旧线仍能在下方看到；冻结只停文字。

**连续接收已实测：**[三组录音验收](CW_BASELINE.md#连续接收验收)以同一模拟器从进入页面开始计时。SSN 的 AUTO 1/63 且空格全对；VARC 以同样低门限 AUTO 和 FIX 都有 18/49，固定音调并提高门限后 0/49，但 30 秒背景仍出现 5 个误字；N1EA 的明确侧摆键演示三档均出现大面积漏字。证据 `.analysis/cw-continuous-1115/`，记录所有字符（包括滚出屏幕的内容）、误报和首字延时。

**快手键拆分验收：**[计时与短停顿对照](CW_BASELINE.md#快手键区分速度估错与短停顿合并)。同一段 N1EA 原录音，日版面板的 AUTO 由 67/81 降至 46/81；独立调到 MANUAL 24 WPM 为 14/81。11.22 秒过长首音不再导致估点长由 70 ms 跳到 140 ms；但末段快报 AUTO 仍 41/41，MANUAL 为 5/41。从 59.5 秒重新进样也无法自动正确估速，另外已证明 5–10 ms 的停顿可能被合并。基准回归保持，证据 `.analysis/cw-fast-key-1115/`。

**快报已能从连续漏字中恢复：**[窄条件重估及回归](CW_BASELINE.md#错把多字连成一字后的自动恢复)。只在同一字符已装进七个以上点划并出现停顿时恢复。日版面板定频且自动估速 46→26/81，12→24 WPM／310 ms 合成变速由 15→7/24，原标准变速、弱信号及三组实收回归维持。更激进版本虽然有 11/81，伤及普通慢快切换及 VARC，已撤回。证据 `.analysis/cw-speed-restart-1115/`。

**波形能同时看清点和划：**[原厂调度画面与复跑命令](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)把波形窗口从 20 ms 改为约 640 ms，按真实 PCM 的正负峰值绘图。电脑面板和原厂任务都测得长划约为短点三倍，中间留有静音；五键、瀑布、TX 清空、恢复 RX、长短按和退出均复验。冷启动仍显示 `CQ`，EXIT 回原厂首页；9,840 组重绘压力无丢失。证据 `.analysis/cw-wave-640/`。该布局验收关闭，除非改动波及对应路径或用户要求重开。

**短停顿独立对照完成：**[实录评分](CW_BASELINE.md#极短停顿与两份手键对照录音)的窄条件试验在 5／7 ms 合成题中由 0/10 提升为 10/10，但三份手键录音成绩未提升；较松的版本使 N1EA 自动档倒退。保留原检测器。独立的 F6UIG 录音经过原厂任务，`AUTO` 8/68，给定 17 WPM 为 0/68，两者仍多 5 个空格。证据 `.analysis/cw-gap-resolution-1115/`。

**自动估速改善已进入电脑试验版：**[同音频对照](CW_BASELINE.md#自动估速防止长点拖慢和短点翻倍)。收音前端不变；重估要求真正的长短音证据，正在拼字时不让一个过长的点拉慢下一次字间判断。J140 原厂任务回放 N1EA 26→18／81、F6UIG 8→2／68，F6UIG 多余空格 5→8；弱信号、强邻台、标准变速、锁速、冷启动与退出复验。证据 `.analysis/cw-auto-estimator/`；更激进的版本对 24→12 WPM 有回归，未采用。

**速度重估分词已复验：**[同音频评分](CW_BASELINE.md#速度重估和长字间隔的分词)。日版 F6UIG 多余空格 8→1，字符 2／68 和全部真实词间空格不变；长停顿练习 39→10，字符仍 0／49；第 7 课较高门限 11→8，字符 1／120、3 个已有漏空格保持，面板两组呼号仍多一处内部空格。N1EA 18／81、NW6V 20／282、ARRL 0／670 和快慢切换维持；原厂绘图、冷启动 `CQ` 与 EXIT 通过。证据 `.analysis/cw-spacing-v2/`，没有刷写包。

**已证实当前试验版地址不能在原厂映射下使用：**[原厂 ARM 地址映射和内存预算](IC705_CW_MEMORY.md)重放建表及启用例程，原厂数据读取和指令执行对照通过，三个 CW 试验地址全部触发异常。当前预计 44,772 字节，没有确认可分配空间。脚本 `tools/probe_705_cw_address_map.py`，复跑证据 `.analysis/cw-deployment-budget/`。已核实 iUSE 与维修中心分工；官方批次音频提示不提供主板修订映射，安装和独立恢复仍待[厂商答复](IC705_REPAIR_INQUIRY.md#官方咨询渠道复核)。

**CW 线程栈通过电脑专项验证：**[原厂栈分配和实测](IC705_CW_MEMORY.md#原厂-rtx-栈分配和实测)。原厂实际分配 4,096 字节，另有 8 字节分配头；抢占时最深写入 212 字节，41 次重画和 148,960 组自动跟音输入最深写入 208 字节。原厂地址映射开启后，另测同一块栈的首尾均可按原物理地址读写。证据 `.analysis/cw-stack-audit/`。测的是工作线程栈，不包括 UI 栈峰值；其余约 40 KiB 的代码、状态、画布仍未迁入原厂地址布局。

**波形和瀑布画布已通过原厂分配与释放验收：**[同次冷启动及固定画布对照](IC705_CW_MEMORY.md#原厂分配波形及瀑布画布)。原厂 UI 分配 22,080 字节并完成 5 次拷贝，接收显示 `CQ`，按机身 EXIT 归还画布。两组 12 张 LCD 帧及退出时的空闲清单逐项一致；另用原厂 MMU 单独读写画布首尾，通过。证据 `.analysis/cw-stock-canvas-final/`。冷启动仍是平坦映射，扩展代码和会话状态仍在试验地址。

**4 KiB 会话状态已迁入原厂分配：**[冷启动与地址验证](IC705_CW_MEMORY.md#原厂分配-cw-会话状态)。原厂分配 4,096 字节（含管理开销共 4,104），不映射旧状态地址；同一次冷启动接收 2,827 组模拟 DMA 并显示 `CQ`，12 张 LCD 帧和 5 次画布拷贝均与对照一致。按 EXIT 只释放画布，仍在等待的 CW 线程保留一块状态。原厂映射下单独检查状态、栈、画布的两端可读写。证据 `.analysis/cw-stock-state-final/`。

**原厂装载边界及 MMU 冷启动已通过：**[装载回放](IC705_CW_MEMORY.md#原厂引导装载边界)验证日版 1.40 与 1.32 输出末端分别为 `0x20369ABC` 与 `0x2037CE20`，原厂解包未写到 `0x20380000` 前的剩余区；这不证明空间归属。[保持原厂地址映射的回放](IC705_CW_MEMORY.md#原厂地址映射开启的冷启动对照)启动到 VFO A／7.030 MHz／CW，MENU 画出 KEYER，机身 EXIT 回原厂首页，与平坦对照 8 幅 PNG 完全一致，无持久写入。证据 `.analysis/cw-stock-mmu/`。本次未加载 CW 扩展。

**原厂地址映射下的 CW 冷启动验收通过：**[装载与实跑](IC705_CW_MEMORY.md#原厂地址映射下运行-cw)。原厂分配器保留 14,464 字节专用块；只在电脑把 14,400 字节测试程序放入，原厂建立并保持页表。2,827 组模拟音频解出 `CQ`，5 次波形／瀑布像素拷贝和 12 张 LCD 帧与平坦对照相同，EXIT 回首页并归还画布。证据 `.analysis/cw-native-map-1115/evidence.json`，原厂 DAT 未变。首次画布对齐不同导致拷贝路径差异，保留为日后真实多场景测试项。界面与原厂映射这两项都无需从头再做。

**已关闭电脑画布地址问题：**[四种画布位置实跑](IC705_CW_MEMORY.md#波形与瀑布不依赖固定画布地址)让同一冷启动分别覆盖原厂分配器返回地址的四种对齐。每次 2,827 组音频、12 个 LCD 帧、5 次曲线／瀑布拷贝均通过，EXIT 归还原指针。证据 `.analysis/cw-canvas-placement-1115/placements.json` 与四份对照。用户看的[整页帧](../.analysis/cw-user-visual-check/native/05-receiving-again.png)与[原厂 RTTY 底栏](../.analysis/cw-user-visual-check/panel/stock-rtty.png)保持原样。

**原厂操作对照：SET 的三项接收配色已验收。**[设置页、原厂接收画面和命令](IC705_CW_DISPLAY.md#set接收显示配色)：23,178 组原厂调度回放、19,661 组电脑面板回归；修改三个颜色时仍然接收，恢复默认和机身 EXIT 通过。显示语言、系统语言和 KEYER 保持不变。

**底栏与右窗保留原厂布局。**[原厂画面对照](IC705_CW_DISPLAY.md#原厂底栏冻结译文和右侧双窗)：底栏用 705 原厂素材，机身 EXIT 退出；一划、一点和中间静音同窗，600→900 Hz 的新旧瀑布轨迹可辨。以前做过和文电脑回放，现已按用户要求去掉。`TX MEM` 仍占位，属于发射功能。

**原厂引导的自动回退已做双向对照：**[9 组启动试验](SAFETY_AND_RECOVERY.md#排除用另一份主程序自动回退)，两个位置轮流损坏、另一份完整，原厂引导都未自动换。内容不完整时仍准备执行损坏的主程序；头部全擦除时在解压前停住。官方 DAT 未变。原厂的两个启动地址不能当成后备系统，SD 菜单更新也不能当作独立恢复。

**原厂更新首个改写请求已查清：**[8 组只读 NOR 回放](SAFETY_AND_RECOVERY.md#普通更新会先动哪里)确认日版 1.40 的原厂包在匹配分支检查首个引导扇区，选择未启动的主程序，并检查共享尾段；任一有差异都可能触发改写。只备份主程序不足以恢复。测试停在请求前，原厂 DAT 和模拟 NOR 未改；证据 `.analysis/cw-release-update-intent-1115/first-write.json`。不再复做相同的地址和首写测试。

**已验证原厂设置备份的覆盖边界：**[日版设置恢复回放](SAFETY_AND_RECOVERY.md#原厂设置备份能还原什么)用 Icom 官方日版 ICF 跑过 9 组，8 个历史记录位置均发起设置写回请求，但没有碰到实测读过的 5 个 EEPROM 启动区间。写请求在排队前截断，未操作电台。结果 `.analysis/cw-backup-scope-1115/evidence.json`。原厂 ICF 单独保存设置与信道，原板 NOR、两颗 EEPROM 另行核对。

**GitHub 扩搜和实物筛选完成：**[核查记录](IC705_THIRD_PARTY_PRECEDENT.md#github-扩搜去重后留下的线索)比对了 3 个派生仓库：无独有提交。AetherSDR／ggmorse 可以作电脑接收解码对照。两组实物照片辨认出不同主板 `B-8984F MAIN`、`B-9913A MAIN-A`，均见同型号主控；前者另有主控 Flash 的实物近照。证据 `.analysis/github-followup-1115/public-sources.json`。公开资料仍未把用户日版所属批次和两种板号关联起来。

**日版批次与主板筛选已取得实物证据：**[批次与试验板筛选表](IC705_BOARD_MATCH.md)确认一台 2020 年末购买的日版实物用 `B-8984H MAIN` 与 `4951A`；另一块 `B-9913A MAIN-A` 确认用 `TLV320AIC3105`，尚缺同机背标。Icom 明示日版 `#31` 的音频兼容范围，但未公开它和这些板号的对应。原厂日版 1.24、1.26、1.40 的 64 KiB 引导逐字节相同，1.24→1.26 的 A／C 组变化；证据 `.analysis/japan-board-match-1115/stock-version-compare.json` 及同目录照片清单。不能用相同引导、蓝牙版本或技适号判同板，也不能以原厂旧包作为独立恢复证明。

**用户机身分组已关闭：**背标照片确认日版 IC-705，序列前缀 `41`，技适号 `002-200086`；日本经销商有 `#41` 的同型号销售记录。Icom 降级公告只明示 `#31`，`#41` 的兼容结论与主板修订均未确认。已在[筛选表](IC705_BOARD_MATCH.md#用于验收的两步)记录，只保留前缀与技适号，无需再索要背标或完整序列号。

**单机条件和下一项门槛：**用户只有这一台日版 `41` 系列，不把另购测试机作为当前任务。原厂验包、写入、冷启动、解出 `CQ` 的[同一 DAT 电脑链已通过](IC705_CW_RELEASE.md#同一-cw-dat-的-rza1-仿真)，现已按新指示另存候选。下一项真机门槛是目标日版的安装适用性及[原厂程序起不来时的独立恢复](SAFETY_AND_RECOVERY.md#独立恢复的验收项)。除非更换候选、模拟配置或发现反证，不重复同包仿真。不操作用户电台。

**用户收窄到真机安装：**不再追加电脑解码或实收录音回归。此次复核 GitHub 最新可见提交、清单、Issue 和论坛 4 页 49 条正文；日版有自述运行记录，未见未改日版 41 系列的可核实安装或不依赖开机的恢复；搜索里的 `#41` 为帖号。证据 `.analysis/cw-japan-install-evidence-1115/summary.json`。只有新增原厂适用安装接口、可核实的匹配先例或恢复证据才重开对应判定；禁止将现有电脑镜像作为真机包，继续保持只读。
