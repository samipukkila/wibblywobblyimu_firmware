
# Dependencies
In order to update the dependencies, run the following commands:

```
git subtree pull --prefix firmware/3rdparty/freertos-kernel https://github.com/FreeRTOS/FreeRTOS-Kernel.git V10.6.2 --squash
git subtree pull --prefix firmware/3rdparty/lsm6dsr-driver https://github.com/STMicroelectronics/lsm6dsr-pid.git master --squash
git subtree pull --prefix firmware_unit_tests/3rdparty/googletest https://github.com/google/googletest.git main --squash
git subtree pull --prefix firmware_unit_tests/3rdparty/fff https://github.com/meekrosoft/fff.git master --squash
```
Dependencies used in the project:

| Dependency         | License              | Url                                               |
|--------------------|----------------------|---------------------------------------------------|
| FreeRTOS           | MIT                  | https://github.com/FreeRTOS/FreeRTOS-Kernel       |
| lsm6dsr IMU driver | BSD 3-Clause License | https://github.com/STMicroelectronics/lsm6dsr-pid |

Older FreeRTOS used due to this bug: https://mcuoneclipse.com/2025/03/29/workaround-for-freertos-runtime-counter-issues-in-vs-code/

Dependencies used for testing:

| Dependency                    | License              | Url                                  |
|-------------------------------|----------------------|--------------------------------------|
| googletest                    | BSD-3-Clause license | https://github.com/google/googletest |
| Fake Function Framework (fff) | MIT                  | https://github.com/meekrosoft/fff    |
