
# Dependencies
In order to update the dependencies, run the following commands:

```
git subtree pull --prefix firmware_unit_tests/3rdparty/googletest https://github.com/google/googletest.git main --squash
git subtree pull --prefix firmware_unit_tests/3rdparty/fff https://github.com/meekrosoft/fff.git master --squash
```

Dependencies used for testing:

| Dependency                    | License              | Url                                  |
|-------------------------------|----------------------|--------------------------------------|
| googletest                    | BSD-3-Clause license | https://github.com/google/googletest |
| Fake Function Framework (fff) | MIT                  | https://github.com/meekrosoft/fff    |
