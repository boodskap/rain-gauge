// Solar rain gauge: Seeed XIAO nRF52840 + Wio-SX1262 + a tipping bucket with a reed switch.
// Counts the tips while the chip sleeps, and works out the rain of the last 24 hours, how hard it
// rains and the total. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every
// sensor product shares.
#include "rain_math.h"
#include "sensor_node.h"

// The reed switch is between this pin and GND. A resistor on the board pulls the pin up: the
// switch stays closed for as long as the bucket rests on its side, and the chip's own pull-up
// would use far more current all that time.
constexpr uint8_t PIN_BUCKET = D6;

rain::BucketInput bucket;
rain::RainLog rainLog;

void lookAtBucket() {
  const uint32_t now = millis();
  if (bucket.look(digitalRead(PIN_BUCKET) == LOW, now)) rainLog.tip(now);
}

// ---------- The total, kept when the power goes ----------

struct SavedCount {
  uint32_t tips;
  uint32_t inverse;  // ~tips, to find damage
};
constexpr const char* COUNT_FILE = "/count";
constexpr uint32_t SAVE_EVERY_MS = 6UL * 3600 * 1000;  // not more often, to spare the flash

uint32_t tipsBefore = 0;  // from before the last power-up
uint32_t savedTips = 0, savedAt = 0;
bool countLoaded = false;

void loadCount() {
  SavedCount saved;
  if (readFile(COUNT_FILE, &saved, sizeof(saved)) && saved.inverse == ~saved.tips) tipsBefore = saved.tips;
  savedTips = tipsBefore;
  countLoaded = true;
}

void saveCount() {
  const uint32_t tips = tipsBefore + rainLog.tips();
  if (tips == savedTips) return;
  const SavedCount saved = {tips, ~tips};
  if (!writeFile(COUNT_FILE, &saved, sizeof(saved))) return;
  savedAt = millis();
  savedTips = tips;
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  pinMode(PIN_BUCKET, INPUT);
  delay(20);  // the capacitor on the pin has to charge first
  bucket.begin(digitalRead(PIN_BUCKET) == LOW);
  rainLog.begin(millis());
  attachInterrupt(PIN_BUCKET, lookAtBucket, CHANGE);
}

bool tellingStart = false;  // the report on its way tells that a shower has begun

void measure(sensorlink::Report& report, float chipC) {
  if (!countLoaded) loadCount();

  // No tip may come in between while these are read.
  noInterrupts();
  lookAtBucket();  // in case the contact settled without another change
  const uint32_t now = millis();
  bucket.update(now);
  rainLog.update(now);
  const uint32_t tips = tipsBefore + rainLog.tips();
  const uint32_t inDay = rainLog.tipsInDay();
  const uint32_t inTenMinutes = rainLog.tipsInTenMinutes();
  tellingStart = rainLog.started();
  interrupts();

  const int32_t perTip = setting(sensorlink::kRainUmPerTip);
  report.values.add(sensorlink::kRain24h, rain::tenths(inDay, perTip));
  report.values.add(sensorlink::kRainRate, rain::tenths(inTenMinutes * 6, perTip));  // for an hour
  report.values.add(sensorlink::kRain, rain::tenths(tips, perTip));
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));

  if (report.batteryMv < BATTERY_SAVE_MV || millis() - savedAt >= SAVE_EVERY_MS) saveCount();
}

// The first tip of a shower is told at once, not at the next report.
bool reportNow() { return rainLog.started(); }

void reported(bool delivered) {
  if (delivered && tellingStart) rainLog.forgetStart();
  tellingStart = false;
}

void beforeRestart() {
  if (countLoaded) saveCount();
}

void setup() { beginNode(); }
void loop() { runNode(); }
