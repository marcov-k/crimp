# Test Results

**246 passed, 1 failed, 0 skipped** (247 total)

## Failures

### `source_map/file_ids_and_data`

```

```

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.018s |
| `alignment_char_then_double` | passed | 0.015s |
| `alignment_same_different_sizes` | passed | 0.016s |
| `alignment_various` | passed | 0.014s |
| `allocate_mixed_objects` | passed | 0.009s |
| `allocation_larger_than_block` | passed | 0.009s |
| `allocation_one_larger_than_block` | passed | 0.010s |
| `allocation_one_smaller_than_block` | passed | 0.011s |
| `allocation_same_size_as_block` | passed | 0.010s |
| `allocation_straddling_block_boundary` | passed | 0.117s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.008s |
| `consecutive_allocations_no_overlap` | passed | 0.009s |
| `copy_array_changing_source` | passed | 0.009s |
| `copy_array_empty` | passed | 0.008s |
| `copy_array_roundtrips_ints` | passed | 0.008s |
| `copy_array_roundtrips_pointers` | passed | 0.008s |
| `copy_array_roundtrips_structs` | passed | 0.008s |
| `copy_array_text_with_embedded_null` | passed | 0.008s |
| `create_4kB_struct` | passed | 0.008s |
| `create_array_empty` | passed | 0.008s |
| `create_array_reads_back_zeroes` | passed | 0.008s |
| `create_default_initializes` | passed | 0.008s |
| `create_fills_aggregate_in_order` | passed | 0.008s |
| `create_no_default_initializers_zeroes` | passed | 0.008s |
| `first_allocation_new_block_realigns` | passed | 0.008s |
| `first_pointer_same_after_100k_allocations` | passed | 0.011s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.110s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.008s |
| `small_objects_1MB` | passed | 0.108s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.118s |
| `hello` | passed | 0.109s |
| `negate` | passed | 0.113s |
| `subtract` | passed | 0.123s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.109s |
| `hello` | passed | 0.110s |
| `negate` | passed | 0.109s |
| `subtract` | passed | 0.111s |

</details>

<details><summary><b>lexer</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.108s |
| `hello` | passed | 0.124s |
| `negate` | passed | 0.110s |
| `subtract` | passed | 0.111s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.007s |
| `differing_prefix` | passed | 0.007s |
| `differing_suffix` | passed | 0.007s |
| `intern_1k_times_returns_same_pointer` | passed | 0.117s |
| `intern_by_span_equals_intern_by_string` | passed | 0.007s |
| `intern_by_span_equals_string` | passed | 0.006s |
| `intern_dangling_key` | passed | 0.006s |
| `intern_dangling_key_40` | passed | 0.006s |
| `intern_embedded_null` | passed | 0.008s |
| `intern_empty` | passed | 0.007s |
| `intern_empty_then_nonempty` | passed | 0.008s |
| `intern_length_1` | passed | 0.008s |
| `intern_length_10k` | passed | 0.109s |
| `intern_length_15` | passed | 0.008s |
| `intern_length_16` | passed | 0.008s |
| `intern_length_17` | passed | 0.007s |
| `intern_length_40` | passed | 0.007s |
| `rehash_pointer_remains_valid` | passed | 0.108s |
| `rehash_recheck_ids` | passed | 0.108s |
| `returned_view_valid_after_names_destroyed` | passed | 0.007s |
| `two_entries_different_text` | passed | 0.006s |
| `two_entries_same_text` | passed | 0.006s |
| `two_names_on_one_arena` | passed | 0.006s |
| `zero_width_span_equals_empty_string` | passed | 0.006s |

</details>

<details><summary><b>parser</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.122s |
| `hello` | passed | 0.112s |
| `negate` | passed | 0.111s |
| `subtract` | passed | 0.109s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.111s |
| `can_check_before_stages_run_false` | passed | 0.008s |
| `can_check_before_stages_run_true` | passed | 0.011s |
| `can_emit_before_stages_run` | passed | 0.009s |
| `check_without_earlier_calls` | passed | 0.009s |
| `checker_error` | passed | 0.009s |
| `checker_twice_same_diagnostic_count` | passed | 0.009s |
| `custom_display_name` | passed | 0.009s |
| `default_display_name` | passed | 0.009s |
| `destroyed_after_full_run` | passed | 0.008s |
| `display_name_with_non_ascii` | passed | 0.008s |
| `display_name_with_path_separator` | passed | 0.008s |
| `empty_source` | passed | 0.008s |
| `get_il_before_stage_requested` | passed | 0.008s |
| `get_il_when_refused` | passed | 0.009s |
| `il_twice_data_pointer` | passed | 0.008s |
| `il_without_earlier_calls` | passed | 0.008s |
| `large_source_1MB` | passed | 0.225s |
| `lexer_error` | passed | 0.008s |
| `lexer_error_in_valid_program` | passed | 0.008s |
| `parser_error` | passed | 0.008s |
| `program_twice_same_pointer` | passed | 0.009s |
| `program_without_earlier_calls` | passed | 0.009s |
| `refused_check_called_twice` | passed | 0.010s |
| `refused_emit_called_twice` | passed | 0.009s |
| `source_containing_null_byte` | passed | 0.010s |
| `source_with_bom` | passed | 0.010s |
| `symbol_dump_before_stage_requested` | passed | 0.010s |
| `symbol_dump_with_parser_error` | passed | 0.010s |
| `token_dump_before_stage_requested` | passed | 0.010s |
| `token_dump_twice_same_string` | passed | 0.010s |
| `tokens_twice_same_address` | passed | 0.009s |
| `two_pipelines_different_sources` | passed | 0.009s |
| `two_pipelines_same_source` | passed | 0.010s |

</details>

<details><summary><b>scopes</b>: 19 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `declare_then_lookup` | passed | 0.009s |
| `first_declare_returns_null` | passed | 0.009s |
| `guard_pops_on_early_return` | passed | 0.009s |
| `guard_pushes_and_pops` | passed | 0.009s |
| `inner_declaration_shadows_outer` | passed | 0.009s |
| `lookup_after_all_popped_returns_null` | passed | 0.010s |
| `lookup_finds_name_five_levels_up` | passed | 0.009s |
| `lookup_finds_name_ten_levels_up` | passed | 0.009s |
| `lookup_finds_name_three_levels_up` | passed | 0.009s |
| `lookup_with_empty_stack` | passed | 0.009s |
| `never_declared_lookup` | passed | 0.009s |
| `one_thousand_nested_scopes` | passed | 0.115s |
| `returned_symbol_is_exact` | passed | 0.009s |
| `same_name_in_different_scopes` | passed | 0.009s |
| `second_declaration_returns_first_symbol` | passed | 0.009s |
| `second_scope_does_not_see_first_scope_names` | passed | 0.008s |
| `shadowing_resolves_to_innermost` | passed | 0.008s |
| `sibling_scopes_leave_depth_unchanged` | passed | 0.110s |
| `ten_thousand_names_in_one_scope` | passed | 0.116s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.009s |
| `division_by_zero` | passed | 0.023s |
| `failing_assert` | passed | 0.010s |
| `failing_check` | passed | 0.010s |
| `hang_blocked` | passed | 1.073s |
| `hang_busy` | passed | 1.075s |
| `invalid_parameter` | passed | 0.010s |
| `no_timeout_flag` | passed | 1.510s |
| `null_dereference` | passed | 0.022s |
| `slow_but_ok` | passed | 1.513s |
| `stack_overflow` | passed | 0.018s |

</details>

<details open><summary><b>source_map</b>: 35 passed, 1 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `bom_in_middle` | passed | 0.008s |
| `carriage_return_belongs_to_previous_line` | passed | 0.008s |
| `carriage_return_line_starts` | passed | 0.008s |
| `column_after_three_byte_char` | passed | 0.009s |
| `column_after_two_byte_char` | passed | 0.009s |
| `each_line_comes_back_without_terminator` | passed | 0.010s |
| `empty_file_has_one_line` | passed | 0.010s |
| `empty_file_preserved` | passed | 0.010s |
| `empty_line_returns_empty_view` | passed | 0.010s |
| `file_ids_and_data` | FAILED | 0.010s |
| `file_with_non_ascii_preserved` | passed | 0.010s |
| `last_line_without_newline_returned_in_full` | passed | 0.009s |
| `leading_bom_stripped` | passed | 0.010s |
| `line_containing_null_returned_with_full_length` | passed | 0.010s |
| `line_with_only_spaces_keeps_spaces` | passed | 0.010s |
| `locate_at_end_of_line` | passed | 0.011s |
| `locate_at_line_start` | passed | 0.010s |
| `locate_at_newline` | passed | 0.010s |
| `locate_one_byte_into_line` | passed | 0.010s |
| `locate_only_newlines` | passed | 0.011s |
| `locate_size_with_newline` | passed | 0.011s |
| `locate_size_without_newline` | passed | 0.010s |
| `lone_carriage_return_is_not_line_break` | passed | 0.009s |
| `middle_carriage_return_kept` | passed | 0.010s |
| `one_hundred_thousand_char_line` | passed | 0.115s |
| `only_bom_becomes_empty` | passed | 0.010s |
| `partial_bom_not_stripped` | passed | 0.010s |
| `path_and_text_unchanged` | passed | 0.010s |
| `path_with_non_ascii_preserved` | passed | 0.009s |
| `path_with_separators_preserved` | passed | 0.010s |
| `single_line_with_no_newline` | passed | 0.010s |
| `tab_is_one_column` | passed | 0.009s |
| `ten_thousand_lines_line_starts` | passed | 0.121s |
| `trailing_carriage_return_trimmed` | passed | 0.010s |
| `two_boms_at_start` | passed | 0.009s |
| `view_remains_valid_after_adding_files` | passed | 0.008s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.008s |
| `carriage_return_in_expected` | passed | 0.008s |
| `carriage_return_in_expected_and_actual` | passed | 0.008s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.007s |
| `curly_braces_in_expected_and_actual` | passed | 0.007s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.007s |
| `e_with_diacritic_in_expected` | passed | 0.007s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.007s |
| `empty_expected` | passed | 0.008s |
| `empty_expected_and_actual` | passed | 0.008s |
| `extra_line_in_actual` | passed | 0.007s |
| `extra_line_in_expected` | passed | 0.007s |
| `fail_message_reused_for_match` | passed | 0.007s |
| `fail_message_reused_for_same_check` | passed | 0.007s |
| `final_newline_in_actual` | passed | 0.007s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.007s |
| `final_newline_in_expected` | passed | 0.007s |
| `final_newline_in_expected_and_actual` | passed | 0.008s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.008s |
| `long_line_last_char_mismatch` | passed | 0.008s |
| `middle_carriage_return_in_expected` | passed | 0.008s |
| `null_byte_in_expected_and_actual` | passed | 0.008s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.009s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.113s |
| `one_line_trailing_tab_in_actual` | passed | 0.009s |
| `only_newlines_in_expected_and_actual` | passed | 0.007s |
| `prefilled_message_for_match` | passed | 0.009s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.118s |
| `ten_thousand_lines_matching` | passed | 0.110s |
| `three_lines_second_line_mismatch` | passed | 0.007s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.008s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.008s |
| `three_lines_third_line_mismatch` | passed | 0.007s |
| `trailing_carriage_return_in_expected` | passed | 0.007s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.007s |
| `trailing_space_in_actual` | passed | 0.006s |
| `trailing_space_in_expected_and_actual` | passed | 0.007s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.006s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.006s |
| `two_carriage_returns_in_expected` | passed | 0.006s |
| `two_extra_lines_in_expected` | passed | 0.006s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.007s |
| `two_lines_final_newline_in_actual` | passed | 0.007s |
| `two_lines_first_line_mismatch` | passed | 0.007s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.007s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.012s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.011s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.011s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.011s |
| `two_newlines_in_expected_and_actual` | passed | 0.009s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.010s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.010s |
| `error_and_string_compatible` | passed | 0.010s |
| `error_and_void_compatible` | passed | 0.009s |
| `error_compatible_with_error` | passed | 0.009s |
| `error_is_error` | passed | 0.010s |
| `error_kind_matches_name` | passed | 0.010s |
| `error_properties` | passed | 0.010s |
| `error_singleton_identity` | passed | 0.009s |
| `int_and_string_incompatible` | passed | 0.009s |
| `int_and_void_incompatible` | passed | 0.010s |
| `int_compatible_with_int` | passed | 0.010s |
| `int_is_not_error` | passed | 0.009s |
| `int_kind_matches_name` | passed | 0.009s |
| `int_properties` | passed | 0.010s |
| `int_singleton_identity` | passed | 0.010s |
| `string_and_void_incompatible` | passed | 0.010s |
| `string_compatible_with_string` | passed | 0.009s |
| `string_is_not_error` | passed | 0.009s |
| `string_kind_matches_name` | passed | 0.010s |
| `string_properties` | passed | 0.010s |
| `string_singleton_identity` | passed | 0.010s |
| `type_pointers_all_unique` | passed | 0.009s |
| `void_compatible_with_void` | passed | 0.010s |
| `void_is_not_error` | passed | 0.010s |
| `void_kind_matches_name` | passed | 0.009s |
| `void_properties` | passed | 0.009s |
| `void_singleton_identity` | passed | 0.009s |

</details>

