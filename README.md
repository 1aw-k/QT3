# 医院患者信息管理系统

本项目用于 Qt SQL、Model/View 和 QStackedWidget 实验三。程序使用 SQLite，
首次启动时会自动创建数据库、管理员账号和测试患者数据。

## 运行环境

- Qt 5.12.11 MinGW 7.3 64-bit 或 Qt 6.7.3
- Qt Creator
- qmake

## 运行

1. 使用 Qt Creator 打开 `QT3.pro`。
2. 选择已安装的 Qt Kit。
3. 构建并运行。

Qt 5.12.11 的 qmake 不能正确处理中文绝对路径。如果项目位于
`C:\Users\Lenovo\Desktop\Qt\实验三\QT3`，请双击
`tools\LaunchQtCreator.cmd`，它会建立纯英文兼容路径并以
`HospitalManager.pro` 打开同一套源码。

构建完成后的程序位于 `bin/HospitalManager.exe`。运行所需的 Qt DLL、
平台插件和 SQLite 驱动已经部署到 `bin`，可以直接双击启动。

初始管理员账号：

- 用户名：`admin`
- 密码：`123456`

数据库默认位置：

```text
bin/data/hospital.db
```

也可以在命令行指定数据库路径：

```text
HospitalManager.exe --database D:\data\hospital.db
```

使用 Navicat 截图时，选择 SQLite 连接并打开上述数据库文件即可。

## 个人信息

在 `appconfig.h` 中把以下内容改成自己的信息：

```cpp
studentNumber() -> "2024000000"
studentName() -> "请填写姓名"
```

修改后重新构建，状态栏和首页会同步显示。

## 已实现功能

- 用户登录检测和错误提示
- QStackedWidget 页面切换
- QSqlTableModel 与 QTableView 患者列表
- QSortFilterProxyModel 姓名、身份证号、手机号查询
- 新增、修改、删除患者
- 必填字段、身份证格式、手机号格式和重复身份证校验
- 删除确认、修改后刷新、查询无结果提示
- 操作记录保存与查询
- 代码创建的工具栏
- 数据库连接失败提示

## 已完成验证

- Qt 5.12.11 MinGW 64-bit 完整编译通过。
- 正确管理员账号可以登录，错误密码会显示提示。
- SQLite 数据库完整性检查返回 `ok`。
- 患者列表显示 5 条初始测试数据。
- 无结果查询会显示明确提示，不会出现空白表格状态。
- 空姓名保存会被拦截。
- 新增患者后 QTableView 立即刷新。
- 重复身份证号保存会被拦截。
- 修改患者后 QTableView 立即显示新值。
- 新增、修改、登录失败和退出登录都会写入操作记录。

## 建议测试记录

| 场景 | 操作 | 预期结果 |
| --- | --- | --- |
| 错误登录 | 输入错误密码 | 显示用户名或密码错误，不进入首页 |
| 空姓名新增 | 姓名留空 | 阻止保存并定位到姓名输入框 |
| 重复身份证 | 新增已有身份证号 | 提示身份证号已存在 |
| 查询无结果 | 搜索不存在的姓名 | 显示未找到匹配记录 |
| 修改刷新 | 修改患者手机号 | 保存后表格立即显示新值 |
| 删除取消 | 点击删除后取消确认 | 记录保持不变 |
| 删除确认 | 确认删除 | 记录从数据库和表格中同时消失 |

## AI 辅助过程记录模板

问题：需要把患者数据安全地写入 SQLite，并保证表格刷新。

提示词摘要：要求使用 Qt SQL 参数绑定实现新增，说明错误处理及 Model 刷新方式。

AI 方案：使用 QSqlQuery::prepare 和 addBindValue，保存成功后调用 select。

验证：实际新增患者，并在 Navicat 和 QTableView 中同时核对记录。

发现的问题：只在界面删除行但没有提交数据库，重新查询后记录仍然存在。

自己的修改：改为执行参数化 DELETE，并检查影响行数，成功后重新查询模型。
