#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "wifi_setup.h"
#include "esp_log.h"

#include "esp_wifi.h"
#include "esp_http_client.h"
#include "config.h"

#include "esp32-dht11.h"
#define CONFIG_DHT11_PIN GPIO_NUM_21
#define CONFIG_CONNECTION_TIMEOUT 5


// const char* server = "http://192.168.0.123:5000/api/data";
const char* server = "http://" SERVER_IP ":" STRINGIFY(SERVER_PORT) "/api/data";

float read_temperature(dht11_t *dht11_sensor) {
    if(!dht11_read(dht11_sensor, CONFIG_CONNECTION_TIMEOUT))
      {  
        printf("[Temperature]> %.2f \n", dht11_sensor->temperature);
        printf("[Humidity]> %.2f \n", dht11_sensor->humidity);
      }
    return dht11_sensor->temperature; 
}

void send_temperature_data(float temperature, float humidity) {
    char post_data[50];
    snprintf(post_data, sizeof(post_data), "{\"temperature\": %.2f, \"humidity\": %.2f}", temperature, humidity);
    esp_http_client_config_t config = {
        .url = server,
        .method = HTTP_METHOD_POST,
        .timeout_ms = 5000,
    };

    esp_http_client_handle_t client = esp_http_client_init(&config);
    esp_http_client_set_header(client, "Content-Type", "application/json");
    esp_http_client_set_post_field(client, post_data, strlen(post_data));

    esp_err_t err = esp_http_client_perform(client);
    if (err == ESP_OK) {
        ESP_LOGI("HTTP", "POST Status = %d, content_length = %lld",
                 esp_http_client_get_status_code(client),
                 (long long int)esp_http_client_get_content_length(client));
    } else {
        ESP_LOGE("HTTP", "HTTP POST request failed: %s", esp_err_to_name(err));
    }

    esp_http_client_cleanup(client);
}
void app_main(void)
{
    ESP_LOGI("main", "Starting Wi-Fi test...");
    wifi_init_sta();
    dht11_t dht11_sensor;
    dht11_sensor.dht11_pin = CONFIG_DHT11_PIN;

    vTaskDelay(pdMS_TO_TICKS(30000)); // Give 30 seconds to boot
    while (true) {
        
        ESP_LOGI("main", "Running...");

        read_temperature(&dht11_sensor);
        send_temperature_data(dht11_sensor.temperature, dht11_sensor.humidity);
        vTaskDelay(pdMS_TO_TICKS(5*60000)); // send every x*60 seconds
    

    }
}
