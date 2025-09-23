#include "calculator.h"
#include "add.h"

uint32_t calculate_sum_of_three(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t sum_ab = example_add(a, b);
    return example_add(sum_ab, c);
}

uint32_t calculate_double_sum(uint32_t a, uint32_t b)
{
    uint32_t sum = example_add(a, b);
    return example_add(sum, sum);
}