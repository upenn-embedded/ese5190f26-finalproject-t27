import asyncio
from aiohttp import web, WSMsgType

browser_clients = set()
esp32_clients = set()

async def index_handler(request):
    return web.FileResponse('./index3.html')

async def ws_handler(request):
    ws = web.WebSocketResponse()
    await ws.prepare(request)

    browser_clients.add(ws)
    print(f"[WS] Client connected. Browsers: {len(browser_clients)}, ESP32: {len(esp32_clients)}")

    try:
        async for msg in ws:
            if msg.type == WSMsgType.BINARY:
                data = msg.data

                # 1. 來自 ESP32 的 270-byte WIFI_OUT_Data 封包 (0x1B 0xC2 開頭)
                if len(data) == 270 and data[0] == 0x1B and data[1] == 0xC2:
                    if ws not in esp32_clients:
                        browser_clients.discard(ws)
                        esp32_clients.add(ws)
                        print("[WS] ESP32 WIFI_OUT_Data stream registered!")

                    for client in list(browser_clients):
                        if not client.closed:
                            await client.send_bytes(data)

                # 2. 來自手機網頁的 5-byte 搖桿控制封包 (0xCC 開頭)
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
    print("Starting AMG8833 + US-100 + Joystick Server on http://0.0.0.0:8080 ...")
    web.run_app(app, host='0.0.0.0', port=8080)