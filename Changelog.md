# Changelog.md

## Changes
### 1.x
* sleep(): use rounding for 1024/1000 
* replace && -> & 
* new LowPowerTest example

### 1.1
* exchange _status for _mode in LowPowerClass, mode is CLKCTRL.MCLKSTATUS bit for selected source
* LowPowerClass.status() now returns the current CLKCTRL.MCLKSTATUS bit
* update example/LowPower to something more meaningfull
