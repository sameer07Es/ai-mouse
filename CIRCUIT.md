# Circuit Diagram - AI Air Mouse

## Component List

1. **ESP32-C3 Development Board**
   - Main microcontroller
   - Built-in Bluetooth Low Energy

2. **MPU6050 (GY-521 Module)**
   - 6-axis gyroscope and accelerometer
   - I2C interface
   - 3.3V/5V compatible

3. **ADXL335 Module**
   - 3-axis analog accelerometer
   - Analog output
   - 3.3V supply

4. **Power Supply**
   - 3.7V LiPo battery with charging circuit, OR
   - USB power (5V)

5. **Optional Components**
   - Power switch
   - Status LED
   - Voltage regulator (if using battery)

## Wiring Connections

### ESP32-C3 to MPU6050
```
ESP32-C3        MPU6050
--------        -------
GPIO 8    -->   SDA
GPIO 9    -->   SCL
3.3V      -->   VCC
GND       -->   GND
```

### ESP32-C3 to ADXL335
```
ESP32-C3        ADXL335
--------        -------
A0 (GPIO0) -->  X-OUT
A1 (GPIO1) -->  Y-OUT
A2 (GPIO2) -->  Z-OUT
3.3V       -->  VCC
GND        -->  GND
```

### Power Connections
```
Battery/USB     ESP32-C3
-----------     --------
+5V/3.7V   -->  VIN or 5V
GND        -->  GND
```

## Circuit Diagram (ASCII Art)

```
                    +----------------+
                    |   ESP32-C3     |
                    |                |
    MPU6050         |  GPIO8 (SDA)   |
   +-------+        |  GPIO9 (SCL)   |
   | VCC   |--------|  3.3V          |
   | GND   |--------|  GND           |
   | SCL   |--------|                |
   | SDA   |--------|                |
   | INT   |        |                |
   +-------+        |  GPIO0 (A0)    |
                    |  GPIO1 (A1)    |
    ADXL335         |  GPIO2 (A2)    |
   +-------+        |                |
   | VCC   |--------|  3.3V          |
   | GND   |--------|  GND           |
   | X-OUT |--------|                |
   | Y-OUT |--------|                |
   | Z-OUT |--------|                |
   +-------+        +----------------+
                            |
                            | USB or Battery
                            v
```

## Important Notes

1. **Power Supply**
   - Both sensors work with 3.3V
   - MPU6050 can also work with 5V, but 3.3V is recommended
   - ADXL335 must use 3.3V

2. **I2C Pull-up Resistors**
   - MPU6050 modules usually have built-in pull-ups
   - If not, add 4.7kΩ resistors between SDA/SCL and 3.3V

3. **ADXL335 Capacitors**
   - Module should have filtering capacitors
   - If building from scratch, add 0.1µF capacitors on each output

4. **ESP32-C3 Analog Pins**
   - GPIO0, GPIO1, GPIO2 can be used as analog inputs
   - Set ADC resolution to 12-bit in code

5. **Ground Connection**
   - Ensure all components share common ground
   - Use short, thick wires for GND connections

## PCB Layout Tips

If designing a custom PCB:

1. **Component Placement**
   - Place sensors away from power components
   - Mount MPU6050 and ADXL335 close together
   - Orient sensors in same direction

2. **Trace Routing**
   - Keep I2C traces short and parallel
   - Separate analog and digital grounds initially, connect at one point
   - Use ground plane for noise reduction

3. **Mechanical**
   - Consider mounting holes for sensors
   - Align sensor axes with device orientation
   - Leave space for battery

## Enclosure Suggestions

1. **3D Printed Case**
   - Design with sensor access
   - Include battery compartment
   - Add ventilation holes

2. **Mounting**
   - Secure sensors to prevent vibration
   - Align with natural hand position
   - Consider wrist strap attachment

3. **Size**
   - Keep compact for comfort
   - Balance between size and battery capacity
   - Consider ergonomics for hand grip
