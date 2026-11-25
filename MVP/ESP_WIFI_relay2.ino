#include <WiFi.h>
#include <WebSocketsClient.h>

//----------Wifi Setting
const char* WIFI_SSID = "GalaxyS21";
const char* WIFI_PASS = "tablecontent"; 

//---------Websocket server setting
const uint16_t SERVER_PORT = 8080;
const char*    SERVER_PATH = "/ws";

//--------Baut rate setting
#define UART_BAUD 1000000


//------------------------------
WebSocketsClient webSocket;
bool wsConnected = false;
bool uart_rx_flag = false;

//-----------Wifi package
typedef struct __attribute__((packed)){
    uint8_t header[2];
    uint8_t typeId;
    uint16_t typepacknum;
    uint32_t totalpacknum;
    uint16_t datalength;
    float AMG_data[64];
    uint16_t US_data;
    uint8_t crc;
}WIFI_OUT_Data;

typedef struct __attribute__((packed)){
    uint8_t header[2];
    uint8_t typeId;
    uint16_t typepacknum;
    uint32_t totalpacknum;
    uint16_t datalength;
    uint8_t Mic_data[128];
    uint8_t crc;
}WIFI_OUT2_Data;

WIFI_OUT_Data wifiOut;
WIFI_OUT2_Data wifiOut2;



//-------define variables
uint8_t uart_rx_buff[800];
uint8_t databuff[300];
int8_t currentJoyX = 0;
int8_t currentJoyY = 0;
int16_t rxlen = 0;
uint16_t rxlen_limit=788;
uint16_t datalength =0;

uint8_t micDataPackIndex = 0;


uint8_t CRC_cal(uint8_t *data, size_t size)
{
    uint16_t i;
    uint8_t crctmp = 0; //CRC initial value
    
    for(i=0; i< (size-1); i++)
    {
        crctmp ^= data[i];
    } 
    return crctmp;
}

void wifiSend(uint8_t *data, size_t size)
{
  if (!wsConnected) 
    {
        return; 
    }
  data[size-1] = CRC_cal(data, size);
  webSocket.sendBIN(data, size);
  Serial.println("WIFI Send");
}

void uartDataProcessor()
{
  uint16_t buffindex = 0;
  uint16_t datalength = 0;
  uint16_t i,j;
  uint8_t crc_cal = 0;
  uint8_t crc_rx = 0;

  if((uart_rx_buff[0] == 0x7A)&&(uart_rx_buff[1]==0xB8))
  {
    datalength = (uart_rx_buff[10]<<8) | uart_rx_buff[9];
   // Serial.print("Data length:");
   // Serial.println(datalength);
    crc_cal = CRC_cal(uart_rx_buff, (datalength+12));
    crc_rx = uart_rx_buff[datalength+11];
    if(crc_cal != crc_rx)
    {
      Serial.printf("Receive CRC:  0x%02X != Calculate CRC:  0x%02X", crc_cal, crc_rx);
      return;
    }

    switch(uart_rx_buff[2])
    {
      case 0x11:
          Serial.println("AMG package received");
          memcpy(wifiOut.AMG_data, &uart_rx_buff[11], 64 * sizeof(float));
          wifiSend((uint8_t *)&wifiOut, sizeof(wifiOut));
        break;
      case 0x22:
          Serial.println("US package received");
          wifiOut.US_data =  (uart_rx_buff[12]<<8) | uart_rx_buff[11];
        break;
      case 0x33:
          Serial.println("MIC package received");
          memcpy((wifiOut2.Mic_data+micDataPackIndex*32), &uart_rx_buff[11], 32 * sizeof(uint8_t));
          micDataPackIndex++;
          if(micDataPackIndex == 4)
          {
            wifiSend((uint8_t *)&wifiOut2, sizeof(wifiOut2));
            micDataPackIndex = 0;
          }

      //    for(i=0;i<32;i++)
      //   {
      //      Serial.printf("0x%02X ", uart_rx_buff[i+11]);
      //    }
        break;
     // default:
    }
  }
  else
  {
    return;
  }

}


 

 
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
{
  switch (type) 
  {
    case WStype_DISCONNECTED:
      wsConnected = false;
      currentJoyX = 0;  
      currentJoyY = 0;
      Serial.println("[WS] Disconnected from server (Joystick reset to 0, 0)");
      break;

    case WStype_CONNECTED:
      wsConnected = true;
      Serial.printf("[WS] Connected to server at %s\n", payload);
      break;

    case WStype_BIN:
      // 5byte package from smartphone: [0xCC, 0x01, joyX, joyY, XOR_CRC]
      if (length == 5 && payload[0] == 0xCC && payload[1] == 0x01)
      {
        uint8_t calcCrc = payload[0] ^ payload[1] ^ payload[2] ^ payload[3];
        if (calcCrc == payload[4])
        {
          currentJoyX = (int8_t)payload[2];
          currentJoyY = (int8_t)payload[3];
          Serial.printf("[Joystick] X: %4d | Y: %4d\n", currentJoyX, currentJoyY);

          // send jackhead data to ATMEGA328
          Serial1.write(payload, 5);
        }
        else
        {
          Serial.printf("[Joystick CRC Err] Recv: 0x%02X != Calc: 0x%02X\n", payload[4], calcCrc);
        }
      }
      break;

    default:
      break;
  }
}



void setup() {

wifiOut.header[0]=0x1B;
wifiOut.header[1]=0xC2;
wifiOut.typeId = 0x31;
wifiOut.datalength = sizeof(float)*64 + sizeof(uint16_t)*1;
wifiOut.typepacknum = 0;
wifiOut.totalpacknum = 0;
wifiOut.US_data = 0;

wifiOut2.header[0]=0x1B;
wifiOut2.header[1]=0xC2;
wifiOut2.typeId = 0x35;
wifiOut2.datalength = sizeof(uint8_t)*128;
wifiOut2.typepacknum = 0;
wifiOut2.totalpacknum = 0;

  Serial.begin(115200);
  Serial1.begin(UART_BAUD);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.println("Connecting to Smart Phone AP");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  IPAddress phoneIp = WiFi.gatewayIP();
  Serial.println("\nWi-Fi Connected!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("Target Phone Server IP: ");
  Serial.println(phoneIp);

  webSocket.begin(phoneIp.toString(), SERVER_PORT, SERVER_PATH);
  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(1500);
}



void loop()
{

  uint8_t uartTmp;
  uint16_t i,j;


if (WiFi.status() != WL_CONNECTED)
{
  if (wsConnected)
  {
    webSocket.disconnect();
  }
  wsConnected = false;
  currentJoyX = 0;
  currentJoyY = 0;
  WiFi.reconnect();
  delay(2000);
  return;
}


  while (Serial1.available())
  {
    uartTmp=Serial1.read();
    if(rxlen==0)
    {
      if(uartTmp == 0x7A)
     {
       uart_rx_buff[rxlen] = uartTmp;
      }
     else
     {
      continue;
     }
    }

    if(rxlen==1)
    {
      if(uartTmp == 0xB8)
     {
       uart_rx_buff[rxlen] = uartTmp;
      }
     else
     {
      rxlen = 0;
      continue;
     }
    }

   if(rxlen>=2)
   {
     uart_rx_buff[rxlen] = uartTmp;      
      if(rxlen==10)
      {
        datalength = (uart_rx_buff[10]<<8) | uart_rx_buff[9];
   //     Serial.printf("Datalength %d" , datalength);
        rxlen_limit = datalength + 12;
      }  
     if(rxlen >= (rxlen_limit-1))
     {
      rxlen = 0;
      uartDataProcessor();
    //  uart_rx_flag = true;
      continue;
   //   Serial.println("Next");
     }
   }
  rxlen++;
  }

 // if(uart_rx_flag == true)
 // {
 //   uart_rx_flag = false;
 //   uartDataProcessor();
 // }


  webSocket.loop();
}




