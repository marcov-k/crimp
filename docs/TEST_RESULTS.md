# Test Results

**211 passed, 0 failed, 0 skipped** (211 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.026s |
| `alignment_char_then_double` | passed | 0.028s |
| `alignment_same_different_sizes` | passed | 0.029s |
| `alignment_various` | passed | 0.025s |
| `allocate_mixed_objects` | passed | 0.016s |
| `allocation_larger_than_block` | passed | 0.018s |
| `allocation_one_larger_than_block` | passed | 0.017s |
| `allocation_one_smaller_than_block` | passed | 0.019s |
| `allocation_same_size_as_block` | passed | 0.018s |
| `allocation_straddling_block_boundary` | passed | 0.124s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.016s |
| `consecutive_allocations_no_overlap` | passed | 0.016s |
| `copy_array_changing_source` | passed | 0.015s |
| `copy_array_empty` | passed | 0.013s |
| `copy_array_roundtrips_ints` | passed | 0.015s |
| `copy_array_roundtrips_pointers` | passed | 0.014s |
| `copy_array_roundtrips_structs` | passed | 0.014s |
| `copy_array_text_with_embedded_null` | passed | 0.014s |
| `create_4kB_struct` | passed | 0.016s |
| `create_array_empty` | passed | 0.015s |
| `create_array_reads_back_zeroes` | passed | 0.015s |
| `create_default_initializes` | passed | 0.013s |
| `create_fills_aggregate_in_order` | passed | 0.016s |
| `create_no_default_initializers_zeroes` | passed | 0.016s |
| `first_allocation_new_block_realigns` | passed | 0.017s |
| `first_pointer_same_after_100k_allocations` | passed | 0.121s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.119s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.012s |
| `small_objects_1MB` | passed | 0.112s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.112s |
| `hello` | passed | 0.114s |
| `negate` | passed | 0.114s |
| `subtract` | passed | 0.113s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.111s |
| `hello` | passed | 0.017s |
| `negate` | passed | 0.116s |
| `subtract` | passed | 0.019s |

</details>

<details><summary><b>lexer</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.018s |
| `hello` | passed | 0.017s |
| `negate` | passed | 0.116s |
| `subtract` | passed | 0.120s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.010s |
| `differing_prefix` | passed | 0.010s |
| `differing_suffix` | passed | 0.010s |
| `intern_1k_times_returns_same_pointer` | passed | 0.125s |
| `intern_by_span_equals_intern_by_string` | passed | 0.010s |
| `intern_by_span_equals_string` | passed | 0.010s |
| `intern_dangling_key` | passed | 0.012s |
| `intern_dangling_key_40` | passed | 0.013s |
| `intern_embedded_null` | passed | 0.014s |
| `intern_empty` | passed | 0.017s |
| `intern_empty_then_nonempty` | passed | 0.016s |
| `intern_length_1` | passed | 0.017s |
| `intern_length_10k` | passed | 0.016s |
| `intern_length_15` | passed | 0.017s |
| `intern_length_16` | passed | 0.022s |
| `intern_length_17` | passed | 0.021s |
| `intern_length_40` | passed | 0.019s |
| `rehash_pointer_remains_valid` | passed | 0.122s |
| `rehash_recheck_ids` | passed | 0.133s |
| `returned_view_valid_after_names_destroyed` | passed | 0.018s |
| `two_entries_different_text` | passed | 0.019s |
| `two_entries_same_text` | passed | 0.015s |
| `two_names_on_one_arena` | passed | 0.015s |
| `zero_width_span_equals_empty_string` | passed | 0.014s |

</details>

<details><summary><b>parser</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.121s |
| `hello` | passed | 0.126s |
| `negate` | passed | 0.116s |
| `subtract` | passed | 0.113s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.010s |
| `can_check_before_stages_run_false` | passed | 0.012s |
| `can_check_before_stages_run_true` | passed | 0.011s |
| `can_emit_before_stages_run` | passed | 0.012s |
| `check_without_earlier_calls` | passed | 0.011s |
| `checker_error` | passed | 0.012s |
| `checker_twice_same_diagnostic_count` | passed | 0.012s |
| `custom_display_name` | passed | 0.012s |
| `default_display_name` | passed | 0.012s |
| `destroyed_after_full_run` | passed | 0.014s |
| `display_name_with_non_ascii` | passed | 0.018s |
| `display_name_with_path_separator` | passed | 0.019s |
| `empty_source` | passed | 0.016s |
| `get_il_before_stage_requested` | passed | 0.018s |
| `get_il_when_refused` | passed | 0.018s |
| `il_twice_data_pointer` | passed | 0.019s |
| `il_without_earlier_calls` | passed | 0.017s |
| `large_source_1MB` | passed | 0.447s |
| `lexer_error` | passed | 0.017s |
| `lexer_error_in_valid_program` | passed | 0.018s |
| `parser_error` | passed | 0.017s |
| `program_twice_same_pointer` | passed | 0.017s |
| `program_without_earlier_calls` | passed | 0.017s |
| `refused_check_called_twice` | passed | 0.017s |
| `refused_emit_called_twice` | passed | 0.016s |
| `source_containing_null_byte` | passed | 0.016s |
| `source_with_bom` | passed | 0.016s |
| `symbol_dump_before_stage_requested` | passed | 0.017s |
| `symbol_dump_with_parser_error` | passed | 0.017s |
| `token_dump_before_stage_requested` | passed | 0.017s |
| `token_dump_twice_same_string` | passed | 0.016s |
| `tokens_twice_same_address` | passed | 0.016s |
| `two_pipelines_different_sources` | passed | 0.016s |
| `two_pipelines_same_source` | passed | 0.017s |

</details>

<details><summary><b>scopes</b>: 19 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `declare_then_lookup` | passed | 0.017s |
| `first_declare_returns_null` | passed | 0.017s |
| `guard_pops_on_early_return` | passed | 0.017s |
| `guard_pushes_and_pops` | passed | 0.017s |
| `inner_declaration_shadows_outer` | passed | 0.017s |
| `lookup_after_all_popped_returns_null` | passed | 0.017s |
| `lookup_finds_name_five_levels_up` | passed | 0.017s |
| `lookup_finds_name_ten_levels_up` | passed | 0.017s |
| `lookup_finds_name_three_levels_up` | passed | 0.018s |
| `lookup_with_empty_stack` | passed | 0.017s |
| `never_declared_lookup` | passed | 0.017s |
| `one_thousand_nested_scopes` | passed | 0.131s |
| `returned_symbol_is_exact` | passed | 0.018s |
| `same_name_in_different_scopes` | passed | 0.018s |
| `second_declaration_returns_first_symbol` | passed | 0.015s |
| `second_scope_does_not_see_first_scope_names` | passed | 0.014s |
| `shadowing_resolves_to_innermost` | passed | 0.013s |
| `sibling_scopes_leave_depth_unchanged` | passed | 0.122s |
| `ten_thousand_names_in_one_scope` | passed | 0.131s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.017s |
| `division_by_zero` | passed | 0.035s |
| `failing_assert` | passed | 0.021s |
| `failing_check` | passed | 0.018s |
| `hang_blocked` | passed | 1.056s |
| `hang_busy` | passed | 1.072s |
| `invalid_parameter` | passed | 0.035s |
| `no_timeout_flag` | passed | 1.514s |
| `null_dereference` | passed | 0.037s |
| `slow_but_ok` | passed | 1.586s |
| `stack_overflow` | passed | 0.032s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.012s |
| `carriage_return_in_expected` | passed | 0.011s |
| `carriage_return_in_expected_and_actual` | passed | 0.012s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.014s |
| `curly_braces_in_expected_and_actual` | passed | 0.017s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.015s |
| `e_with_diacritic_in_expected` | passed | 0.015s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.016s |
| `empty_expected` | passed | 0.017s |
| `empty_expected_and_actual` | passed | 0.016s |
| `extra_line_in_actual` | passed | 0.016s |
| `extra_line_in_expected` | passed | 0.017s |
| `fail_message_reused_for_match` | passed | 0.017s |
| `fail_message_reused_for_same_check` | passed | 0.015s |
| `final_newline_in_actual` | passed | 0.015s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.015s |
| `final_newline_in_expected` | passed | 0.016s |
| `final_newline_in_expected_and_actual` | passed | 0.014s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.014s |
| `long_line_last_char_mismatch` | passed | 0.016s |
| `middle_carriage_return_in_expected` | passed | 0.014s |
| `null_byte_in_expected_and_actual` | passed | 0.018s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.016s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.125s |
| `one_line_trailing_tab_in_actual` | passed | 0.016s |
| `only_newlines_in_expected_and_actual` | passed | 0.017s |
| `prefilled_message_for_match` | passed | 0.018s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.119s |
| `ten_thousand_lines_matching` | passed | 0.133s |
| `three_lines_second_line_mismatch` | passed | 0.015s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.013s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.012s |
| `three_lines_third_line_mismatch` | passed | 0.010s |
| `trailing_carriage_return_in_expected` | passed | 0.011s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.010s |
| `trailing_space_in_actual` | passed | 0.009s |
| `trailing_space_in_expected_and_actual` | passed | 0.010s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.011s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.014s |
| `two_carriage_returns_in_expected` | passed | 0.013s |
| `two_extra_lines_in_expected` | passed | 0.014s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.017s |
| `two_lines_final_newline_in_actual` | passed | 0.017s |
| `two_lines_first_line_mismatch` | passed | 0.017s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.017s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.018s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.018s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.017s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.017s |
| `two_newlines_in_expected_and_actual` | passed | 0.016s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.017s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.017s |
| `error_and_string_compatible` | passed | 0.019s |
| `error_and_void_compatible` | passed | 0.019s |
| `error_compatible_with_error` | passed | 0.016s |
| `error_is_error` | passed | 0.016s |
| `error_kind_matches_name` | passed | 0.016s |
| `error_properties` | passed | 0.018s |
| `error_singleton_identity` | passed | 0.019s |
| `int_and_string_incompatible` | passed | 0.017s |
| `int_and_void_incompatible` | passed | 0.017s |
| `int_compatible_with_int` | passed | 0.020s |
| `int_is_not_error` | passed | 0.019s |
| `int_kind_matches_name` | passed | 0.019s |
| `int_properties` | passed | 0.018s |
| `int_singleton_identity` | passed | 0.015s |
| `string_and_void_incompatible` | passed | 0.019s |
| `string_compatible_with_string` | passed | 0.018s |
| `string_is_not_error` | passed | 0.019s |
| `string_kind_matches_name` | passed | 0.016s |
| `string_properties` | passed | 0.016s |
| `string_singleton_identity` | passed | 0.019s |
| `type_pointers_all_unique` | passed | 0.019s |
| `void_compatible_with_void` | passed | 0.019s |
| `void_is_not_error` | passed | 0.016s |
| `void_kind_matches_name` | passed | 0.018s |
| `void_properties` | passed | 0.018s |
| `void_singleton_identity` | passed | 0.018s |

</details>

