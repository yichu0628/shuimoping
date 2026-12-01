# Shuimoping · 华为墨水屏适配

基于 InkSight 的个人墨水屏项目。当前主线是 **ESP32-C3 + 华为 A0 768×552 四色屏**，另保留微雪 ESP32-S3-LCD-1.47B + A1 的适配代码。

设备通过 Wi-Fi 主动向服务端请求图像，后端生成画面，设备通过 SPI 刷新屏幕。网页用于配网后的设备配置与预览。

## 核心文件

| 目录 | 用途 |
| --- | --- |
| firmware/ | 当前 C3+A0 主固件：源码、配网页面、PlatformIO 构建入口 |
| firmware-s3-a1/ | S3+A1 固件与板载 ST7789 状态显示 |
| backend/ | FastAPI API、图像渲染、内容生成、数据库迁移和现有测试 |
| webapp/ | Next.js 网页、配置界面、依赖锁文件 |
| docs/、images/ | 网页文档读取的内容与图片；含硬件接线说明 |
| third_party/、LICENSES/ | A0 驱动出处与原许可证声明 |

`src/main.cpp` 是固件入口；`config.h` 定义硬件参数；`epd_driver.cpp` 驱动墨水屏；`network.cpp` 拉取图像；`portal.cpp`/`data/portal_html.h` 管理配网；`storage.cpp` 保存配置；`display.cpp` 封装显示；S3 的 `board_status.cpp` 控制板载 LCD。

## 已验证与未验证

- C3+A0：原工程已成功编译和刷写；串口确认 Wi-Fi 连接、图像请求 HTTP 200、1bpp BMP 解码及 A0 刷新完成。诊断固件的上下半屏方向曾得到用户确认。
- S3+A1：原工程已成功编译和刷写，用户确认板载 LCD 显示、配网和首个 Demo。
- 两条路线最终四色画面、完整布局及刷新耗时仍需实屏验收；编译成功或驱动日志不能代替实屏结果。
- 本次导出验证记录见 [整理与验证](docs/release-notes.md)。

## 构建固件

安装 Python 与 PlatformIO 后，在本仓库根目录运行：

```sh
python -m pip install platformio==6.2.0
python -m platformio run -d firmware -e c3_a0
python -m platformio run -d firmware-s3-a1 -e epd_huawei_a1_waveshare_s3_lcd147b
```

确认接线与串口后，选择对应工程上传；例如 C3：

```sh
python -m platformio device list
python -m platformio run -d firmware -e c3_a0 -t upload --upload-port YOUR_PORT
```

`YOUR_PORT` 换为实际串口。生成的 `firmware_merged.bin` 是从 0x0 写入的合并镜像；`firmware.bin` 是应用镜像，不能混用地址。优先使用 PlatformIO 上传。

### 接线

| 信号 | C3+A0 | 微雪 S3+A1 |
| --- | --- | --- |
| MOSI | GPIO6 | GPIO6 |
| SCK | GPIO4 | GPIO4 |
| CS | GPIO7 | GPIO7 |
| DC | GPIO1 | GPIO5 |
| RST | GPIO2 | GPIO2 |
| BUSY | GPIO10 | GPIO10 |

接线指向匹配的 SPI 驱动板，不是裸屏 FPC。断电接线，按配套板要求使用 3.3V 和共地。两种主控与屏幕版本不可混刷。

## 启动网页和后端

准备 Python 3.10+、Node.js 20.9+。在后端目录安装依赖，并把 `.env.example` 复制成 `.env`，按需要填写自己的配置：

```sh
cd backend
python -m pip install -r requirements.txt
python scripts/setup_fonts.py
python -m uvicorn api.index:app --host 0.0.0.0 --port 8080
```

字体安装需要联网；字体文件未打包。单词模式如需完整词库，再运行 `python scripts/import_kylebing_vocab.py`。

另开终端，在 `webapp` 目录把 `.env.example` 复制成 `.env`，运行：

```sh
npm ci
npm run dev -- --hostname 0.0.0.0
```

浏览器打开 `http://服务器局域网IP:3000/zh/config`。首次连接固件配网热点，访问 `http://192.168.4.1`，填写 Wi-Fi 和 **服务根地址** `http://服务器局域网IP:3000`，不要把 `/zh/config` 填入设备服务地址。导出版本没有预填个人服务器地址。

这是本地开发启动流程。网页沿用上游功能，在线刷机/OTA 默认资源可能仍指向上游通用固件；本项目 A0/S3 适配请按上述命令编译上传，不要用上游通用镜像替代。

## 提交 GitHub

**只把本目录的内容作为仓库根目录提交**。原工作区的备份、缓存、旧工程和私有配置不属于提交内容。可在空白 GitHub 仓库创建后，在此目录运行：

```sh
git init
git add .
git status --short
git commit -m "Prepare core e-paper project"
git branch -M main
git remote add origin YOUR_REPOSITORY_URL
git push -u origin main
```

正式发布前请补存官方 AGPL-3.0 许可全文（路径及链接见 `docs/release-notes.md`）。本次整理没有创建远端仓库或推送。许可证按目录区分，见 [LICENSE](LICENSE) 与 [来源说明](THIRD_PARTY_NOTICES.md)。
