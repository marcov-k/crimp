# Test Results

**314 passed, 0 failed, 0 skipped** (314 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.022s |
| `alignment_char_then_double` | passed | 0.024s |
| `alignment_same_different_sizes` | passed | 0.022s |
| `alignment_various` | passed | 0.025s |
| `allocate_mixed_objects` | passed | 0.018s |
| `allocation_larger_than_block` | passed | 0.019s |
| `allocation_one_larger_than_block` | passed | 0.020s |
| `allocation_one_smaller_than_block` | passed | 0.130s |
| `allocation_same_size_as_block` | passed | 0.015s |
| `allocation_straddling_block_boundary` | passed | 0.119s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.013s |
| `consecutive_allocations_no_overlap` | passed | 0.013s |
| `copy_array_changing_source` | passed | 0.014s |
| `copy_array_empty` | passed | 0.017s |
| `copy_array_roundtrips_ints` | passed | 0.017s |
| `copy_array_roundtrips_pointers` | passed | 0.016s |
| `copy_array_roundtrips_structs` | passed | 0.016s |
| `copy_array_text_with_embedded_null` | passed | 0.014s |
| `create_4kB_struct` | passed | 0.014s |
| `create_array_empty` | passed | 0.013s |
| `create_array_reads_back_zeroes` | passed | 0.013s |
| `create_default_initializes` | passed | 0.013s |
| `create_fills_aggregate_in_order` | passed | 0.013s |
| `create_no_default_initializers_zeroes` | passed | 0.018s |
| `first_allocation_new_block_realigns` | passed | 0.018s |
| `first_pointer_same_after_100k_allocations` | passed | 0.020s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.020s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.020s |
| `small_objects_1MB` | passed | 0.130s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.121s |
| `hello` | passed | 0.117s |
| `negate` | passed | 0.124s |
| `subtract` | passed | 0.020s |

</details>

<details><summary><b>diagnostics</b>: 67 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `all_returns_same_list_across_calls` | passed | 0.017s |
| `bom_file_gives_correct_line_and_column` | passed | 0.121s |
| `count_index_renders_empty` | passed | 0.018s |
| `crlf_file_renders_with_no_carriage_return` | passed | 0.016s |
| `diagnostic_on_first_line_after_bom_is_column_one` | passed | 0.017s |
| `diagnostics_stored_unchanged` | passed | 0.017s |
| `displayed_line_has_tabs_expanded` | passed | 0.017s |
| `emit_stores_after_limit_reached` | passed | 0.017s |
| `empty_message` | passed | 0.017s |
| `errors_sets_and_increments` | passed | 0.015s |
| `five_hundred_char_line_rendered_in_full` | passed | 0.015s |
| `fresh_container` | passed | 0.017s |
| `gutter_width_at_nine_lines` | passed | 0.013s |
| `gutter_width_at_ninety_nine_lines` | passed | 0.015s |
| `gutter_width_at_one_hundred_lines` | passed | 0.016s |
| `gutter_width_at_one_thousand_lines` | passed | 0.118s |
| `gutter_width_at_ten_lines` | passed | 0.013s |
| `index_past_range_renders_empty` | passed | 0.012s |
| `index_zero_returns_all_in_order` | passed | 0.012s |
| `limit_reached_at_custom_one` | passed | 0.012s |
| `limit_reached_at_custom_one_hundred` | passed | 0.120s |
| `limit_reached_at_default` | passed | 0.013s |
| `line_of_only_tabs` | passed | 0.013s |
| `message_containing_backslash` | passed | 0.012s |
| `message_containing_close_curly_brace` | passed | 0.012s |
| `message_containing_open_curly_brace` | passed | 0.012s |
| `message_containing_percent_sign` | passed | 0.012s |
| `message_with_newline` | passed | 0.012s |
| `middle_index_renders_later_errors_only` | passed | 0.013s |
| `mixed_tabs_and_spaces_before_span` | passed | 0.012s |
| `multi_byte_char_in_span` | passed | 0.012s |
| `multi_char_span_gives_caret_plus_tildes` | passed | 0.012s |
| `note_appears_after_its_parent_with_label` | passed | 0.016s |
| `note_in_different_file` | passed | 0.016s |
| `note_severity_is_not_error` | passed | 0.016s |
| `note_with_zero_width_span` | passed | 0.016s |
| `notes_do_not_count_towards_limit` | passed | 0.016s |
| `one_char_span_gives_one_caret` | passed | 0.027s |
| `order_preserved_over_one_hundred_emissions` | passed | 0.020s |
| `render_error_label` | passed | 0.022s |
| `render_header_format` | passed | 0.024s |
| `render_note_label` | passed | 0.021s |
| `render_warning_label` | passed | 0.023s |
| `rendering_twice_gives_identical_text` | passed | 0.019s |
| `source_containing_null_byte` | passed | 0.017s |
| `span_at_exact_end_of_file_with_newline` | passed | 0.017s |
| `span_at_exact_end_of_file_without_newline` | passed | 0.021s |
| `span_at_exact_start_and_end_of_line` | passed | 0.021s |
| `span_covering_whole_line` | passed | 0.021s |
| `span_crossing_two_lines_clamped_to_first` | passed | 0.020s |
| `span_on_empty_line` | passed | 0.022s |
| `span_on_line_of_only_whitespace` | passed | 0.023s |
| `span_starting_on_continuation_byte` | passed | 0.027s |
| `span_with_end_beyond_line_is_clamped` | passed | 0.019s |
| `tab_as_first_character` | passed | 0.028s |
| `tab_before_span_aligns_caret` | passed | 0.027s |
| `tab_inside_span_widens_tildes` | passed | 0.027s |
| `ten_thousand_character_message` | passed | 0.024s |
| `three_byte_char_before_span` | passed | 0.018s |
| `two_byte_char_before_span` | passed | 0.018s |
| `two_notes_in_order` | passed | 0.019s |
| `warning_does_not_set_has_errors` | passed | 0.019s |
| `warnings_do_not_count_towards_limit` | passed | 0.019s |
| `zero_diagnostics_renders_empty` | passed | 0.019s |
| `zero_width_at_end_puts_caret_one_past_last_column` | passed | 0.018s |
| `zero_width_at_start_of_file` | passed | 0.018s |
| `zero_width_in_middle_gives_one_caret` | passed | 0.017s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.020s |
| `hello` | passed | 0.020s |
| `negate` | passed | 0.119s |
| `subtract` | passed | 0.116s |

</details>

<details><summary><b>lexer</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.123s |
| `hello` | passed | 0.117s |
| `negate` | passed | 0.125s |
| `subtract` | passed | 0.121s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.011s |
| `differing_prefix` | passed | 0.012s |
| `differing_suffix` | passed | 0.012s |
| `intern_1k_times_returns_same_pointer` | passed | 0.114s |
| `intern_by_span_equals_intern_by_string` | passed | 0.017s |
| `intern_by_span_equals_string` | passed | 0.014s |
| `intern_dangling_key` | passed | 0.012s |
| `intern_dangling_key_40` | passed | 0.013s |
| `intern_embedded_null` | passed | 0.011s |
| `intern_empty` | passed | 0.010s |
| `intern_empty_then_nonempty` | passed | 0.014s |
| `intern_length_1` | passed | 0.015s |
| `intern_length_10k` | passed | 0.115s |
| `intern_length_15` | passed | 0.014s |
| `intern_length_16` | passed | 0.014s |
| `intern_length_17` | passed | 0.015s |
| `intern_length_40` | passed | 0.015s |
| `rehash_pointer_remains_valid` | passed | 0.116s |
| `rehash_recheck_ids` | passed | 0.120s |
| `returned_view_valid_after_names_destroyed` | passed | 0.012s |
| `two_entries_different_text` | passed | 0.011s |
| `two_entries_same_text` | passed | 0.011s |
| `two_names_on_one_arena` | passed | 0.010s |
| `zero_width_span_equals_empty_string` | passed | 0.010s |

</details>

<details><summary><b>parser</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.113s |
| `hello` | passed | 0.118s |
| `negate` | passed | 0.116s |
| `subtract` | passed | 0.131s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.012s |
| `can_check_before_stages_run_false` | passed | 0.013s |
| `can_check_before_stages_run_true` | passed | 0.013s |
| `can_emit_before_stages_run` | passed | 0.013s |
| `check_without_earlier_calls` | passed | 0.017s |
| `checker_error` | passed | 0.017s |
| `checker_twice_same_diagnostic_count` | passed | 0.016s |
| `custom_display_name` | passed | 0.016s |
| `default_display_name` | passed | 0.019s |
| `destroyed_after_full_run` | passed | 0.018s |
| `display_name_with_non_ascii` | passed | 0.018s |
| `display_name_with_path_separator` | passed | 0.018s |
| `empty_source` | passed | 0.018s |
| `get_il_before_stage_requested` | passed | 0.019s |
| `get_il_when_refused` | passed | 0.019s |
| `il_twice_data_pointer` | passed | 0.019s |
| `il_without_earlier_calls` | passed | 0.019s |
| `large_source_1MB` | passed | 0.443s |
| `lexer_error` | passed | 0.018s |
| `lexer_error_in_valid_program` | passed | 0.018s |
| `parser_error` | passed | 0.018s |
| `program_twice_same_pointer` | passed | 0.017s |
| `program_without_earlier_calls` | passed | 0.018s |
| `refused_check_called_twice` | passed | 0.018s |
| `refused_emit_called_twice` | passed | 0.018s |
| `source_containing_null_byte` | passed | 0.016s |
| `source_with_bom` | passed | 0.016s |
| `symbol_dump_before_stage_requested` | passed | 0.017s |
| `symbol_dump_with_parser_error` | passed | 0.017s |
| `token_dump_before_stage_requested` | passed | 0.017s |
| `token_dump_twice_same_string` | passed | 0.017s |
| `tokens_twice_same_address` | passed | 0.017s |
| `two_pipelines_different_sources` | passed | 0.017s |
| `two_pipelines_same_source` | passed | 0.017s |

</details>

<details><summary><b>scopes</b>: 19 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `declare_then_lookup` | passed | 0.017s |
| `first_declare_returns_null` | passed | 0.017s |
| `guard_pops_on_early_return` | passed | 0.016s |
| `guard_pushes_and_pops` | passed | 0.017s |
| `inner_declaration_shadows_outer` | passed | 0.017s |
| `lookup_after_all_popped_returns_null` | passed | 0.017s |
| `lookup_finds_name_five_levels_up` | passed | 0.017s |
| `lookup_finds_name_ten_levels_up` | passed | 0.018s |
| `lookup_finds_name_three_levels_up` | passed | 0.017s |
| `lookup_with_empty_stack` | passed | 0.016s |
| `never_declared_lookup` | passed | 0.017s |
| `one_thousand_nested_scopes` | passed | 0.117s |
| `returned_symbol_is_exact` | passed | 0.016s |
| `same_name_in_different_scopes` | passed | 0.018s |
| `second_declaration_returns_first_symbol` | passed | 0.016s |
| `second_scope_does_not_see_first_scope_names` | passed | 0.014s |
| `shadowing_resolves_to_innermost` | passed | 0.015s |
| `sibling_scopes_leave_depth_unchanged` | passed | 0.116s |
| `ten_thousand_names_in_one_scope` | passed | 0.117s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.022s |
| `division_by_zero` | passed | 0.037s |
| `failing_assert` | passed | 0.022s |
| `failing_check` | passed | 0.022s |
| `hang_blocked` | passed | 1.057s |
| `hang_busy` | passed | 1.056s |
| `invalid_parameter` | passed | 0.021s |
| `no_timeout_flag` | passed | 1.519s |
| `null_dereference` | passed | 0.039s |
| `slow_but_ok` | passed | 1.603s |
| `stack_overflow` | passed | 0.031s |

</details>

<details><summary><b>source_map</b>: 36 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `bom_in_middle` | passed | 0.011s |
| `carriage_return_belongs_to_previous_line` | passed | 0.010s |
| `carriage_return_line_starts` | passed | 0.013s |
| `column_after_three_byte_char` | passed | 0.013s |
| `column_after_two_byte_char` | passed | 0.015s |
| `each_line_comes_back_without_terminator` | passed | 0.017s |
| `empty_file_has_one_line` | passed | 0.017s |
| `empty_file_preserved` | passed | 0.017s |
| `empty_line_returns_empty_view` | passed | 0.017s |
| `file_ids_and_data` | passed | 0.017s |
| `file_with_non_ascii_preserved` | passed | 0.017s |
| `last_line_without_newline_returned_in_full` | passed | 0.016s |
| `leading_bom_stripped` | passed | 0.017s |
| `line_containing_null_returned_with_full_length` | passed | 0.017s |
| `line_with_only_spaces_keeps_spaces` | passed | 0.017s |
| `locate_at_end_of_line` | passed | 0.016s |
| `locate_at_line_start` | passed | 0.016s |
| `locate_at_newline` | passed | 0.016s |
| `locate_one_byte_into_line` | passed | 0.016s |
| `locate_only_newlines` | passed | 0.016s |
| `locate_size_with_newline` | passed | 0.015s |
| `locate_size_without_newline` | passed | 0.015s |
| `lone_carriage_return_is_not_line_break` | passed | 0.019s |
| `middle_carriage_return_kept` | passed | 0.026s |
| `one_hundred_thousand_char_line` | passed | 0.125s |
| `only_bom_becomes_empty` | passed | 0.023s |
| `partial_bom_not_stripped` | passed | 0.023s |
| `path_and_text_unchanged` | passed | 0.024s |
| `path_with_non_ascii_preserved` | passed | 0.024s |
| `path_with_separators_preserved` | passed | 0.021s |
| `single_line_with_no_newline` | passed | 0.017s |
| `tab_is_one_column` | passed | 0.016s |
| `ten_thousand_lines_line_starts` | passed | 0.136s |
| `trailing_carriage_return_trimmed` | passed | 0.016s |
| `two_boms_at_start` | passed | 0.017s |
| `view_remains_valid_after_adding_files` | passed | 0.014s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.014s |
| `carriage_return_in_expected` | passed | 0.013s |
| `carriage_return_in_expected_and_actual` | passed | 0.013s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.016s |
| `curly_braces_in_expected_and_actual` | passed | 0.015s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.014s |
| `e_with_diacritic_in_expected` | passed | 0.014s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.015s |
| `empty_expected` | passed | 0.014s |
| `empty_expected_and_actual` | passed | 0.015s |
| `extra_line_in_actual` | passed | 0.015s |
| `extra_line_in_expected` | passed | 0.014s |
| `fail_message_reused_for_match` | passed | 0.014s |
| `fail_message_reused_for_same_check` | passed | 0.015s |
| `final_newline_in_actual` | passed | 0.014s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.019s |
| `final_newline_in_expected` | passed | 0.018s |
| `final_newline_in_expected_and_actual` | passed | 0.016s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.017s |
| `long_line_last_char_mismatch` | passed | 0.019s |
| `middle_carriage_return_in_expected` | passed | 0.019s |
| `null_byte_in_expected_and_actual` | passed | 0.018s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.017s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.135s |
| `one_line_trailing_tab_in_actual` | passed | 0.020s |
| `only_newlines_in_expected_and_actual` | passed | 0.019s |
| `prefilled_message_for_match` | passed | 0.017s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.129s |
| `ten_thousand_lines_matching` | passed | 0.122s |
| `three_lines_second_line_mismatch` | passed | 0.015s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.014s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.013s |
| `three_lines_third_line_mismatch` | passed | 0.013s |
| `trailing_carriage_return_in_expected` | passed | 0.010s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.010s |
| `trailing_space_in_actual` | passed | 0.010s |
| `trailing_space_in_expected_and_actual` | passed | 0.010s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.013s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.021s |
| `two_carriage_returns_in_expected` | passed | 0.021s |
| `two_extra_lines_in_expected` | passed | 0.021s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.021s |
| `two_lines_final_newline_in_actual` | passed | 0.021s |
| `two_lines_first_line_mismatch` | passed | 0.021s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.022s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.022s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.023s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.020s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.019s |
| `two_newlines_in_expected_and_actual` | passed | 0.019s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.018s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.018s |
| `error_and_string_compatible` | passed | 0.018s |
| `error_and_void_compatible` | passed | 0.018s |
| `error_compatible_with_error` | passed | 0.019s |
| `error_is_error` | passed | 0.020s |
| `error_kind_matches_name` | passed | 0.019s |
| `error_properties` | passed | 0.019s |
| `error_singleton_identity` | passed | 0.018s |
| `int_and_string_incompatible` | passed | 0.018s |
| `int_and_void_incompatible` | passed | 0.018s |
| `int_compatible_with_int` | passed | 0.019s |
| `int_is_not_error` | passed | 0.016s |
| `int_kind_matches_name` | passed | 0.019s |
| `int_properties` | passed | 0.018s |
| `int_singleton_identity` | passed | 0.018s |
| `string_and_void_incompatible` | passed | 0.019s |
| `string_compatible_with_string` | passed | 0.018s |
| `string_is_not_error` | passed | 0.019s |
| `string_kind_matches_name` | passed | 0.019s |
| `string_properties` | passed | 0.019s |
| `string_singleton_identity` | passed | 0.020s |
| `type_pointers_all_unique` | passed | 0.019s |
| `void_compatible_with_void` | passed | 0.019s |
| `void_is_not_error` | passed | 0.019s |
| `void_kind_matches_name` | passed | 0.028s |
| `void_properties` | passed | 0.021s |
| `void_singleton_identity` | passed | 0.025s |

</details>

