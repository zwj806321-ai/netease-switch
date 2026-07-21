# CLAUDE.md — Netease Switch 项目工作指引

## 项目简述

为 Nintendo Switch (Atmosphère) 开发的原生音乐播放器，C++/SDL2，通过 NeteaseCloudMusicApi 获取音乐，UI 参考 Apple Music + 网易云红白配色。

---

## 标准文档索引

开始任何开发任务前，先查阅对应的标准文件：

| 文档 | 路径 | 何时查阅 |
|------|------|----------|
| 需求规格 | [docs/01-requirements.md](docs/01-requirements.md) | 不确定功能范围时 |
| 技术架构 | [docs/02-technical-architecture.md](docs/02-technical-architecture.md) | 设计新模块时 |
| 设计规范 | [docs/03-design-specification.md](docs/03-design-specification.md) | 写 UI 代码时 |
| 开发步骤 | [docs/04-development-steps.md](docs/04-development-steps.md) | 确定下一步做什么 |
| API 参考 | [docs/05-api-reference.md](docs/05-api-reference.md) | 对接 API 时 |
| 编码规范 | [docs/06-coding-standards.md](docs/06-coding-standards.md) | 写任何代码前 |

---

## 会话工作流

### 会话开始时
1. 检查 `devlog/` 下是否有今日日志（`YYYY-MM-DD.md`）
   - 没有 → 从 `devlog/template.md` 创建
   - 有 → 阅读昨日日志，了解进度
2. 阅读 `docs/04-development-steps.md`，确认当前执行到哪一步
3. 从上一次未完成的步骤继续推进

### 开发过程中
1. **一次只做一个步骤**，不要跨步骤混合开发
2. 每完成一个步骤，确认编译通过（如有代码）
3. 遇到问题记录到当日日志的「遇到的问题」
4. 遵循 [docs/06-coding-standards.md](docs/06-coding-standards.md) 编码规范
5. 所有 UI 代码遵循 [docs/03-design-specification.md](docs/03-design-specification.md)

### 会话结束时
1. 更新今日日志：
   - 勾选完成的任务
   - 记录遇到的问题
   - 填写明日计划
   - 更新当前状态（编译状态、实机测试、当前阶段）
2. 更新 `docs/04-development-steps.md` 中的步骤状态

---

## 关键路径

| 内容 | 路径 |
|------|------|
| 项目根目录 | `C:\Users\link\Desktop\netease-switch\` |
| 源代码 | `source/` |
| 开发日志 | `devlog/` |
| 标准文档 | `docs/` |

---

## 技术速查

- **语言**：C++17，编译目标 `aarch64-none-elf`
- **图形**：SDL2 + SDL2_image + SDL2_ttf
- **音频**：SDL2_mixer (mpg123)
- **网络**：libcurl → NeteaseCloudMusicApi (局域网:3000)
- **JSON**：nlohmann/json (header-only)
- **构建**：`make` → `netease-switch.nro`
- **配色**：主色 `#C62F2F`，背景 `#FFFFFF`，文字 `#333333`

---

## 重要规则

- **永远不要跨步骤工作** — 参照 `docs/04-development-steps.md`，严格按顺序，一次一步
- **每步编译验证** — 有代码的步骤必须 `make` 通过才算完成
- **Switch 实机是最终验证** — 编译通过 ≠ 能用，需要上机测试
- **保持日志更新** — 每次会话结束前必须更新 `devlog/` 和 `docs/04-development-steps.md`
