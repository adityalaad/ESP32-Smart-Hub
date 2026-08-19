#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <TFT_eSPI.h>
#include <time.h>
#include "esp_system.h"
#include "secrets.h"

// --------------------------------------

#define GMT_OFFSET 0
#define DAYLIGHT_OFFSET 3600

#define CLOCK_SCREEN_TIME 15000
#define MESSAGE_SCREEN_TIME 12000

#define BACKGROUND TFT_BLACK
#define PRIMARY TFT_MAGENTA
#define SECONDARY TFT_WHITE

// --------------------------------------

TFT_eSPI tft = TFT_eSPI();

unsigned long screenTimer = 0;
int currentScreen = 0;

// --------------------------------------
// Function declarations
// --------------------------------------

void setupTime();
void drawBoot();
void drawClock();
void updateClock();
int calculateDaysTogether();
void drawDaysTogether();
void drawWrappedText(String text, int width);
void drawPhrase();
void connectWiFi();

// --------------------------------------

const char* phrases[] =
{
    "I love you <3",
    "I'm so proud of you",
    "You got this",
    "You're amazing",
    "Nom",
    "You should be a model",
    "NYOM",
    "I love you more",
    "Don't doubt yourself",
    "Karam karo",
    "You're badass",
    "Shashtra uthao, Parth",
    "Weirdo",
    "No, you're weirder",
    "WADDIDO",
    "Currently thinking of you",
    "Dreaming of you right now",
    "You're from South London",
};

const int phraseCount = sizeof(phrases) / sizeof(phrases[0]);
int currentPhrase = 0;

unsigned long phraseTimer = 0;

int lastDrawnScreen = -1;
int lastPhrase = -1;
int lastMinute = -1;

// --------------------------------------

void setupTime();
void drawBoot();
void drawClock();
void updateClock();
int calculateDaysTogether();
void drawDaysTogether();
void drawWrappedText(String text, int width);
void drawPhrase();
void connectWiFi();

// --------------------------------------

void drawBoot()
{
    tft.fillScreen(BACKGROUND);

    tft.setTextColor(PRIMARY);
    tft.setTextSize(3);

    tft.setCursor(45,60);
    tft.println("Aarya's Smart");
    tft.setCursor(45,100);
    tft.println("Hub");

    tft.setTextColor(SECONDARY);
    tft.setTextSize(2);
    tft.setCursor(70,160);

    float temp = temperatureRead();
    tft.print("CPU: ");
    tft.print(temp);
    tft.println(" C");

    delay(3000);
}

// --------------------------------------

void drawClock()
{
    struct tm timeinfo;

    if(!getLocalTime(&timeinfo))
        return;


    tft.fillScreen(BACKGROUND);


    char timeBuffer[10];

    sprintf(
        timeBuffer,
        "%02d:%02d",
        timeinfo.tm_hour,
        timeinfo.tm_min
    );


    tft.setTextColor(PRIMARY);
    tft.setTextSize(7);

    int timeWidth = tft.textWidth(timeBuffer);

    tft.setCursor(
        (320-timeWidth)/2,
        85
    );

    tft.print(timeBuffer);



    char dateBuffer[30];

    sprintf(
        dateBuffer,
        "%02d/%02d/%04d",
        timeinfo.tm_mday,
        timeinfo.tm_mon+1,
        timeinfo.tm_year+1900
    );


    tft.setTextColor(SECONDARY);
    tft.setTextSize(2);

    int dateWidth = tft.textWidth(dateBuffer);

    tft.setCursor(
        (320-dateWidth)/2,
        155
    );

    tft.print(dateBuffer);


    lastMinute = timeinfo.tm_min;
}

// --------------------------------------

void updateClock()
{
    struct tm timeinfo;

    if(!getLocalTime(&timeinfo))
        return;


    if(timeinfo.tm_min == lastMinute)
        return;


    lastMinute = timeinfo.tm_min;


    // erase old time only
    tft.fillRect(
        40,
        75,
        240,
        70,
        BACKGROUND
    );


    char timeBuffer[10];

    sprintf(
        timeBuffer,
        "%02d:%02d",
        timeinfo.tm_hour,
        timeinfo.tm_min
    );


    tft.setTextColor(PRIMARY);
    tft.setTextSize(7);


    int timeWidth = tft.textWidth(timeBuffer);

    tft.setCursor(
        (320-timeWidth)/2,
        85
    );

    tft.print(timeBuffer);
}

// --------------------------------------

int calculateDaysTogether()
{
    struct tm startDate = {};
    startDate.tm_year = START_YEAR - 1900;
    startDate.tm_mon  = START_MONTH - 1;
    startDate.tm_mday = START_DAY;
    time_t startTime = mktime(&startDate);
    time_t now;
    time(&now);
    double difference = difftime(now, startTime);

    return difference / 86400;
}

// --------------------------------------

void drawDaysTogether()
{
    tft.fillScreen(BACKGROUND);
    int days = calculateDaysTogether();
    String title = "Days Together";

    tft.setTextSize(2);
    tft.setTextColor(SECONDARY);
    int titleWidth = tft.textWidth(title);
    tft.setCursor(
        (320-titleWidth)/2,
        35
    );
    tft.print(title);

    String dayString = String(days);
    tft.setTextSize(8);
    tft.setTextColor(PRIMARY);
    int numberWidth = tft.textWidth(dayString);
    tft.setCursor(
        (320-numberWidth)/2,
        95
    );
    tft.print(dayString);
}

// --------------------------------------

void drawWrappedText(String text, int width)
{
    String lines[5];
    int lineCount = 0;

    // Split text into lines
    while(text.length() > 0 && lineCount < 5)
    {
        int split = text.length();
        while(tft.textWidth(text.substring(0, split)) > width)
        {
            split--;
        }
        lines[lineCount] = text.substring(0, split);
        lineCount++;

        text = text.substring(split);
        text.trim();
    }

    // Calculate vertical centre
    int lineHeight = 35;
    int totalHeight = lineCount * lineHeight;
    int startY = (240 - totalHeight) / 2;

    // Draw each centred line
    for(int i = 0; i < lineCount; i++)
    {
        int lineWidth = tft.textWidth(lines[i]);
        tft.setCursor(
            (320 - lineWidth) / 2,
            startY + (i * lineHeight)
        );
        tft.print(lines[i]);
    }
}

// --------------------------------------

void drawPhrase()
{
    tft.fillScreen(BACKGROUND);

    struct tm timeinfo;
    if(!getLocalTime(&timeinfo))
        return;


    char timeBuffer[10];

    sprintf(
        timeBuffer,
        "%02d:%02d",
        timeinfo.tm_hour,
        timeinfo.tm_min
    );


    char dateBuffer[20];

    sprintf(
        dateBuffer,
        "%02d/%02d/%04d",
        timeinfo.tm_mday,
        timeinfo.tm_mon+1,
        timeinfo.tm_year+1900
    );


    // TIME TOP LEFT
    tft.setTextColor(SECONDARY);
    tft.setTextSize(2);

    tft.setCursor(
        8,
        8
    );

    tft.print(timeBuffer);



    // DATE TOP RIGHT
    tft.setTextColor(SECONDARY);
    tft.setTextSize(2);

    int dateWidth = tft.textWidth(dateBuffer);

    tft.setCursor(
        320 - dateWidth - 8,
        8
    );

    tft.print(dateBuffer);



    // PHRASE
    tft.setTextColor(PRIMARY);
    tft.setTextSize(3);

    drawWrappedText(
        phrases[currentPhrase],
        280
    );
}

// --------------------------------------

void connectWiFi()
{
#ifdef WOKWI

    tft.fillScreen(BACKGROUND);
    tft.setTextColor(PRIMARY);
    tft.setTextSize(2);
    tft.setCursor(40, 100);
    tft.println("Connecting WiFi");

    WiFi.mode(WIFI_STA);
    WiFi.begin("Wokwi-GUEST", "", 6);

    int attempts = 0;

    while(WiFi.status() != WL_CONNECTED && attempts < 50)
    {
        delay(100);
        attempts++;
    }

    tft.fillScreen(BACKGROUND);

    if(WiFi.status() == WL_CONNECTED)
    {
        tft.setCursor(40, 100);
        tft.println("WiFi Connected");
    }
    else
    {
        tft.setCursor(40, 100);
        tft.println("WiFi Failed");
    }

    delay(1000);

#else

    WiFiManager wm;

    tft.fillScreen(BACKGROUND);
    tft.setTextColor(PRIMARY);
    tft.setTextSize(2);
    tft.setCursor(40, 100);
    tft.println("WiFi Setup");

    bool result = wm.autoConnect("ESP32 Smart Hub");

    if(!result)
    {
        tft.fillScreen(BACKGROUND);
        tft.setCursor(40, 100);
        tft.println("WiFi Failed");
        delay(3000);
        ESP.restart();
    }

    tft.fillScreen(BACKGROUND);
    tft.setCursor(40, 100);
    tft.println("WiFi Connected");

    delay(1000);

#endif
}

// --------------------------------------

void setupTime()
{
    configTime(
        GMT_OFFSET,
        DAYLIGHT_OFFSET,
        "pool.ntp.org",
        "time.nist.gov"
    );

    tft.fillScreen(BACKGROUND);
    tft.setTextColor(PRIMARY);
    tft.setTextSize(2);
    tft.setCursor(40,100);
    tft.println("Syncing Time");

    struct tm timeinfo;
    int attempts = 0;

    while(!getLocalTime(&timeinfo) && attempts < 20)
    {
        delay(500);
        attempts++;
    }
    tft.fillScreen(BACKGROUND);
    if(attempts >= 20)
    {
        tft.setCursor(40,100);
        tft.println("Time Failed");
    }

    else
    {
        tft.setCursor(40,100);
        tft.println("Time Ready");
    }

    delay(1000);
}

// --------------------------------------

void setup()
{
    Serial.begin(115200);

    // Display startup
    tft.init();
    tft.setRotation(3);
    tft.fillScreen(BACKGROUND);

    drawBoot();
    connectWiFi();
    setupTime();
    screenTimer = millis();
    phraseTimer = millis();
    delay(10000);
}

// --------------------------------------

void loop() {
    if(millis()-screenTimer > CLOCK_SCREEN_TIME)
    {
        screenTimer = millis();
        currentScreen++;
        if(currentScreen > 2)
            currentScreen = 0;
        lastDrawnScreen = -1;
    }


    if(millis()-phraseTimer > MESSAGE_SCREEN_TIME)
    {
        phraseTimer = millis();
        currentPhrase++;
        if(currentPhrase >= phraseCount)
            currentPhrase = 0;
        lastDrawnScreen = -1;
    }

    if(currentScreen != lastDrawnScreen)
    {
        switch(currentScreen)
        {
            case 0:
                drawClock();
                break;

            case 1:
                drawDaysTogether();
                break;

            case 2:
                drawPhrase();
                break;
        }
        lastDrawnScreen = currentScreen;
    }

    if(currentScreen == 0) {
        updateClock();
    }

    delay(100);
}
