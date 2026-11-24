import asyncio
from aiohttp import web, WSMsgType

browser_clients = set()
esp32_clients = set()

async def index_handler(request):
    return web.FileResponse('./index5.html')

async def ws_handler(request):
    ws = web.WebSocketResponse()
    await ws.prepare(request)

    browser_clients.add(ws)
    print(f"[WS] Client connected. Browsers: {len(browser_clients)}, ESP32: {len(esp32_clients)}")

    try:
        async for msg in ws:
            if msg.type == WSMsgType.BINARY:
                data = msg.data

                # 1. 來自 ESP32 的感測器封包：
                #    - 270 Bytes (typeId 0x31): AMG8833 + US-100
                #    - 140 Bytes (typeId 0x35): 8-bit 11kHz Mic_data[128]
                if len(data) >= 12 and data[0] == 0x1B and data[1] == 0xC2 and data[2] in (0x31, 0x35):
                    if ws not in esp32_clients:
                        browser_clients.discard(ws)
                        esp32_clients.add(ws)
                        print("[WS] ESP32 telemetry & audio stream registered!")

                    for client in list(browser_clients):
                        if not client.closed:
                            await client.send_bytes(data)

                # 2. 來自手機網頁的 5-byte 雙軸搖桿控制封包 (0xCC 開頭) -> 轉發給 ESP32
                elif len(data) == 5 and data[0] == 0xCC:
                    for esp in list(esp32_clients):
                        if not esp.closed:
                            await esp.send_bytes(data)

            elif msg.type == WSMsgType.ERROR:
                print(f"[WS] Connection error: {ws.exception()}")
    finally:
        browser_clients.discard(ws)
        esp32_clients.discard(ws)
        print(f"[WS] Disconnected. Browsers: {len(browser_clients)}, ESP32: {len(esp32_clients)}")

    return ws

app = web.Application()
app.router.add_get('/', index_handler)
app.router.add_get('/ws', ws_handler)

if __name__ == '__main__':
    print("Starting AMG8833 + US-100 + Audio (11kHz) + Dual-Joystick Server on port 8080 ...")
    web.run_app(app, host='0.0.0.0', port=8080)