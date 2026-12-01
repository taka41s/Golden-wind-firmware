# Golden Wind

Golden Wind is a hardware and firmware project intended to play the piano section of the *Golden Wind* theme from *JoJo's Bizarre Adventure* through a passive buzzer. It targets the **STM32L476RG** microcontroller and uses the STM32 HAL to control GPIO and timer PWM output.

## Piano passage

[![Watch the piano passage from Giorno's Theme](https://img.youtube.com/vi/goaG8MgpHGU/hqdefault.jpg)](https://www.youtube.com/watch?v=goaG8MgpHGU&t=225s)

[Watch the piano passage on YouTube](https://www.youtube.com/watch?v=goaG8MgpHGU&t=225s) (starts around 3:45).

## Hardware and tools

- An STM32L476RG board, such as the NUCLEO-L476RG
- A passive buzzer connected to the configured PWM output
- An ST-LINK programmer/debugger (built into the NUCLEO-L476RG)
- CMake 3.20 or newer
- An `arm-none-eabi-gcc` toolchain available on `PATH`
- OpenOCD for flashing through ST-LINK

## Build

Run these commands from the project root. The STM32CubeL4 package must be present under `third_party/STM32CubeL4`. If it is missing, download it with its submodules:

```sh
mkdir -p third_party
git clone --recursive --depth 1 https://github.com/STMicroelectronics/STM32CubeL4.git third_party/STM32CubeL4
```

Configure and build the firmware:

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build
```

The output is `build/golden-wind.elf`, an ARM firmware image. It cannot be run as a desktop executable.

## Flash and run on the board

Connect the board's ST-LINK interface to your computer, then program and reset the STM32L476RG:

```sh
openocd -f interface/stlink.cfg -f target/stm32l4x.cfg \
  -c "program build/golden-wind.elf verify reset exit"
```

The board starts the flashed firmware after reset.

## References

- [STM32CubeL4 firmware package](https://github.com/STMicroelectronics/STM32CubeL4)
- [NUCLEO-L476RG board](https://www.st.com/en/evaluation-tools/NUCLEO-l476rg.html)
- [OpenOCD flash programming](https://openocd.org/doc-release/html/Flash-Programming.html)
