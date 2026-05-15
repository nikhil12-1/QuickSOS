# QuickSOS - NodeMCU Telegram Alert Button

A simple ESP8266 NodeMCU sketch that sends a Telegram alert message when the built-in FLASH button is pressed.

## What it does

- Connects NodeMCU to Wi-Fi
- Monitors the `FLASH` button on GPIO0
- Sends a Telegram message via the Bot API when the button is pressed
- Uses HTTPS POST with a JSON payload for reliable delivery
- Blinks the built-in LED to indicate success or failure

## Hardware

- ESP8266 NodeMCU
- USB cable for power and programming
- Telegram bot and chat ID

## Required libraries

- `ESP8266WiFi`
- `ESP8266HTTPClient`
- `WiFiClientSecure`

These are available in the Arduino ESP8266 board package.

## Configuration

Open `NodeMCU_Telegram_Alert.ino` and update the following values:

```cpp
const char* SSID      = "<your-wifi-ssid>";
const char* PASSWORD  = "<your-wifi-password>";
const char* BOT_TOKEN = "<your-telegram-bot-token>";
const char* CHAT_ID   = "<your-telegram-chat-id>";
```

## How to use

1. Flash the sketch to the NodeMCU using the Arduino IDE.
2. Open the Serial Monitor at `115200` baud.
3. Wait for Wi-Fi to connect.
4. Press the built-in `FLASH` button.
5. The code sends an alert message to the configured Telegram chat.

### LED feedback

- 3 short blinks: message sent successfully
- 1 long blink: message failed

## Notes

- The sketch uses `client.setInsecure()` to skip SSL certificate verification. This is convenient for hobby use but not recommended for production environments.
- `BUTTON_PIN` is set to `GPIO0`, which is also the default flash button on NodeMCU.
- `LED_PIN` uses `LED_BUILTIN`, which is active LOW on most NodeMCU boards.

## Example alert text

`🚨 Alert! Button pressed at CGC Landran, Punjab 📍`

## License

Use and modify freely for personal projects.
