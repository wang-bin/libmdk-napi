## 1.4.0

* vulkan 渲染支持，包括渲染硬件解码帧

## 1.3.0

* 修复硬件解码器一个崩溃
* 修复 HLG 亮度问题
* 字幕延迟设置，字幕样式在播放器设置不生效修复

## 1.2.0

* 支持杜比视界 profile 7 FEL 解码渲染
* 支持 hdr gain map 解码渲染
* 修复 jpeg 图片硬解不显示

## 1.1.0

* 字幕支持系统字体
* 支持 x86_64
* 改善音频渲染
* 支持 FFmpeg 9.0

## 1.0.0

* 升级 libmdk 支持磁盘缓存、解码器丢帧、ProRes Raw解码渲染等
* 内置 libdav1d 解码 av1

## 0.3.0

* 支持 rawfile
* 增加 onMediaStatus, onStateChanged, onEvent, onLoop
* prepare、seek 支持执行完成的回调

## 0.2.0

* MediaInfo 接口
* Global options 接口
* seek 选项
* 支持设置字幕字体文件


## 0.1.0

* 基本播放能力
* 硬件解码
* OHAudio 音频渲染，OpenGL ES3 视频渲染
* HDR、杜比视界