# FFF (Fake Function Framework) Example

This directory demonstrates how to use the FFF (Fake Function Framework) to create unit tests where modules are replaced with fakes for testing purposes.

## Example Files

### 1. `add_fake_tests.cpp`
This file shows how to create a fake version of the `example_add` function from `add.c`:
- Uses `FAKE_VALUE_FUNC` macro to create a fake function
- Demonstrates setting return values and checking call parameters
- Shows how to use return value sequences for multiple calls
- Verifies call history (arguments passed to each call)

### 2. `calculator_with_fake_add_tests.cpp`  
This file demonstrates testing a module (`calculator.c`) that depends on another module (`add.c`) by replacing the dependency with a fake:
- Tests the calculator module without needing the real add implementation
- Controls the behavior of the dependency through the fake
- Verifies how the calculator interacts with its dependency
- Tests error propagation scenarios

### 3. Supporting files:
- `calculator.h` / `calculator.c` - Example module that depends on `add.c`
- Updated `CMakeLists.txt` - Shows how to build tests with FFF fakes

## Key Concepts Demonstrated

### Fake Function Creation
```cpp
// Create a fake for a function that returns uint32_t and takes two uint32_t parameters
FAKE_VALUE_FUNC(uint32_t, example_add, uint32_t, uint32_t);
```

### Setting Return Values
```cpp
// Single return value
example_add_fake.return_val = 42u;

// Sequence of return values
uint32_t return_values[] = {100u, 200u, 300u};
SET_RETURN_SEQ(example_add, return_values, 3);
```

### Verifying Function Calls
```cpp
// Check number of calls
EXPECT_EQ(2u, example_add_fake.call_count);

// Check arguments for specific call
EXPECT_EQ(10u, example_add_fake.arg0_history[0]);  // First argument of first call
EXPECT_EQ(5u, example_add_fake.arg1_history[0]);   // Second argument of first call
```

### Test Setup/Teardown
```cpp
void SetUp()
{
    RESET_FAKE(example_add);  // Reset fake state
    FFF_RESET_HISTORY();      // Reset global call history
}
```

## Benefits of Using FFF Fakes

1. **Isolation**: Test modules in isolation without their dependencies
2. **Control**: Control the behavior of dependencies (return values, side effects)
3. **Verification**: Verify how your module interacts with dependencies
4. **Speed**: Avoid expensive operations in dependencies during testing
5. **Error Testing**: Easily simulate error conditions in dependencies

## Build and Run

The tests are automatically included in the main CMake build:

```bash
cd firmware_unit_tests/build
cmake ..
make
ctest
```

This example shows both:
- Direct faking of a module (`add_fake_tests.cpp`)
- Dependency injection testing (`calculator_with_fake_add_tests.cpp`)

Both patterns are valuable for different testing scenarios.