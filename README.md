# Snowwalk Studio · 实景参考到雪景视频

开源命令行项目：给照片或公开地点，用可选的大模型整理成一份三维场景数据，再由本地程序渲染雪景 MP4。**不需要 Codex，不需要 ChatGPT。** 输出明确标注为模拟，不是现场实拍或测绘复刻。

## 1. 先离线跑一条

需 Python 3.9+、FFmpeg（带 libx264）。Windows 可在 PowerShell 用 `py` 代替 `python`，macOS 或 Linux 可用 `python3`。建议安装到虚拟环境。

```sh
python -m pip install -r requirements.txt
python snowwalk.py --demo
```

默认生成 `renders/snowwalk.mp4`，16 秒、30 fps、竖屏、静音。可加 `--width 1080`；用 `--ffmpeg /path/to/ffmpeg` 指定编码器。也可用任意模型或手工编写场景 JSON，再运行 `python snowwalk.py --scene renders/snowwalk.scene.json`，完全离线。先跑 `--demo --plan-only` 可取得 JSON 样例。

## 2. 输入你拍的照片

选择开通的视觉模型。以下是 bash/zsh 例子，PowerShell 用 `$env:ARK_API_KEY = '你的 Key'` 或 `$env:DEEPSEEK_API_KEY = '你的 Key'`。不要把 Key 写进项目。

**豆包 / 火山方舟**：设置 `ARK_API_KEY`，用自己的视觉模型 ID 或推理接入点替换占位符。[官方接口](https://docs.volcengine.com/docs/ark/chat-api?lang=zh)

```sh
python snowwalk.py --provider doubao --model YOUR_VISION_MODEL_OR_ENDPOINT_ID \
  --photo front.jpg --photo side.jpg --allow-image-api
```

**DeepSeek**：设置 `DEEPSEEK_API_KEY`，使用支持图片的模型。[官方视觉说明](https://api-docs.deepseek.com/guides/vision/)

```sh
python snowwalk.py --provider deepseek --model deepseek-flash \
  --photo front.jpg --photo side.jpg --allow-image-api
```

有 OpenAI 兼容接口的其他服务也可用：`--provider compatible --base-url YOUR_BASE_URL --model YOUR_MODEL`，Key 读 `SNOWWALK_API_KEY`；本机 API 可用 loopback 地址。所有模型只返回 JSON，不运行它吐出的代码。不带视觉的模型可用地点文字和 `--notes`，不能分析照片。

照片最多 4 张。只有带 `--allow-image-api` 才把图片送给所选服务，程序会缩图和移除文件附带的 EXIF，但不会自动打码。

## 3. 只有公开地名或地标地址

```sh
python snowwalk.py --place "杭州西湖 断桥" --provider deepseek \
  --model deepseek-flash --allow-image-api \
  --notes "从湖边步道走向桥，保留远处水面。" --plan-only
python snowwalk.py --scene renders/snowwalk.scene.json --width 1080
```

地点模式从 Wikimedia Commons 找公开候选图，写出 `.sources.json`。文件标题、照片与地址不保证一一对应；找不到不要硬猜，补实景照片更可靠。去掉 `--plan-only` 会直接出片；不加 `--allow-image-api` 只使用候选标题和你的文字。不要输入个人住址。参考图只帮助生成布局，不会被贴到建筑正面或随视频重新发布。

## 能力范围

- 通用版按场景 JSON 建路径、树、路灯、栏杆、亭子和建筑，柱子、台阶是有进深的几何；适合快速预演，不保证还原每扇窗，更不保证以假乱真。
- 仓库仍保留景物更精细的 [macOS 渲染样板和制作方法](docs/workflow.md)，用 `./render.sh` 跑，它也不需要 Codex。
- 本地测试：`python -m unittest discover -s tests`。模型请求有本地模拟接口测试，不需要购买 API 额度。
