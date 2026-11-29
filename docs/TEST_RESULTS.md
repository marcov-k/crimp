# Test Results

**91 passed, 0 failed, 0 skipped** (91 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.015s |
| `alignment_char_then_double` | passed | 0.015s |
| `alignment_same_different_sizes` | passed | 0.014s |
| `alignment_various` | passed | 0.016s |
| `allocate_mixed_objects` | passed | 0.011s |
| `allocation_larger_than_block` | passed | 0.012s |
| `allocation_one_larger_than_block` | passed | 0.012s |
| `allocation_one_smaller_than_block` | passed | 0.012s |
| `allocation_same_size_as_block` | passed | 0.012s |
| `allocation_straddling_block_boundary` | passed | 0.013s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.013s |
| `consecutive_allocations_no_overlap` | passed | 0.013s |
| `copy_array_changing_source` | passed | 0.011s |
| `copy_array_empty` | passed | 0.010s |
| `copy_array_roundtrips_ints` | passed | 0.011s |
| `copy_array_roundtrips_pointers` | passed | 0.011s |
| `copy_array_roundtrips_structs` | passed | 0.011s |
| `copy_array_text_with_embedded_null` | passed | 0.011s |
| `create_4kB_struct` | passed | 0.012s |
| `create_array_empty` | passed | 0.012s |
| `create_array_reads_back_zeroes` | passed | 0.011s |
| `create_default_initializes` | passed | 0.013s |
| `create_fills_aggregate_in_order` | passed | 0.013s |
| `create_no_default_initializers_zeroes` | passed | 0.011s |
| `first_allocation_new_block_realigns` | passed | 0.013s |
| `first_pointer_same_after_100k_allocations` | passed | 0.111s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.110s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.009s |
| `small_objects_1MB` | passed | 0.127s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.011s |
| `division_by_zero` | passed | 0.027s |
| `failing_assert` | passed | 0.011s |
| `failing_check` | passed | 0.011s |
| `hang_blocked` | passed | 1.076s |
| `hang_busy` | passed | 1.073s |
| `invalid_parameter` | passed | 0.011s |
| `no_timeout_flag` | passed | 1.512s |
| `null_dereference` | passed | 0.026s |
| `slow_but_ok` | passed | 1.557s |
| `stack_overflow` | passed | 0.028s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.007s |
| `carriage_return_in_expected` | passed | 0.007s |
| `carriage_return_in_expected_and_actual` | passed | 0.007s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.007s |
| `curly_braces_in_expected_and_actual` | passed | 0.007s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.007s |
| `e_with_diacritic_in_expected` | passed | 0.007s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.007s |
| `empty_expected` | passed | 0.007s |
| `empty_expected_and_actual` | passed | 0.007s |
| `extra_line_in_actual` | passed | 0.007s |
| `extra_line_in_expected` | passed | 0.007s |
| `fail_message_reused_for_match` | passed | 0.010s |
| `fail_message_reused_for_same_check` | passed | 0.012s |
| `final_newline_in_actual` | passed | 0.010s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.010s |
| `final_newline_in_expected` | passed | 0.009s |
| `final_newline_in_expected_and_actual` | passed | 0.012s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.011s |
| `long_line_last_char_mismatch` | passed | 0.011s |
| `middle_carriage_return_in_expected` | passed | 0.011s |
| `null_byte_in_expected_and_actual` | passed | 0.011s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.014s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.112s |
| `one_line_trailing_tab_in_actual` | passed | 0.012s |
| `only_newlines_in_expected_and_actual` | passed | 0.011s |
| `prefilled_message_for_match` | passed | 0.010s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.114s |
| `ten_thousand_lines_matching` | passed | 0.111s |
| `three_lines_second_line_mismatch` | passed | 0.009s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.008s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.010s |
| `three_lines_third_line_mismatch` | passed | 0.009s |
| `trailing_carriage_return_in_expected` | passed | 0.008s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.007s |
| `trailing_space_in_actual` | passed | 0.007s |
| `trailing_space_in_expected_and_actual` | passed | 0.007s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.007s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.007s |
| `two_carriage_returns_in_expected` | passed | 0.008s |
| `two_extra_lines_in_expected` | passed | 0.008s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.008s |
| `two_lines_final_newline_in_actual` | passed | 0.013s |
| `two_lines_first_line_mismatch` | passed | 0.010s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.011s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.012s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.012s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.011s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.011s |
| `two_newlines_in_expected_and_actual` | passed | 0.012s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.011s |

</details>

