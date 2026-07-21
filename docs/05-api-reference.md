# 05 — API 接口参考

## 前置条件

NeteaseCloudMusicApi 需运行在局域网可访问的机器上，默认端口 3000。

```
API_BASE_URL = "http://<局域网IP>:3000"
```

项目地址：https://github.com/Binaryify/NeteaseCloudMusicApi

启动方式：
```bash
git clone https://github.com/Binaryify/NeteaseCloudMusicApi.git
cd NeteaseCloudMusicApi
npm install
node app.js
```

---

## 接口列表

### 1. 推荐歌单
```
GET /personalized?limit=20
```

**响应**：
```json
{
  "code": 200,
  "result": [
    {
      "id": 123456,
      "name": "华语经典｜百听不厌的华语热歌",
      "picUrl": "https://p1.music.126.net/xxx.jpg",
      "playCount": 12345678
    }
  ]
}
```

### 2. 歌单详情
```
GET /playlist/detail?id={playlistId}
```

**响应**：
```json
{
  "code": 200,
  "playlist": {
    "id": 123456,
    "name": "歌单名称",
    "coverImgUrl": "https://...",
    "tracks": [
      {
        "id": 100001,
        "name": "歌曲名",
        "ar": [{ "name": "歌手名" }],
        "al": { "name": "专辑名", "picUrl": "https://..." },
        "dt": 245000
      }
    ]
  }
}
```

> `dt` 为时长（毫秒），`ar` 为歌手数组

### 3. 歌曲播放 URL
```
GET /song/url?id={songId}
```

**响应**：
```json
{
  "code": 200,
  "data": [
    {
      "id": 100001,
      "url": "https://m801.music.126.net/xxx.mp3",
      "br": 320000,
      "type": "mp3"
    }
  ]
}
```

> `url` 可能为空（歌曲无版权），需做空值判断

### 4. 搜索
```
GET /search?keywords={keywords}&type=1&limit=30
```

> `type=1` 表示单曲搜索

**响应**：
```json
{
  "code": 200,
  "result": {
    "songs": [
      {
        "id": 100001,
        "name": "歌曲名",
        "ar": [{ "name": "歌手" }],
        "al": { "name": "专辑", "picUrl": "https://..." },
        "dt": 245000
      }
    ]
  }
}
```

---

## 错误处理

| HTTP 状态码 | 处理方式 |
|-------------|----------|
| 200 code=200 | 正常，解析数据 |
| 200 code≠200 | API 业务错误，显示 message |
| 连接超时 | 显示 "网络连接超时，请检查 API 服务器" |
| 4xx/5xx | 显示 "服务器错误 (状态码: xxx)" |
