# 02 — 技术架构设计

## 整体架构

```
┌──────────────────────────────────────────┐
│             Switch (Atmosphère)            │
│  ┌──────────────────────────────────────┐ │
│  │        NRO 应用 (C++17 / SDL2)       │ │
│  │                                      │ │
│  │  ┌─────────────┐  ┌───────────────┐  │ │
│  │  │   UI 层      │  │  音频播放层   │  │ │
│  │  │  SDL2 渲染   │  │  SDL2_mixer   │  │ │
│  │  │  自定义组件   │  │  mpg123 解码  │  │ │
│  │  └──────┬──────┘  └───────┬───────┘  │ │
│  │         │                 │          │ │
│  │  ┌──────┴─────────────────┴───────┐  │ │
│  │  │        网络层 (libcurl)         │  │ │
│  │  │    → NeteaseCloudMusicApi      │  │ │
│  │  └─────────────────────────────────┘ │ │
│  └──────────────────────────────────────┘ │
│              ↕ HTTP REST                    │
│  ┌──────────────────────────────────────┐ │
│  │  NeteaseCloudMusicApi (Node.js)      │ │
│  │  运行在局域网 PC / 服务器             │ │
│  └──────────────────────────────────────┘ │
└──────────────────────────────────────────┘
```

## 技术栈

| 层级 | 技术 | 版本要求 |
|------|------|----------|
| 语言 | C++17 | GCC 14+ (devkitA64) |
| 图形/输入 | SDL2 | switch-portlibs |
| 图片加载 | SDL2_image | switch-portlibs |
| 字体渲染 | SDL2_ttf | switch-portlibs |
| 音频播放 | SDL2_mixer (mpg123) | switch-portlibs |
| 网络请求 | libcurl | switch-portlibs |
| JSON 解析 | nlohmann/json | v3.11+ (header-only) |
| 构建系统 | Makefile + devkitA64 | devkitPro r22+ |

## 模块设计

### UI 模块 (`source/ui/`)
自绘 UI 组件库，继承关系：
```
UIView (基类：frame, backgroundColor, cornerRadius, hidden)
  ├── UILabel (文本渲染，SDL2_ttf)
  ├── UIImageView (图片显示，SDL2_image)
  ├── UIButton (点击响应，触屏+按键)
  └── UIScrollView (可滚动容器)
```

### 页面模块 (`source/pages/`)
```
App (应用壳)
  ├── DiscoverPage (发现页 — 推荐歌单网格)
  ├── PlaylistPage (歌单页 — 歌单列表)
  ├── SearchPage (搜索页 — 搜索框+结果)
  ├── PlaylistDetailPage (歌单详情 — 歌曲列表)
  └── NowPlayingPage (正在播放 — 全屏播放)
```

### 播放器模块 (`source/player/`)
```
AudioPlayer
  - play(url)
  - pause()
  - resume()
  - stop()
  - seek(position)
  - getPosition()
  - getDuration()
  - setVolume(0-128)
```

### 网络模块 (`source/network/`)
```
HttpClient::get(url) → JSON string
HttpClient::download(url, path) → bool

API::getRecommendedPlaylists() → vector<Playlist>
API::getPlaylistDetail(id) → Playlist
API::getSongUrl(id) → string
API::search(keywords) → vector<Song>
```

### 数据模型 (`source/models/`)
```
Song { id, name, artists[], album, duration, coverUrl, audioUrl }
Playlist { id, name, coverUrl, description, songs[] }
```

## 数据流

```
用户点击歌单
  → DiscoverPage 触发回调
  → App 切换页面到 PlaylistDetailPage
  → PlaylistDetailPage 调用 API::getPlaylistDetail(id)
  → API 通过 HttpClient 请求 NeteaseCloudMusicApi
  → 解析 JSON 为 Playlist 对象
  → UI 渲染歌曲列表

用户点击歌曲
  → API::getSongUrl(id) 获取播放 URL
  → AudioPlayer::play(url) 开始播放
  → 底部播放栏更新歌曲信息
```

## 配置文件

在 `source/Config.h` 中定义：
```cpp
#define API_BASE_URL "http://192.168.1.100:3000"
#define FONT_PATH "romfs:/fonts/SourceHanSansSC-Regular.otf"
```
