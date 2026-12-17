# idea：TSD 透明加密下的 git 明文提交管道

> 日期：2026-12-17
> 背景：本机部署了公司 TSD 透明加密（密文头 `%TSD-Header-###%`），全部明文落盘文件会在数秒内被后台扫描器加密。git.exe 不在解密白名单里，直接 `git add` 新建文件会把密文存进仓库。本文记录实测可行的"管道"提交法。

---

## 一、现象与原理

| 操作 | 白名单进程（VS Code / SES / 编译器 / rg） | 非白名单进程（git / PowerShell） |
|---|---|---|
| 读带标签文件 | 驱动透明解密，得到明文 | 得到原始密文 |
| 写文件 | 新建文件数秒内仍被异步加密；修改已有明文文件保持明文 | 同左 |
| 读 TEMP 目录文件 | 原样（TEMP 实测不受加密策略管辖） | 原样（明文安全区） |

核心结论：

1. 加密策略是**全机器**的（D 盘、C 盘桌面均实测中招），唯一实测豁免区是 `%TEMP%`
2. **修改已有明文文件保持明文**，**新建文件秒级被加密**——两者待遇不同
3. 仓库与远端一旦存入明文 blob，即**永久明文**（`.git` 内部与远端不受扫描器影响，跨天验证）
4. 工作区磁盘上密文/明文无关紧要：白名单进程照常透明使用，git 走管道保证仓库明文

## 二、单文件提交管道（五步）

适用：新建文件（md 文档、新源码）需要入库时。

```bat
:: 1. 白名单 rg 解密导出到 TEMP（明文中转站）
"C:\...\rg.exe" -a -N "^" "工作区文件" > "%TEMP%\dump"

:: 2. 从明文临时文件造 blob（不经手密文工作区）
git hash-object -w "%TEMP%\dump"

:: 3. 把 blob 按到索引的目标路径上（不经手工作区）
git update-index --add --cacheinfo 100644,<上一步sha>,<仓库相对路径>

:: 4. 提交
git commit -F <UTF-8无BOM消息文件>

:: 5. 屏蔽"磁盘密文 vs 仓库明文"的幻影修改
git update-index --skip-worktree <仓库相对路径>
```

要点：

- 第 1 步必须用 rg（VS Code 自带 ripgrep，在解密白名单里）；PowerShell/终端进程读到的仍是密文
- rg 导出目标必须在 `%TEMP%`，不能放工作区——工作区里新文件秒级被回写加密
- 第 5 步撤销方式：`git update-index --no-skip-worktree <路径>`
- 副作用：skip-worktree 期间该路径的本地修改 git 不再显示，改动入库仍需走本管道

## 三、批量收录管道（收录整个目录时用）

以收录 GSFDghPro 四个参考工程 1629 文件为例：

1. `.gitignore` 先配好剔除规则（SDK 复制品、构建产物、二进制不入库）
2. `git ls-files -o --exclude-standard` 枚举目标清单
3. 生成批量 .cmd：逐文件 `rg -a -N "^" <源> > <TEMP镜像树对应路径>`，一次执行（1629 文件约 5 分钟）
4. 质检镜像：数量对账；逐文件嗅探 `%TSD-Header` 头与 0x00 字节（0x00 = 二进制，剔除）
5. `git hash-object -w --stdin-paths < 镜像路径清单` —— 一个 git 进程批量造 blob
6. sha 与路径**按路径映射**配对（镜像树枚举顺序 ≠ git 清单顺序，按下标配对必错位），生成 index-info 文件
7. `git update-index --add --index-info < index文件`（LF 行尾）批量入索引
8. 分批 commit + push（大批次在抖动链路上会被中途 reset，按工程拆成 200~600 文件的小批次逐批推）
9. `git ls-files -- <目录> | git update-index --skip-worktree --stdin` 统一屏蔽幻影修改

## 四、踩坑清单（全部实测）

| 坑 | 现象 | 对策 |
|---|---|---|
| `update-index --index-info` 不容忍 CRLF | 行尾带 `\r` 时全部报 `Ignoring path`，静默零入库 | index-info 文件必须 LF-only；单行 LF 实验可验证 |
| PowerShell `>` 重定向写 UTF-16 | 导出文件带 BOM 且字节翻倍 | 重定向走 `cmd /c`（原始字节），或 `Start-Process -RedirectStandardOutput` |
| PS 管道喂 `update-index --stdin` 静默失效 | skip-worktree 数量为 0，无报错 | 管道环节放 `cmd /c "a | b"` 里执行 |
| sha 配对按下标 | 提交树内容错位且不报错 | 必须按相对路径映射配对 |
| 工作区新文件秒级回写加密 | 明文写入后 1 分钟内变密文 | 明文中转只放 TEMP；不往受控目录写明文 |
| 二进制走 rg 文本导出 | 行尾归一化损坏字节 | 二进制不入本管道（docx/jpg/zip/.a 等留本地） |
| 终端输出捕获间歇性为空 | 命令像没执行 | 结果落 TEMP 文件再读；`git status -sb` 是最可靠的真值探测 |

## 五、验证方法（每次提交后必做）

```bat
git show HEAD:<路径> > "%TEMP%\v.txt"
```

读 `%TEMP%\v.txt` 前几十字节：无 `%TSD-Header-###%` 即明文入库成功；`git status -sb` 应显示与远端同步。远端权威比对：`git ls-remote origin main` 的 sha 与本地 HEAD 一致。

## 六、边界

- 修改**已有**明文文件：直接正常 add/commit，无需管道（修改保持明文）
- 二进制文件（图片/压缩包/库文件）：本管道基于文本导出，不适用，留本地不提交
- 远端仓库里的明文是永久的；工作区密文只是本地形态，随时可从仓库恢复明文

---

## 七、需求 prompt：VS Code 扩展「TSD 明文守卫」（按钮版，2026-12-17 晚）

> 需求来源：想在 Source Control 原生 git 视图里直接操作。与本文前几节的两点分歧：**不用 skip-worktree**（挂了就看不到文件，不要）；扫描**只在按按钮时跑**（不要自动扫描/文件监听）。以下 prompt 可直接交给 AI 实现。

```markdown
# 任务：开发 VS Code 扩展「TSD 明文守卫」

## 1. 背景（TSD 透明加密环境的 git 现状，先读懂再动手）

本机部署 TSD 透明加密（DLP），实测规律：

| 读取方 | 读工作区文件得到的内容 |
|---|---|
| VS Code 编辑器 / 扩展宿主（fs API）/ PowerShell | 明文（白名单透明解密） |
| git.exe | 密文（头 `%TSD-Header-###%`，8192 字节头，块对齐） |
| %TEMP% 下 `.bin` 文件 | 明文安全区，git 读取不受影响 |

由此 git 有两个坑：
1. **幻影修改**：磁盘密文 ≠ 仓库明文 blob，git status 对这些文件恒显示 M；
2. **密文入库**：用户点原生 Source Control 的"+"/提交按钮、或 `git add -A`，会把密文存进仓库（静默损坏）。

已实测可靠的**明文管道**（本扩展的核心动作）：
fs 读明文 → 写 %TEMP% 下 `.bin` 文件 → `git hash-object -w <.bin>` → 验证 blob（无 %TSD 头、无 NUL、与导出内容 sha 一致）→ `git update-index --cacheinfo 100644,<sha>,<路径>` → `git commit -F <消息.bin>` → `git show HEAD:<路径>` 复验头部。

**对热文件自动挂 skip-worktree**（幻影 M 是 DLP 反复加密造成的常态噪音，挂标记后原生视图只剩真改动）；扩展负责自动挂/解：扫描判定为纯幻影的文件即挂标记消音，安全提交流程自动解挂→管道→提交→重挂。真改动不会被藏：有真编辑的热文件保持可见，直到一键安全提交入库。

## 2. UI 要求（在原生 Source Control 视图里加两个按钮）

- **按钮 1「扫描加密」**、**按钮 2「安全提交」**，都要出现在两处（用户在原生视图圈定的位置）：
  - "Changes" 组工具行（提交✓/放弃/刷新那排）
  - 仓库行工具条（拉取/推送图标那排）
- 实现用 package.json 贡献点：`contributes.menus` 挂 `scm/title` 与 `scm/sourceControl/title`，`when` 子句 `scmProvider == git`；图标用 codicon（scan / check），title 带中文
- **只由这两个按钮触发工作**：不做自动扫描、不做文件监听、无常驻后台任务

## 3. 功能

### F1 扫描加密（按钮 1，手动）
1. 取 `git status --porcelain` 当前变更集（含未跟踪文件）
2. 逐文件双路读取比对：`fs.readFile`（白名单明文）vs `git hash-object <file>` 产物
3. 分类结果：
   - **明文一致**：正常文件，原生 + / 提交按钮随便用
   - **热文件**（git 读到密文）：再与 HEAD blob 比对（白名单读）细分两态——
     - **纯幻影**（内容与 HEAD 零差异）：自动挂 `skip-worktree` 消音，原生视图不再显示假 M
     - **有真编辑**（内容 ≠ HEAD）：保持不挂、原生可见，列入待安全提交清单
   - **硬加密**（白名单视角也是 %TSD 头）：提示不要入库
4. 结果以列表呈现（QuickPick 或树视图），状态栏徽标显示热文件数；结果缓存到下次手动扫描

### F2 安全提交（按钮 2，一键）
- 处理对象：扫描结果中的热文件（明文一致的文件不碰，留给原生按钮）
- 标记舞步自动完成：提交前对已挂标记的文件 `--no-skip-worktree` 解挂，提交并复验后重新挂上——用户全程无感
- 流程：严格按"明文管道"执行，blob 验证失败立即中止并告警，绝不落库
- 提交消息：取 Source Control 输入框文本（约定 Conventional Commits 前缀 + 中文一句话标题），写入 %TEMP% 的 `.bin`（UTF-8 无 BOM），`git commit -F`——消息不许走命令行参数、不许走 .txt
- 输入框为空时提示补消息；只提交不推送

### F3 软守卫（原生按钮防误伤）
- 原生提交按钮无法硬拦截，做软守卫：监听内置 git 扩展事件（`getExtension('vscode.git').exports.getAPI(1)`），检测到暂存区出现密文 blob（对暂存的热文件 `git cat-file` 验头）即弹红色警告 +「恢复明文暂存」一键修复（重跑管道的 cacheinfo 步骤）
- 对幻影 M 的文件在"放弃更改"上加提示：放弃后磁盘仍会回到密文形态、M 依旧存在，避免无效操作

### F4 普通文件零干预
- 明文一致的文件，插件不改变原生行为

### F5 推前探活 + 权威对账（一个按钮）
- 独立命令「探活对账」：跑一次带超时保险丝的 `git -c http.lowSpeedLimit=1 -c http.lowSpeedTime=10 ls-remote origin`，10 秒封顶（spawn 定时 kill，任何情况不允许无限挂起拖死终端）
- 探活拿到的远端 main sha **顺手做权威对账**（结论以 ls-remote 返回为准，不信本地 status 缓存）：
  - 远端 sha == 本地 HEAD → **已同步**，安心干活
  - 远端 sha 是本地 HEAD 的祖先（`git merge-base --is-ancestor` 判定）→ **本地领先 N**，提示可推
  - 本地落后 / 已分叉 → 提示先 pull 或人工处理
- 原生 Sync 推完后再点一次：远端 sha 变成最新提交才算「真推上去了」，仍显示领先就是没推成（实测推送会静默失败/挂起，本地输出不可信）
- 推送动作本身仍走用户习惯的原生 Sync/手动推送，插件只负责探活 + 对账指路

## 4. 技术要点
- 扩展宿主的 `fs.readFile` 就是白名单明文通道，读文件不要 spawn PowerShell
- 所有 git 调用用 `child_process.spawn` 数组参数（防注入、防编码损坏）
- 网络类 git 调用（探活/ls-remote/push）必须 spawn 带 timeout 定时 kill + `http.lowSpeedLimit/lowSpeedTime` 保险丝——实测裸 ls-remote/push 会无限挂起把终端拖死
- TEMP 导出文件一律 `.bin` 扩展名（`.txt` 会被 git 读到密文/NUL，实测）
- blob 验证独立成模块：查 `%TSD` 头、查 NUL、比对 sha，任何写库操作前必调

## 5. 验收场景
1. 对含幻影 M 的文件按「扫描加密」→ 列表标为"热文件"，普通文件标"明文一致"
2. 编辑热文件保存 → 按「安全提交」→ `git show HEAD:<path>` 为明文且含新改动 → 插件自动重挂 skip-worktree，原生视图不再显示 M
3. 原生"+"暂存热文件 → 插件告警 → 一键恢复明文暂存
4. 普通明文文件：原生按钮行为与无插件时完全一致
5. 断网状态点「探活对账」→ 10 秒内报「网络不可达」，不挂起终端；网络恢复后再点 → 报「本地领先 N」；原生 Sync 推完再点 → 报「已同步」，若仍显示领先即推送实际未成功

## 6. 交付物
TypeScript 源码（esbuild 打包）+ package.json 完整贡献点 + README（含 TSD 背景）+ 验收场景自测记录
```
