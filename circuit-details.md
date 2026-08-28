# Circuit Details - Smart IV Monitoring System

## ESP32 to HX711 Connection

| ESP32 Pin | HX711 Pin | Function |
|---|---|---|
| GPIO 34 | DOUT / DT | Data output |
| GPIO 32 | SCK | Clock |
| 3.3V / suitable supply | VCC | Power |
| GND | GND | Common ground |

## Alert Connections

| ESP32 Pin | Component | Function |
|---|---|---|
| GPIO 25 | Buzzer / alert circuit | Low-level alert |
| GPIO 2 | LED + resistor | Visual status |

## Load Cell to HX711
Connect the load cell to the HX711 according to the labels and color coding supplied with your specific load cell. Common load-cell wire colors are not universal, so verify the datasheet before wiring.

## Important Notes
- All modules must share a common ground.
- GPIO 34 is input-only and is used for HX711 data.
- Use a transistor driver if the selected buzzer or alert device draws more current than an ESP32 GPIO can safely supply.
- Calibrate the load cell before relying on displayed values.

## Medical Safety
This circuit is for a demonstration or educational prototype only. It is not suitable for direct clinical use without appropriate medical-device engineering, validation, electrical safety testing, regulatory approval, and clinical risk controls.
