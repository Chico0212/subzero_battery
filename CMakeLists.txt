idf_component_register(
    SRCS src/battery.c
    INCLUDE_DIRS inc
    REQUIRES hal esp_adc driver
)
