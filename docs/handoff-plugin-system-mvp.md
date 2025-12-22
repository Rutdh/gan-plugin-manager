# Handoff: TODO-PLUGIN-001 — C++ Linux 插件系统MVP(支持运行期卸载/热更新)

## Background
- Why: 需要从0手写一个可用的插件系统, 以支持宿主在运行期加载/卸载/热更新插件, 并建立后续可扩展的接口与工程结构.
- Current state (what exists today): 仓库基本为空, 只有一个草稿式C++接口 `IPlugin`(`plugin_interface.h`)与空实现文件, 以及一份路线文档 `docs/plugin-system-todo.md`.
- Related context / links (optional): `docs/plugin-system-todo.md`

## Goal (one sentence)
在Linux上实现一个最小可用的同进程插件系统: 支持 `load/start/stop/unload/reload`, 并以可控的协作式停止机制尽量安全地执行 `dlclose`.

## Scope (must do)
- [ ] 定义并实现 v1 插件契约(单入口 `extern "C"` + POD函数表), 宿主可校验API版本并拒绝不兼容插件.
- [ ] 实现 `PluginManager` MVP: 扫描/加载`.so`, 状态机管理, `in_flight`计数与卸载栅栏, CLI命令(`list/load/start/stop/unload/reload`).
- [ ] 提供至少2个示例插件(如 `hello`, `counter`)与最小冒烟验证脚本/用例, 覆盖成功路径与典型失败路径(缺符号/版本不匹配/stop超时).

## Out of scope (explicitly not doing)
- 安全沙箱/签名校验/不可信第三方插件隔离.
- 复杂依赖管理(插件依赖拓扑), 指标系统, 分布式追踪.

## Constraints / Guardrails
- Must keep: 宿主与插件都用C++实现; 运行期卸载与热更新是硬需求.
- Must avoid: 跨DSO边界传递/释放STL对象与异常传播; 依赖不稳定的C++ ABI做直接类接口.
- Compatibility / API / behavior constraints: 插件边界采用 `extern "C"` 单入口; 接口通过版本化函数表扩展; 卸载若无法在超时内完成必须降级为"禁用但不dlclose", 并输出诊断信息.

## Pointers (files / dirs to start from)
- `docs/plugin-system-todo.md`
- `plugin_interface.h`
- `README.md`

## Commands (how to run / verify)
- Install: `TBD`(不引入外部依赖则为空)
- Test: `TBD`(建议新增 `scripts/smoke.sh` 或等价命令)
- Lint/Format: `TBD`
- Build/Run (optional): `TBD`(建议新增CMake后使用 `cmake -S . -B build && cmake --build build` 和 `./build/host`)

## Definition of Done (acceptance criteria)
- [ ] Functional: `host`可在运行期 `load` 插件并 `start/stop/unload`, `reload` 采用"先加载新版本-切换-再drain旧版本"流程, 且在并发调用场景下不会出现卸载后仍调用旧函数指针的问题(通过 `in_flight` 栅栏保证).
- [ ] Tests: 至少有可重复执行的冒烟验证覆盖: 正常加载与调用, 缺入口符号, API版本不匹配, stop超时降级路径.
- [ ] No regressions: 对失败插件不影响其他插件加载; 所有失败都能输出 `path/step/plugin_id` 等关键信息.
- [ ] Docs/Changelog (if needed): 更新 `README.md` 说明如何构建, 如何写一个v1插件, 以及卸载/热更新的硬约束.

## Dependencies / Sequencing
- Depends on: 无(建议先定接口v1, 再实现管理器, 再写示例插件).
- Blocks: 若未来需要不可信插件, 将阻塞于进程隔离设计(当前不做).

## Risks / Notes
- `dlclose`在同进程模型下存在客观不可靠性: 插件线程未退出/回调未注销/宿主持有旧函数指针都会导致崩溃或UB; 需要强约束 + 超时降级.
- 热更新避免覆盖同名`.so`: 新版本必须使用不同文件名(带版本或hash), 否则可能命中动态链接器缓存与文件句柄问题.

## Working agreement (for the todo session)
- Produce a short plan first, then implement.
- Keep changes minimal and scoped to “Scope”.
- If you discover ambiguity, stop and ask with 2–3 options.

