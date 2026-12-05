# Test Results

**192 passed, 0 failed, 0 skipped** (192 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.029s |
| `alignment_char_then_double` | passed | 0.016s |
| `alignment_same_different_sizes` | passed | 0.026s |
| `alignment_various` | passed | 0.020s |
| `allocate_mixed_objects` | passed | 0.013s |
| `allocation_larger_than_block` | passed | 0.018s |
| `allocation_one_larger_than_block` | passed | 0.015s |
| `allocation_one_smaller_than_block` | passed | 0.011s |
| `allocation_same_size_as_block` | passed | 0.013s |
| `allocation_straddling_block_boundary` | passed | 0.012s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.012s |
| `consecutive_allocations_no_overlap` | passed | 0.012s |
| `copy_array_changing_source` | passed | 0.011s |
| `copy_array_empty` | passed | 0.010s |
| `copy_array_roundtrips_ints` | passed | 0.010s |
| `copy_array_roundtrips_pointers` | passed | 0.014s |
| `copy_array_roundtrips_structs` | passed | 0.019s |
| `copy_array_text_with_embedded_null` | passed | 0.019s |
| `create_4kB_struct` | passed | 0.019s |
| `create_array_empty` | passed | 0.015s |
| `create_array_reads_back_zeroes` | passed | 0.012s |
| `create_default_initializes` | passed | 0.011s |
| `create_fills_aggregate_in_order` | passed | 0.011s |
| `create_no_default_initializers_zeroes` | passed | 0.011s |
| `first_allocation_new_block_realigns` | passed | 0.011s |
| `first_pointer_same_after_100k_allocations` | passed | 0.011s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.111s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.009s |
| `small_objects_1MB` | passed | 0.109s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.117s |
| `hello` | passed | 0.115s |
| `negate` | passed | 0.109s |
| `subtract` | passed | 0.120s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.108s |
| `hello` | passed | 0.109s |
| `negate` | passed | 0.109s |
| `subtract` | passed | 0.109s |

</details>

<details><summary><b>lexer</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.109s |
| `hello` | passed | 0.123s |
| `negate` | passed | 0.111s |
| `subtract` | passed | 0.113s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.007s |
| `differing_prefix` | passed | 0.006s |
| `differing_suffix` | passed | 0.007s |
| `intern_1k_times_returns_same_pointer` | passed | 0.111s |
| `intern_by_span_equals_intern_by_string` | passed | 0.006s |
| `intern_by_span_equals_string` | passed | 0.006s |
| `intern_dangling_key` | passed | 0.006s |
| `intern_dangling_key_40` | passed | 0.006s |
| `intern_embedded_null` | passed | 0.006s |
| `intern_empty` | passed | 0.006s |
| `intern_empty_then_nonempty` | passed | 0.006s |
| `intern_length_1` | passed | 0.006s |
| `intern_length_10k` | passed | 0.108s |
| `intern_length_15` | passed | 0.007s |
| `intern_length_16` | passed | 0.007s |
| `intern_length_17` | passed | 0.008s |
| `intern_length_40` | passed | 0.008s |
| `rehash_pointer_remains_valid` | passed | 0.118s |
| `rehash_recheck_ids` | passed | 0.119s |
| `returned_view_valid_after_names_destroyed` | passed | 0.010s |
| `two_entries_different_text` | passed | 0.007s |
| `two_entries_same_text` | passed | 0.006s |
| `two_names_on_one_arena` | passed | 0.006s |
| `zero_width_span_equals_empty_string` | passed | 0.006s |

</details>

<details><summary><b>parser</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.108s |
| `hello` | passed | 0.108s |
| `negate` | passed | 0.112s |
| `subtract` | passed | 0.125s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.010s |
| `can_check_before_stages_run_false` | passed | 0.007s |
| `can_check_before_stages_run_true` | passed | 0.012s |
| `can_emit_before_stages_run` | passed | 0.015s |
| `check_without_earlier_calls` | passed | 0.010s |
| `checker_error` | passed | 0.008s |
| `checker_twice_same_diagnostic_count` | passed | 0.010s |
| `custom_display_name` | passed | 0.012s |
| `default_display_name` | passed | 0.013s |
| `destroyed_after_full_run` | passed | 0.014s |
| `display_name_with_non_ascii` | passed | 0.013s |
| `display_name_with_path_separator` | passed | 0.015s |
| `empty_source` | passed | 0.014s |
| `get_il_before_stage_requested` | passed | 0.013s |
| `get_il_when_refused` | passed | 0.010s |
| `il_twice_data_pointer` | passed | 0.009s |
| `il_without_earlier_calls` | passed | 0.010s |
| `large_source_1MB` | passed | 0.213s |
| `lexer_error` | passed | 0.009s |
| `lexer_error_in_valid_program` | passed | 0.013s |
| `parser_error` | passed | 0.012s |
| `program_twice_same_pointer` | passed | 0.012s |
| `program_without_earlier_calls` | passed | 0.010s |
| `refused_check_called_twice` | passed | 0.010s |
| `refused_emit_called_twice` | passed | 0.011s |
| `source_containing_null_byte` | passed | 0.009s |
| `source_with_bom` | passed | 0.012s |
| `symbol_dump_before_stage_requested` | passed | 0.010s |
| `symbol_dump_with_parser_error` | passed | 0.009s |
| `token_dump_before_stage_requested` | passed | 0.009s |
| `token_dump_twice_same_string` | passed | 0.009s |
| `tokens_twice_same_address` | passed | 0.009s |
| `two_pipelines_different_sources` | passed | 0.010s |
| `two_pipelines_same_source` | passed | 0.010s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.010s |
| `division_by_zero` | passed | 0.021s |
| `failing_assert` | passed | 0.009s |
| `failing_check` | passed | 0.010s |
| `hang_blocked` | passed | 1.054s |
| `hang_busy` | passed | 1.045s |
| `invalid_parameter` | passed | 0.009s |
| `no_timeout_flag` | passed | 1.509s |
| `null_dereference` | passed | 0.022s |
| `slow_but_ok` | passed | 1.558s |
| `stack_overflow` | passed | 0.020s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.009s |
| `carriage_return_in_expected` | passed | 0.010s |
| `carriage_return_in_expected_and_actual` | passed | 0.009s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.009s |
| `curly_braces_in_expected_and_actual` | passed | 0.009s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.009s |
| `e_with_diacritic_in_expected` | passed | 0.009s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.009s |
| `empty_expected` | passed | 0.009s |
| `empty_expected_and_actual` | passed | 0.009s |
| `extra_line_in_actual` | passed | 0.009s |
| `extra_line_in_expected` | passed | 0.009s |
| `fail_message_reused_for_match` | passed | 0.009s |
| `fail_message_reused_for_same_check` | passed | 0.009s |
| `final_newline_in_actual` | passed | 0.009s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.009s |
| `final_newline_in_expected` | passed | 0.009s |
| `final_newline_in_expected_and_actual` | passed | 0.009s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.009s |
| `long_line_last_char_mismatch` | passed | 0.009s |
| `middle_carriage_return_in_expected` | passed | 0.009s |
| `null_byte_in_expected_and_actual` | passed | 0.010s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.010s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.112s |
| `one_line_trailing_tab_in_actual` | passed | 0.009s |
| `only_newlines_in_expected_and_actual` | passed | 0.008s |
| `prefilled_message_for_match` | passed | 0.009s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.111s |
| `ten_thousand_lines_matching` | passed | 0.129s |
| `three_lines_second_line_mismatch` | passed | 0.008s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.007s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.007s |
| `three_lines_third_line_mismatch` | passed | 0.009s |
| `trailing_carriage_return_in_expected` | passed | 0.009s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.008s |
| `trailing_space_in_actual` | passed | 0.009s |
| `trailing_space_in_expected_and_actual` | passed | 0.011s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.010s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.010s |
| `two_carriage_returns_in_expected` | passed | 0.009s |
| `two_extra_lines_in_expected` | passed | 0.018s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.019s |
| `two_lines_final_newline_in_actual` | passed | 0.012s |
| `two_lines_first_line_mismatch` | passed | 0.016s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.015s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.015s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.016s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.012s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.011s |
| `two_newlines_in_expected_and_actual` | passed | 0.012s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.012s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.012s |
| `error_and_string_compatible` | passed | 0.011s |
| `error_and_void_compatible` | passed | 0.010s |
| `error_compatible_with_error` | passed | 0.009s |
| `error_is_error` | passed | 0.010s |
| `error_kind_matches_name` | passed | 0.011s |
| `error_properties` | passed | 0.011s |
| `error_singleton_identity` | passed | 0.010s |
| `int_and_string_incompatible` | passed | 0.009s |
| `int_and_void_incompatible` | passed | 0.009s |
| `int_compatible_with_int` | passed | 0.010s |
| `int_is_not_error` | passed | 0.010s |
| `int_kind_matches_name` | passed | 0.010s |
| `int_properties` | passed | 0.010s |
| `int_singleton_identity` | passed | 0.009s |
| `string_and_void_incompatible` | passed | 0.009s |
| `string_compatible_with_string` | passed | 0.009s |
| `string_is_not_error` | passed | 0.009s |
| `string_kind_matches_name` | passed | 0.009s |
| `string_properties` | passed | 0.010s |
| `string_singleton_identity` | passed | 0.010s |
| `type_pointers_all_unique` | passed | 0.010s |
| `void_compatible_with_void` | passed | 0.009s |
| `void_is_not_error` | passed | 0.008s |
| `void_kind_matches_name` | passed | 0.010s |
| `void_properties` | passed | 0.012s |
| `void_singleton_identity` | passed | 0.008s |

</details>

