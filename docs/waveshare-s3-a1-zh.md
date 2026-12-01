# 微雪 ESP32-S3-LCD-1.47B + 华为手机壳 A1 四色墨水屏

适用：用户确认的 A1 版、768×552、黑白红黄四色屏，以及与之匹配的八线 SPI 驱动板。USB 常供电，板载 LCD 显示工作状态。本适配未做实物验证，不适用于未经确认的 A0 或 A1.1。

## 1. 接线

断开 USB 后接线。以下为新固件的 GPIO 编号，不是排针序号。

| 墨水屏驱动板 | 微雪 ESP32-S3-LCD-1.47B |
|---|---|
| BUSY | GPIO10 |
| D/C、DC | **GP5（GPIO5）** |
| CS | GPIO7 |
| RES、RST | GPIO2 |
| SDI、MOSI | GPIO6 |
| SCL、SCK | GPIO4 |
| 3.3V | 3V3 |
| GND | GND |

注意：MakerWorld 的 C3 接线中 DC=GPIO1，但微雪 ESP32-S3-LCD-1.47B 的排针没有引出 GPIO1。本固件改用 GP5（GPIO5）：按文中 USB 接口朝上的背面视角，位于左侧 GP4 与 GP6 之间。此前标注 GPIO1 的 S3 接线说明有误。已烧入旧版本的设备需要重新编译并上传，才能使用 GP5。SCL 是 SPI 时钟，不是 I²C；不连接 MISO。只连接配套驱动板，不把裸屏排线直接接到 GPIO。驱动板电源接 3V3，不能接 5V。

若需要增加按键，可将常开轻触开关接 **GPIO9 与 GND**；单击唤醒/活跃、长按配网由固件处理。当前固件以板载 GPIO0 BOOT 按键作为配置按键，因此 GPIO9 外接开关尚未接入软件，不要按这一项加线后期待它工作。

板载 LCD 已在 PCB 内连接，不需要外接线：MOSI45、SCK40、CS42、DC41、RST39、背光46。外接屏避开这些引脚，以及 USB19/20、RGB38、TF 卡和 IMU。

BOOT 是 GPIO0，RESET 是复位按钮。原 MakerWorld 的 C3 外壳不适配这块 S3 板的尺寸和按键位置，需要重新设计安装位置。

## 2. 固件构建和刷入

PlatformIO 环境名称：`epd_huawei_a1_waveshare_s3_lcd147b`。

在 `firmware` 目录运行：

```powershell
pio run -e epd_huawei_a1_waveshare_s3_lcd147b
pio run -e epd_huawei_a1_waveshare_s3_lcd147b -t upload --upload-port COM7
pio device monitor -b 115200 -p COM7
```

将 COM7 换成 Windows 设备管理器中的实际端口。使用能传输数据的 Type-C 线。无法进入下载模式时，按住 BOOT，按一下 RESET，再松开 BOOT；刷完按 RESET 正常启动。正常开机不要一直按住 BOOT。

编译成功后，`.pio/build/epd_huawei_a1_waveshare_s3_lcd147b/firmware_merged.bin` 是完整镜像，写入地址为 `0x0`。`firmware.bin` 是单独应用镜像，不能当作完整镜像刷到 `0x0`。首次安装优先使用上面的 PlatformIO upload，它会处理多个镜像地址。

不能刷原 C3 固件，也不能在官网更新时选其他 S3 板或其他屏幕型号。当前没有为这个本地适配配置官方 OTA 发布渠道。

如果拿到的是已成功编译的完整镜像，可在该镜像所在目录使用电脑 Python 刷写：

```powershell
python -m pip install esptool==4.9.0
python -m esptool --chip esp32s3 --port COM7 --baud 460800 write_flash 0x0 firmware_merged.bin
```

刷写会替换开发板原来的演示程序。首次不需要主动执行整片擦除。

## 3. 手机端：安卓与 iPhone 均优先使用浏览器

首次 USB 刷机用电脑；后续日常配置用手机浏览器。

1. 通电启动，等待板载 LCD 出现 `Wi-Fi SETUP` 和热点名称。
2. 手机 Wi-Fi 连接 `InkSight-…` 热点。该固件热点没有密码；手机提示“无互联网”时选择保持连接。
3. 若配网页未自动打开，浏览器输入 `http://192.168.4.1`；以 LCD 显示的实际地址为准。
4. 按页面选择家中 **2.4GHz Wi-Fi**、输入密码、选择服务器并保存。当前源码中的官方服务器默认选项是 `https://web.inksight.site/`，优先使用页面提供的默认选项。
5. 手机切回正常联网的 Wi-Fi/移动网络，打开 https://www.inksight.site/config，登录，按页面提示完成设备配对。配对码必须来自同一个服务器，不能把官网的配对码填给自建服务。
6. 进入设备配置，选择模式（图片、便签、天气等），设置地点、刷新间隔，预览后保存到设备。模型和 API Key 在个人信息页配置；是否需要由模式和服务端设置决定。
7. 观察 LCD 从 `Refreshing...` 变成 `Refresh DONE`，再检查墨水屏画面和颜色。

需要重新配网时，设备正常运行后长按 BOOT 约 2 秒；不要在按住 BOOT 时复位，否则会进入下载模式。自动配网门户和手动配网门户有超时，超时后可按 RESET 重试。

仓库 `inksight-mobile` 是 Expo/React Native 手机 App 源码，不是现成的 APK 或 iOS 安装包。本次交付的手机使用方式是网页，不需要安装 App。

## 4. 小屏提示

| LCD 提示 | 含义 |
|---|---|
| Starting | 主控启动 |
| Connecting Wi-Fi | 正在连接无线网络 |
| Wi-Fi SETUP | 等待手机配网，显示热点和地址 |
| Refreshing... | 正在向墨水屏传图、等待刷新 |
| Refresh DONE | BUSY 刷新握手完成，不代表程序能识别画面是否正确 |
| Refresh ERROR | BUSY 超时、没有响应或响应异常，检查接线和屏幕版本 |
| Device ERROR | 上游程序报告网络/内容等错误 |

界面目前用英文短语，避免中文字库增加依赖。USB 版本在正常联网工作时保持在线；网络错误等强制睡眠恢复路径仍保留上游行为。电池读数返回 0 表示未测量，不能当作真实电量。

## 5. 首次实物验收

1. 先在外壳外接线，检查 3V3/GND 无短路，再连接 USB。
2. 检查 LCD 内容是否清晰、方向合适；不显示时检查板子是否确实为 **1.47B**，而非无 B 的版本。
3. 完成配网后，用包含黑、白、红、黄四块色块和方向文字的图片测试。
4. 确认刷新不会超时，画面无错位，四色没有互换。发现异常时保留串口日志和照片，不要通过随机改分辨率/切换 A0 固件尝试。
5. 从手机更改一次内容，确认再次刷新；断电重启，确认 Wi-Fi 配置保留。

固件会向服务端请求 `w=768&h=552&bpp=2&colors=4`。是否无边框、无页脚、全屏裁切取决于服务端模式。本移植不包含 MakerWorld 作者未公开的本地后台改动，因此不承诺自动复现其全屏布局。

## 6. 来源和适配范围

- 主项目：https://github.com/datascale-ai/inksight ，基线提交 `ea73138e8f69b8632d39295afeab32c3560d92c4`。
- A1 驱动与大屏文字布局：https://github.com/krstc/InkSight_adapt_HUAWEI_eink ，提交 `78ceea65ec754fcacc3a9a6036416b755bd2f64c`。作者声明 A1 适配，未声明 A0/A1.1 已适配。
- 板卡：https://docs.waveshare.com/ESP32-S3-LCD-1.47B
- 原理图：https://files.waveshare.com/wiki/ESP32-S3-LCD-1.47B/ESP32-S3-LCD-1.47B_schematic_diagram.pdf
- 外壳参考：https://makerworld.com/zh/models/3391720-esp32-c3-color-e-paper-screen

保留项目 MIT LICENSE。新增微雪板配置、独立 LCD 状态显示、USB-only 电池处理和刷新失败提示；没有经过真实开发板/屏幕测试。
