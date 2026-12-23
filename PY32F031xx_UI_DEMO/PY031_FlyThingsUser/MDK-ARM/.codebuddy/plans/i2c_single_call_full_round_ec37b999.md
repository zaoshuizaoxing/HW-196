---
name: i2c_single_call_full_round
overview: 修改 APP_I2C.c 的 READ 状态处理，使一次 APP_I2C_Task 调用内连续完成全部 30 笔 I2C 事务（5 轮 × 6 步）并提交一次数据，其余状态机与 250ms 等待逻辑保持不变。
todos:
  - id: batch-read-round
    content: 在 APP_I2C_Task 的 READ 状态中循环调用 app_i2c_handle_read_step，单次调用完成30笔事务
    status: completed
  - id: update-comments
    content: 更新 APP_I2C_Task 及相关函数注释，说明单次调用完成整轮读取
    status: completed
    dependencies:
      - batch-read-round
  - id: verify-flow
    content: 检查状态流转、s_read_step 复位与 250ms 等待逻辑未被破坏，确认无诊断错误
    status: completed
    dependencies:
      - batch-read-round
      - update-comments
---

## 用户需求
将 `APP_I2C.c` 中 I2C 读取状态机的推进方式，从“每次 `APP_I2C_Task()` 调用只执行 1 笔 I2C 事务、30 笔事务分散到多次主循环调用”改为“一次 `APP_I2C_Task()` 调用内连续完成整轮 30 笔事务（5 轮 × 6 步）并提交本轮数据”。

## 核心功能
- `APP_I2C_STATE_READ` 状态下，单次 `APP_I2C_Task()` 调用循环执行全部 30 笔事务
- 30 笔事务完成时调用 `app_i2c_commit()` 提交滤波结果，并切换到 `APP_I2C_STATE_WAIT_WRITE`
- 保留原有 5 轮采样、滤波、参数、250ms 等待（`WAIT_WRITE`/`WAIT_READ`）、`0x40` 回写与 `s_read_step` 复位逻辑不变
- 不改变对外接口、数据结构及其他状态行为

## 技术栈
- C（ARM Cortex-M0+，PY32F031 HAL），沿用现有 `APP_I2C.c` 状态机实现，不引入新依赖或新框架。

## 实现方案
当前 `APP_I2C_Task()` 的 `READ` 分支每次仅调用一次 `app_i2c_handle_read_step(now)`，因此一整轮 30 笔事务需要 30 次主循环调用才能完成，叠加 UI 绘制耗时会显著拖慢 I2C 刷新。

修改方式：在 `case APP_I2C_STATE_READ` 中使用循环反复调用 `app_i2c_handle_read_step(now)`，直到该函数在完成第 30 笔事务后把 `s_state` 切换为 `APP_I2C_STATE_WAIT_WRITE` 时退出循环。这样单次 `APP_I2C_Task()` 调用即可完成 5 轮 × 6 步的整轮读取并提交一次数据。

关键点：
- `app_i2c_handle_read_step()` 内部已对 `s_read_step` 递增并在达到 `APP_I2C_TOTAL_STEPS` 时执行 `app_i2c_commit()`、切换状态、记录 `s_state_tick = now`，无需修改其逻辑；
- `s_read_step` 的复位仍由 `WAIT_READ` 状态在 250ms 后完成，流程保持不变；
- 循环以 `s_state == APP_I2C_STATE_READ` 作为条件，天然避免死循环（`s_read_step` 单调递增到 30）；
- 仅改动 `APP_I2C.c`，保持 `APP_I2C.h`、`app_i2c_commit()`、滤波与有效性判断等逻辑不变；
- 性能/阻塞提示：单次调用内的 30 笔 `HAL_I2C_Mem_Read()` 为阻塞事务（100kHz 下约 1ms/笔，若失败按现有重试最多 3 次 × 10ms 超时，极端情况下单次调用可达数百 ms），属于本次需求预期行为，不改动超时/重试参数。

## 目录结构
```
PY031_FlyThingsUser/
└── user/
    └── APP_I2C.c   # [MODIFY] 修改 APP_I2C_Task() 的 READ 分支为循环执行整轮 30 笔事务，并同步更新相关注释
```

## 关键代码结构
`APP_I2C_Task()` 中 `READ` 分支逻辑示意（仅签名/结构说明，不是完整实现）：

```c
case APP_I2C_STATE_READ:
    while (s_state == APP_I2C_STATE_READ)
    {
        app_i2c_handle_read_step(now);
    }
    break;
```
