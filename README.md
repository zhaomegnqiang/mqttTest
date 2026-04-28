# Native MQTT C++ pub/sub example

This example uses the native MQTT C library `libmosquitto` from C++.

## Install dependencies

Ubuntu or Debian:

```bash
sudo apt update
sudo apt install -y cmake g++ pkg-config libmosquitto-dev mosquitto
```

## Build

```bash
cmake -S . -B build
cmake --build build
```

If you prefer direct compilation without CMake:

```bash
g++ -std=c++17 -O2 -o mqtt_sub src/mqtt_sub.cpp -lmosquitto -lpthread
g++ -std=c++17 -O2 -o mqtt_pub src/mqtt_pub.cpp -lmosquitto
```

If either build method reports `mosquitto.h` or `-lmosquitto` not found, install:

```bash
sudo apt install -y libmosquitto-dev
```

## Run subscriber

```bash
./build/mqtt_sub 127.0.0.1 1883 demo/native/topic
```

## Run publisher

```bash
./build/mqtt_pub 127.0.0.1 1883 demo/native/topic "hello mqtt" 1 0
```

Arguments:

- `host`
- `port`
- `topic`
- `payload` for publisher only
- `qos` for publisher only, default `1`
- `retain` for publisher only, `0` or `1`

If you do not have a local broker running, start one with:

```bash
#产看版本号
mosquitto -v
#启动和停止broker服务
sudo systemctl start mosquitto
sudo systemctl stop mosquitto
sudo systemctl restart mosquitto
sudo systemctl status mosquitto
```