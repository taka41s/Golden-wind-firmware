cmake_minimum_required(VERSION 3.20)

project(golden-wind LANGUAGES C ASM)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Generic")
    message(FATAL_ERROR "Configure com -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake em uma pasta de build nova")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(stm32cubel4
    GIT_REPOSITORY https://github.com/STMicroelectronics/STM32CubeL4.git
    GIT_TAG v1.18.0
    GIT_SHALLOW TRUE
    GIT_SUBMODULES
        Drivers/STM32L4xx_HAL_Driver
        Drivers/CMSIS/Device/ST/STM32L4xx
)
FetchContent_MakeAvailable(stm32cubel4)

set(STM32CUBE_L4 "${stm32cubel4_SOURCE_DIR}")
set(HAL "${STM32CUBE_L4}/Drivers/STM32L4xx_HAL_Driver")
set(CMSIS "${STM32CUBE_L4}/Drivers/CMSIS")
set(LINKER_SCRIPT "${STM32CUBE_L4}/Projects/NUCLEO-L476RG/Examples/GPIO/GPIO_IOToggle/STM32CubeIDE/STM32L476RGTX_FLASH.ld")

add_executable(golden-wind
    main.c
    driver/timer.c
    driver/buzzer.c
    "${CMSIS}/Device/ST/STM32L4xx/Source/Templates/system_stm32l4xx.c"
    "${CMSIS}/Device/ST/STM32L4xx/Source/Templates/gcc/startup_stm32l476xx.s"
    "${HAL}/Src/stm32l4xx_hal.c"
    "${HAL}/Src/stm32l4xx_hal_cortex.c"
    "${HAL}/Src/stm32l4xx_hal_gpio.c"
    "${HAL}/Src/stm32l4xx_hal_dma.c"
    "${HAL}/Src/stm32l4xx_hal_dma_ex.c"
    "${HAL}/Src/stm32l4xx_hal_tim.c"
    "${HAL}/Src/stm32l4xx_hal_tim_ex.c"
)

set_target_properties(golden-wind PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    SUFFIX ".elf"
)

target_include_directories(golden-wind PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${HAL}/Inc"
    "${CMSIS}/Include"
    "${CMSIS}/Device/ST/STM32L4xx/Include"
)

target_compile_definitions(golden-wind PRIVATE STM32L476xx USE_HAL_DRIVER)

target_compile_options(golden-wind PRIVATE
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
    -ffunction-sections -fdata-sections -Wall -Wextra
)

target_link_options(golden-wind PRIVATE
    -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
    "-T${LINKER_SCRIPT}" -Wl,--gc-sections
    --specs=nano.specs --specs=nosys.specs
)
