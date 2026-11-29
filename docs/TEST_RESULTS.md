# Test Results

**87 passed, 0 failed, 0 skipped** (87 total)

## All tests

<details><summary><b>arena</b>: 25 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.025s |
| `alignment_char_then_double` | passed | 0.023s |
| `alignment_same_different_sizes` | passed | 0.019s |
| `alignment_various` | passed | 0.023s |
| `allocate_mixed_objects` | passed | 0.012s |
| `allocation_larger_than_block` | passed | 0.014s |
| `allocation_one_larger_than_block` | passed | 0.015s |
| `allocation_one_smaller_than_block` | passed | 0.015s |
| `allocation_same_size_as_block` | passed | 0.016s |
| `allocation_straddling_block_boundary` | passed | 0.018s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.014s |
| `consecutive_allocations_no_overlap` | passed | 0.017s |
| `copy_array_changing_source` | passed | 0.015s |
| `copy_array_empty` | passed | 0.014s |
| `copy_array_roundtrips_ints` | passed | 0.015s |
| `copy_array_roundtrips_pointers` | passed | 0.016s |
| `copy_array_roundtrips_structs` | passed | 0.016s |
| `copy_array_text_with_embedded_null` | passed | 0.016s |
| `create_array_empty` | passed | 0.015s |
| `create_array_reads_back_zeroes` | passed | 0.015s |
| `create_default_initializes` | passed | 0.016s |
| `create_fills_aggregate_in_order` | passed | 0.015s |
| `first_allocation_new_block_realigns` | passed | 0.015s |
| `first_pointer_same_after_100k_allocations` | passed | 0.115s |
| `small_objects_1MB` | passed | 0.118s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.014s |
| `division_by_zero` | passed | 0.033s |
| `failing_assert` | passed | 0.017s |
| `failing_check` | passed | 0.016s |
| `hang_blocked` | passed | 1.096s |
| `hang_busy` | passed | 1.100s |
| `invalid_parameter` | passed | 0.023s |
| `no_timeout_flag` | passed | 1.513s |
| `null_dereference` | passed | 0.032s |
| `slow_but_ok` | passed | 1.598s |
| `stack_overflow` | passed | 0.028s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.013s |
| `carriage_return_in_expected` | passed | 0.013s |
| `carriage_return_in_expected_and_actual` | passed | 0.011s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.011s |
| `curly_braces_in_expected_and_actual` | passed | 0.011s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.011s |
| `e_with_diacritic_in_expected` | passed | 0.011s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.011s |
| `empty_expected` | passed | 0.012s |
| `empty_expected_and_actual` | passed | 0.012s |
| `extra_line_in_actual` | passed | 0.011s |
| `extra_line_in_expected` | passed | 0.011s |
| `fail_message_reused_for_match` | passed | 0.011s |
| `fail_message_reused_for_same_check` | passed | 0.012s |
| `final_newline_in_actual` | passed | 0.011s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.010s |
| `final_newline_in_expected` | passed | 0.012s |
| `final_newline_in_expected_and_actual` | passed | 0.015s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.014s |
| `long_line_last_char_mismatch` | passed | 0.015s |
| `middle_carriage_return_in_expected` | passed | 0.015s |
| `null_byte_in_expected_and_actual` | passed | 0.015s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.016s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.128s |
| `one_line_trailing_tab_in_actual` | passed | 0.013s |
| `only_newlines_in_expected_and_actual` | passed | 0.015s |
| `prefilled_message_for_match` | passed | 0.015s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.117s |
| `ten_thousand_lines_matching` | passed | 0.123s |
| `three_lines_second_line_mismatch` | passed | 0.010s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.009s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.009s |
| `three_lines_third_line_mismatch` | passed | 0.011s |
| `trailing_carriage_return_in_expected` | passed | 0.011s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.011s |
| `trailing_space_in_actual` | passed | 0.011s |
| `trailing_space_in_expected_and_actual` | passed | 0.011s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.011s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.013s |
| `two_carriage_returns_in_expected` | passed | 0.018s |
| `two_extra_lines_in_expected` | passed | 0.017s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.020s |
| `two_lines_final_newline_in_actual` | passed | 0.019s |
| `two_lines_first_line_mismatch` | passed | 0.022s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.022s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.028s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.020s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.022s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.018s |
| `two_newlines_in_expected_and_actual` | passed | 0.018s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.023s |

</details>

