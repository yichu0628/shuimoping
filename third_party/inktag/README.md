# A0 驱动来源

参考源码： https://github.com/solar2ain/ink-tag-nrf52811
原路径：`firmware/common/epd/inktag_epd_jd.c`。
`reference-jd.c` 是本项目研究 A0 初始化和行映射时保留的原始参考副本，不参与编译。
本项目的 `firmware/src/epd_driver.cpp` 移植了 A0 初始化、行映射和刷新流程。
InkTag 自有代码标示为 AGPL-3.0-only；派生 C3+A0 固件沿用该许可，原 InkSight MIT 声明同时保留。
来源核对日期：2026-12-01。原始参考副本没有记录对应 commit，不能将当前上游版本冒充当时基线。
