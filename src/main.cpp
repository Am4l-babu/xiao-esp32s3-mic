#include <Arduino.h>
#include <driver/i2s.h>

// --- Microphone (INMP441) Pin Definitions ---
#define MIC_WS 9
#define MIC_SD 1
#define MIC_SCK 44
#define I2S_MIC_PORT I2S_NUM_0

// --- Speaker Amplifier (MAX98357A) Pin Definitions ---
#define AMP_LRC 4
#define AMP_BCLK 7
#define AMP_DIN 2
#define I2S_AMP_PORT I2S_NUM_1

static bool checkI2sResult(const char *step, esp_err_t err) {
  if (err == ESP_OK) {
    return true;
  }

  Serial.printf("[I2S] %s failed (err=%d)\n", step, static_cast<int>(err));
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  Serial.println();
  Serial.println("Starting I2S Real-Time Audio Pass-Through...");

  // 1) Configure Microphone (RX - Receiver)
  i2s_config_t mic_config = {
      .mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_RX),
      .sample_rate = 16000,
      .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT, // 24-bit data in 32-bit frame
      .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
      .communication_format = I2S_COMM_FORMAT_STAND_I2S,
      .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
      .dma_buf_count = 8,
      .dma_buf_len = 64,
      .use_apll = false,
      .tx_desc_auto_clear = false,
      .fixed_mclk = 0,
  };

  i2s_pin_config_t mic_pins = {
      .bck_io_num = MIC_SCK,
      .ws_io_num = MIC_WS,
      .data_out_num = I2S_PIN_NO_CHANGE,
      .data_in_num = MIC_SD,
  };

  if (!checkI2sResult("i2s_driver_install mic", i2s_driver_install(I2S_MIC_PORT, &mic_config, 0, nullptr))) {
    return;
  }
  if (!checkI2sResult("i2s_set_pin mic", i2s_set_pin(I2S_MIC_PORT, &mic_pins))) {
    return;
  }

  // 2) Configure Amplifier (TX - Transmitter)
  i2s_config_t amp_config = {
      .mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_TX),
      .sample_rate = 16000, // Must match microphone sample rate
      .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
      .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
      .communication_format = I2S_COMM_FORMAT_STAND_I2S,
      .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
      .dma_buf_count = 8,
      .dma_buf_len = 64,
      .use_apll = false,
      .tx_desc_auto_clear = true, // Clears TX buffer when no new data
      .fixed_mclk = 0,
  };

  i2s_pin_config_t amp_pins = {
      .bck_io_num = AMP_BCLK,
      .ws_io_num = AMP_LRC,
      .data_out_num = AMP_DIN,
      .data_in_num = I2S_PIN_NO_CHANGE,
  };

  if (!checkI2sResult("i2s_driver_install amp", i2s_driver_install(I2S_AMP_PORT, &amp_config, 0, nullptr))) {
    return;
  }
  if (!checkI2sResult("i2s_set_pin amp", i2s_set_pin(I2S_AMP_PORT, &amp_pins))) {
    return;
  }

  i2s_zero_dma_buffer(I2S_AMP_PORT);

  delay(100);
  Serial.println("System Ready. Speak into the mic!");
}

void loop() {
  int32_t sample = 0;
  size_t bytes_read = 0;
  size_t bytes_written = 0;

  // 1) Read raw audio data from the microphone
  esp_err_t read_result = i2s_read(I2S_MIC_PORT, &sample, sizeof(sample), &bytes_read, portMAX_DELAY);

  if (read_result == ESP_OK && bytes_read == sizeof(sample)) {
    // 2) Write the exact same raw frame to the amplifier
    // No shift is applied so the 32-bit frame is passed through unchanged.
    i2s_write(I2S_AMP_PORT, &sample, sizeof(sample), &bytes_written, portMAX_DELAY);
  }
}
