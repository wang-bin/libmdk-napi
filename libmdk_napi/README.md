# libmdk-napi

基于 [libmdk](https://github.com/wang-bin/mdk-sdk) 的鸿蒙音视频播放接口。

例子：https://github.com/wang-bin/libmdk-napi/tree/main/example

## 功能
- 基础播放能力
- 广泛的编码格式、协议、容器格式支持(通过 FFmpeg)
- 硬件解码和 0 拷贝高性能渲染, 支持 OpenGL、Vulkan
- HDR 直通
- HDR gain map
- 杜比视界解码渲染，包括 profile 5, profile 7 FEL
- 标准透明视频解码和渲染，包括 vp8、vp9、hevc alpha
- 字幕渲染: 带样式文本字幕ass、srt，bitmap字幕如pgs等。支持系统字体，亦可通过`setGlobalOption('subtitle.fonts.file', uri);`设置默认字体路径

## 使用
导入SDK: `ohpm install @mediadevkit/libmdk-napi`

示例代码:

```ts
import { MdkPlayerController, MdkPlayerView } from '@mediadevkit/libmdk-napi';

@Entry
@Component
struct DemoPage {
  private controller: MdkPlayerController = new MdkPlayerController();

  aboutToAppear(): void {
    this.controller.setMedia('https://example.com/video.mp4');
    this.controller.play();
  }

  aboutToDisappear(): void {
    this.controller.dispose();
  }

  build() {
    Column({ space: 12 }) {
      MdkPlayerView({controller: this.controller})
        .width('100%')
        .height('100%')

      Button('Pause').onClick(() => this.controller.pause())
    }
  }
}
```

### 播放/访问 rawfile

- ets里调用一次 `setResourceManager()`
- 使用 `rawfile:relative/path/to/rawfile/dir` 作为 `setMedia()` 参数播放
- `setGlobalOption('subtitle.fonts.file', 'rawfile:path/of/font.ttf);` 设置字幕默认字体