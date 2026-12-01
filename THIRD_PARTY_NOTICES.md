# 来源与修改

| 来源 | 本仓库用途 | 许可 |
| --- | --- | --- |
| https://github.com/datascale-ai/inksight | 固件、后端、网页及文档 | MIT，原声明见 LICENSES/InkSight-MIT.txt |
| https://github.com/krstc/InkSight_adapt_HUAWEI_eink | S3+A1 驱动和大屏显示参考 | MIT，原声明见 LICENSES/Huawei-adaptation-MIT.txt |
| https://github.com/solar2ain/ink-tag-nrf52811 | C3+A0 初始化与行映射 | AGPL-3.0-only |

本地修改：S3 板型与 LCD 状态显示、外接屏引脚、BUSY 超时反馈、固件镜像合并脚本；C3 A0 初始化与行映射、早期分配四色缓冲区、独立 NVS 配置空间。

本次整理仅在导出副本中清除私有局域网默认地址和一次性地址迁移代码，固定依赖版本，并将 S3 构建入口精简到对应板型。原运行工程未被覆盖。

第三方库通过 PlatformIO 按版本安装，未复制依赖缓存。大字体通过 backend/scripts/setup_fonts.py 安装；下载时须保留各字体原始许可。
