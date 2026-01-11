#include "battery.h"

static const char *TAG = "BATTERY";

adc_oneshot_unit_handle_t adc1_handle;

void battery_init()
{
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };

    esp_err_t ret = adc_oneshot_new_unit(&init_config1, &adc1_handle);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Não foi possivel configurar a unidade do ADC: %s", esp_err_to_name(ret));
        return;
    }

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12,
    };

    ret = adc_oneshot_config_channel(adc1_handle, BATTERY_CHANNEL, &config);

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Não foi possivel configurar o canal do ADC: %s", esp_err_to_name(ret));
        return;
    }
}

float get_v_adc(int read) {
    static const int16_t resolution = 4096;
    static const float v_ref = 3.3;

    return ((float)read * v_ref) / (float)resolution;
}

float get_v_bat(float v_adc) {
    static const float r1 = 100000.f;
    static const float r2 = 100000.f;

    return v_adc * ((r1 + r2)/r2);
}

esp_err_t get_percentage(float v_bat, float* level) {
    static const float v_min = 3.2;
    static const float v_max = 4.2;

    *level = 100 * ((v_bat - v_min)/(v_max - v_min));

    return ESP_OK;
}

esp_err_t battery_read_percentage(float *level)
{    
    int raw, ret;

    ret = adc_oneshot_read(adc1_handle, BATTERY_CHANNEL, &raw);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Não foi possivel ler o ADC: %s", esp_err_to_name(ret));
        return ret;
    }
    ESP_LOGI(TAG, "MEDIÇÃO DO ADC: %d", raw);

    return get_percentage(get_v_bat(get_v_adc(raw)), level);
}