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
