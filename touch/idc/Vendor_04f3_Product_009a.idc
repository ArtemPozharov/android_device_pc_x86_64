# Elan I2C touchpad 04f3:009a (ELAN0000, driver elan_i2c), as in the Acer Chromebook Spin 11 R751T (Reef).
# Its raw ABS_MT_PRESSURE is only 5 to 18 on a light tap, under libgestures' default Tap Minimum Pressure
# of 25, so tap to click never fired. Values tested by the reporter of #86 on an Acer Chromebook Spin 11
# R751T: one and two finger taps work and palm rejection (Palm Pressure) is unchanged.
gestureProp.Pressure_Calibration_Slope = 3.0
gestureProp.Pressure_Calibration_Offset = 5.0
gestureProp.Tap_Minimum_Pressure = 15.0
gestureProp.Integrated_Touchpad = 1
