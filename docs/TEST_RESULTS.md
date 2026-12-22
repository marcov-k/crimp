# Test Results

**479 passed, 0 failed, 0 skipped** (479 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.024s |
| `alignment_char_then_double` | passed | 0.025s |
| `alignment_same_different_sizes` | passed | 0.025s |
| `alignment_various` | passed | 0.023s |
| `allocate_mixed_objects` | passed | 0.021s |
| `allocation_larger_than_block` | passed | 0.022s |
| `allocation_one_larger_than_block` | passed | 0.022s |
| `allocation_one_smaller_than_block` | passed | 0.023s |
| `allocation_same_size_as_block` | passed | 0.025s |
| `allocation_straddling_block_boundary` | passed | 0.026s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.025s |
| `consecutive_allocations_no_overlap` | passed | 0.023s |
| `copy_array_changing_source` | passed | 0.019s |
| `copy_array_empty` | passed | 0.019s |
| `copy_array_roundtrips_ints` | passed | 0.019s |
| `copy_array_roundtrips_pointers` | passed | 0.019s |
| `copy_array_roundtrips_structs` | passed | 0.020s |
| `copy_array_text_with_embedded_null` | passed | 0.019s |
| `create_4kB_struct` | passed | 0.018s |
| `create_array_empty` | passed | 0.022s |
| `create_array_reads_back_zeroes` | passed | 0.018s |
| `create_default_initializes` | passed | 0.019s |
| `create_fills_aggregate_in_order` | passed | 0.020s |
| `create_no_default_initializers_zeroes` | passed | 0.019s |
| `first_allocation_new_block_realigns` | passed | 0.019s |
| `first_pointer_same_after_100k_allocations` | passed | 0.126s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.123s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.015s |
| `small_objects_1MB` | passed | 0.128s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.115s |
| `hello` | passed | 0.124s |
| `negate` | passed | 0.116s |
| `subtract` | passed | 0.115s |

</details>

<details><summary><b>diagnostics</b>: 67 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `all_returns_same_list_across_calls` | passed | 0.013s |
| `bom_file_gives_correct_line_and_column` | passed | 0.114s |
| `count_index_renders_empty` | passed | 0.016s |
| `crlf_file_renders_with_no_carriage_return` | passed | 0.016s |
| `diagnostic_on_first_line_after_bom_is_column_one` | passed | 0.018s |
| `diagnostics_stored_unchanged` | passed | 0.019s |
| `displayed_line_has_tabs_expanded` | passed | 0.019s |
| `emit_stores_after_limit_reached` | passed | 0.018s |
| `empty_message` | passed | 0.019s |
| `errors_sets_and_increments` | passed | 0.018s |
| `five_hundred_char_line_rendered_in_full` | passed | 0.019s |
| `fresh_container` | passed | 0.018s |
| `gutter_width_at_nine_lines` | passed | 0.019s |
| `gutter_width_at_ninety_nine_lines` | passed | 0.019s |
| `gutter_width_at_one_hundred_lines` | passed | 0.019s |
| `gutter_width_at_one_thousand_lines` | passed | 0.019s |
| `gutter_width_at_ten_lines` | passed | 0.018s |
| `index_past_range_renders_empty` | passed | 0.019s |
| `index_zero_returns_all_in_order` | passed | 0.019s |
| `limit_reached_at_custom_one` | passed | 0.019s |
| `limit_reached_at_custom_one_hundred` | passed | 0.019s |
| `limit_reached_at_default` | passed | 0.019s |
| `line_of_only_tabs` | passed | 0.019s |
| `message_containing_backslash` | passed | 0.019s |
| `message_containing_close_curly_brace` | passed | 0.019s |
| `message_containing_open_curly_brace` | passed | 0.019s |
| `message_containing_percent_sign` | passed | 0.019s |
| `message_with_newline` | passed | 0.021s |
| `middle_index_renders_later_errors_only` | passed | 0.019s |
| `mixed_tabs_and_spaces_before_span` | passed | 0.018s |
| `multi_byte_char_in_span` | passed | 0.018s |
| `multi_char_span_gives_caret_plus_tildes` | passed | 0.018s |
| `note_appears_after_its_parent_with_label` | passed | 0.019s |
| `note_in_different_file` | passed | 0.018s |
| `note_severity_is_not_error` | passed | 0.019s |
| `note_with_zero_width_span` | passed | 0.018s |
| `notes_do_not_count_towards_limit` | passed | 0.019s |
| `one_char_span_gives_one_caret` | passed | 0.019s |
| `order_preserved_over_one_hundred_emissions` | passed | 0.021s |
| `render_error_label` | passed | 0.018s |
| `render_header_format` | passed | 0.019s |
| `render_note_label` | passed | 0.019s |
| `render_warning_label` | passed | 0.018s |
| `rendering_twice_gives_identical_text` | passed | 0.018s |
| `source_containing_null_byte` | passed | 0.018s |
| `span_at_exact_end_of_file_with_newline` | passed | 0.019s |
| `span_at_exact_end_of_file_without_newline` | passed | 0.018s |
| `span_at_exact_start_and_end_of_line` | passed | 0.019s |
| `span_covering_whole_line` | passed | 0.019s |
| `span_crossing_two_lines_clamped_to_first` | passed | 0.019s |
| `span_on_empty_line` | passed | 0.018s |
| `span_on_line_of_only_whitespace` | passed | 0.018s |
| `span_starting_on_continuation_byte` | passed | 0.019s |
| `span_with_end_beyond_line_is_clamped` | passed | 0.018s |
| `tab_as_first_character` | passed | 0.018s |
| `tab_before_span_aligns_caret` | passed | 0.018s |
| `tab_inside_span_widens_tildes` | passed | 0.019s |
| `ten_thousand_character_message` | passed | 0.020s |
| `three_byte_char_before_span` | passed | 0.019s |
| `two_byte_char_before_span` | passed | 0.018s |
| `two_notes_in_order` | passed | 0.018s |
| `warning_does_not_set_has_errors` | passed | 0.019s |
| `warnings_do_not_count_towards_limit` | passed | 0.019s |
| `zero_diagnostics_renders_empty` | passed | 0.019s |
| `zero_width_at_end_puts_caret_one_past_last_column` | passed | 0.018s |
| `zero_width_at_start_of_file` | passed | 0.018s |
| `zero_width_in_middle_gives_one_caret` | passed | 0.018s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.020s |
| `hello` | passed | 0.026s |
| `negate` | passed | 0.023s |
| `subtract` | passed | 0.023s |

</details>

<details><summary><b>lexer</b>: 169 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `_return_counted_as_identifier` | passed | 0.029s |
| `a_plus_b_minus_c` | passed | 0.022s |
| `a_slash_b_three_tokens` | passed | 0.020s |
| `add` | passed | 0.133s |
| `assign_token` | passed | 0.017s |
| `bom_positions` | passed | 0.016s |
| `code_followed_by_double_slash_on_same_line` | passed | 0.132s |
| `comma_token` | passed | 0.013s |
| `comment_as_last_line_of_file_without_newline` | passed | 0.013s |
| `comment_containing_backslash` | passed | 0.013s |
| `comment_containing_non_ascii` | passed | 0.013s |
| `comment_containing_null_byte` | passed | 0.013s |
| `comment_containing_quotes` | passed | 0.013s |
| `comment_ending_at_crlf` | passed | 0.013s |
| `comment_ending_at_newline` | passed | 0.013s |
| `consecutive_unknowns_give_one_error_each` | passed | 0.114s |
| `crlf_positions` | passed | 0.127s |
| `double_assign_tokens` | passed | 0.013s |
| `double_slash_alone` | passed | 0.013s |
| `double_slash_at_end_of_file_without_newline` | passed | 0.116s |
| `double_slash_inside_string_is_not_comment` | passed | 0.012s |
| `double_slash_with_code_on_next_line` | passed | 0.119s |
| `dump_assign_name` | passed | 0.012s |
| `dump_comma_name` | passed | 0.014s |
| `dump_eof_name` | passed | 0.014s |
| `dump_error_name` | passed | 0.013s |
| `dump_identifier_name` | passed | 0.014s |
| `dump_int_literal_name` | passed | 0.014s |
| `dump_kw_last_status_name` | passed | 0.014s |
| `dump_kw_return_name` | passed | 0.014s |
| `dump_kw_void_name` | passed | 0.014s |
| `dump_left_brace_name` | passed | 0.016s |
| `dump_left_paren_name` | passed | 0.015s |
| `dump_minus_name` | passed | 0.016s |
| `dump_plus_name` | passed | 0.019s |
| `dump_positions_one_based` | passed | 0.020s |
| `dump_right_brace_name` | passed | 0.019s |
| `dump_right_paren_name` | passed | 0.019s |
| `dump_semicolon_name` | passed | 0.020s |
| `dump_slash_name` | passed | 0.019s |
| `dump_star_name` | passed | 0.019s |
| `dump_string_literal_name` | passed | 0.019s |
| `empty_file_dump` | passed | 0.019s |
| `empty_source` | passed | 0.019s |
| `eof_after_trailing_newline` | passed | 0.019s |
| `eof_without_trailing_newline` | passed | 0.019s |
| `f_a_comma_b` | passed | 0.018s |
| `f_call_with_two_string_literals` | passed | 0.020s |
| `hello` | passed | 0.019s |
| `identifier_A` | passed | 0.019s |
| `identifier_a1` | passed | 0.020s |
| `identifier_abc` | passed | 0.018s |
| `identifier_double_underscore` | passed | 0.018s |
| `identifier_ten_thousand_chars` | passed | 0.122s |
| `identifier_underscore` | passed | 0.016s |
| `identifier_x1` | passed | 0.016s |
| `integer_before_comma` | passed | 0.016s |
| `integer_before_left_paren` | passed | 0.116s |
| `integer_before_right_paren` | passed | 0.014s |
| `integer_before_semicolon` | passed | 0.014s |
| `integer_literal_0` | passed | 0.012s |
| `integer_literal_0007` | passed | 0.013s |
| `integer_literal_007` | passed | 0.013s |
| `integer_literal_1234567890` | passed | 0.013s |
| `integer_literal_7` | passed | 0.014s |
| `integer_literal_error_0b1` | passed | 0.127s |
| `integer_literal_error_0x10` | passed | 0.114s |
| `integer_literal_error_1__` | passed | 0.014s |
| `integer_literal_error_1_000` | passed | 0.123s |
| `integer_literal_error_12abc` | passed | 0.113s |
| `integer_literal_error_1a` | passed | 0.118s |
| `integer_literal_with_period_in_middle` | passed | 0.128s |
| `integer_literal_with_twenty_digits` | passed | 0.012s |
| `keyword_LastStatus` | passed | 0.012s |
| `keyword_return` | passed | 0.014s |
| `keyword_void` | passed | 0.014s |
| `lastStatus_counted_as_identifier` | passed | 0.013s |
| `Laststatus_counted_as_identifier` | passed | 0.028s |
| `left_brace_token` | passed | 0.014s |
| `left_paren_token` | passed | 0.013s |
| `line_and_column_after_multi_byte_char` | passed | 0.013s |
| `line_and_column_after_tab` | passed | 0.013s |
| `line_and_column_for_several_lines` | passed | 0.116s |
| `lone_continuation_byte` | passed | 0.013s |
| `lone_quote_at_end_of_file` | passed | 0.014s |
| `max_byte` | passed | 0.016s |
| `minus_pointer_tokens` | passed | 0.015s |
| `minus_token` | passed | 0.015s |
| `mixed_whitespace_source` | passed | 0.015s |
| `negate` | passed | 0.119s |
| `negative_integer_is_two_tokens` | passed | 0.015s |
| `newlines_only_source` | passed | 0.013s |
| `null_byte` | passed | 0.012s |
| `one_div_two_is_three_tokens` | passed | 0.114s |
| `one_hundred_thousand_consecutive_comment_lines` | passed | 0.116s |
| `one_hundred_thousand_tokens` | passed | 2.227s |
| `one_mb_identifier` | passed | 0.228s |
| `one_minus_two_is_three_tokens` | passed | 0.019s |
| `one_plus_two_is_three_tokens` | passed | 0.019s |
| `one_times_two_is_three_tokens` | passed | 0.018s |
| `plus_assign_tokens` | passed | 0.018s |
| `plus_token` | passed | 0.017s |
| `quadruple_slash` | passed | 0.017s |
| `quote_abc_at_end_of_file` | passed | 0.018s |
| `return__counted_as_identifier` | passed | 0.017s |
| `RETURN_counted_as_identifier` | passed | 0.022s |
| `Return_counted_as_identifier` | passed | 0.022s |
| `return_followed_by_semicolon` | passed | 0.018s |
| `return_inside_comment_is_not_keyword` | passed | 0.018s |
| `return_inside_string_is_not_keyword` | passed | 0.018s |
| `return_with_parentheses` | passed | 0.018s |
| `returned_counted_as_identifier` | passed | 0.016s |
| `right_brace_token` | passed | 0.018s |
| `right_paren_token` | passed | 0.018s |
| `semicolon_in_braces` | passed | 0.017s |
| `semicolon_token` | passed | 0.017s |
| `slash_star_tokens` | passed | 0.015s |
| `slash_token` | passed | 0.014s |
| `spaces_only_source` | passed | 0.015s |
| `star_token` | passed | 0.016s |
| `string_literal_abc` | passed | 0.028s |
| `string_literal_abc_backslash_at_end_of_file` | passed | 0.026s |
| `string_literal_abc_backslash_newline` | passed | 0.023s |
| `string_literal_empty` | passed | 0.023s |
| `string_literal_escaped_backslash_ends_at_second_quote` | passed | 0.023s |
| `string_literal_plus_string_literal` | passed | 0.025s |
| `string_literal_unterminated_crlf` | passed | 0.019s |
| `string_literal_unterminated_followed_by_line_of_code` | passed | 0.018s |
| `string_literal_with_backslash_and_quote_ends_at_third_quote` | passed | 0.020s |
| `string_literal_with_escaped_backslash` | passed | 0.017s |
| `string_literal_with_escaped_n` | passed | 0.018s |
| `string_literal_with_escaped_q` | passed | 0.019s |
| `string_literal_with_escaped_quote` | passed | 0.017s |
| `string_literal_with_escaped_t` | passed | 0.018s |
| `string_literal_with_non_ascii` | passed | 0.018s |
| `string_literal_with_null_byte` | passed | 0.018s |
| `string_literal_with_space` | passed | 0.018s |
| `string_literal_with_tab` | passed | 0.018s |
| `string_literal_with_ten_thousand_chars` | passed | 0.018s |
| `subtract` | passed | 0.018s |
| `tabs_only_source` | passed | 0.019s |
| `token_lexes_correctly_after_error` | passed | 0.018s |
| `triple_slash` | passed | 0.018s |
| `truncated_lead_byte` | passed | 0.017s |
| `two_slashes_with_space_are_two_slashes` | passed | 0.018s |
| `two_string_literal_tokens` | passed | 0.018s |
| `unknown_char_ampersand` | passed | 0.018s |
| `unknown_char_apostrophe` | passed | 0.019s |
| `unknown_char_at` | passed | 0.018s |
| `unknown_char_backslash` | passed | 0.018s |
| `unknown_char_backtick` | passed | 0.019s |
| `unknown_char_between_valid_tokens` | passed | 0.018s |
| `unknown_char_caret` | passed | 0.019s |
| `unknown_char_colon` | passed | 0.017s |
| `unknown_char_dollar` | passed | 0.018s |
| `unknown_char_exclamation` | passed | 0.019s |
| `unknown_char_hashtag` | passed | 0.018s |
| `unknown_char_left_bracket` | passed | 0.019s |
| `unknown_char_left_chevron` | passed | 0.018s |
| `unknown_char_period` | passed | 0.018s |
| `unknown_char_pipe` | passed | 0.018s |
| `unknown_char_question` | passed | 0.018s |
| `unknown_char_right_bracket` | passed | 0.018s |
| `unknown_char_right_chevron` | passed | 0.018s |
| `unknown_char_tilde` | passed | 0.018s |
| `unknown_three_byte_char_is_one_error` | passed | 0.018s |
| `unknown_two_byte_char_is_one_error` | passed | 0.019s |
| `voi_counted_as_identifier` | passed | 0.017s |
| `voided_counted_as_identifier` | passed | 0.017s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.017s |
| `differing_prefix` | passed | 0.017s |
| `differing_suffix` | passed | 0.018s |
| `intern_1k_times_returns_same_pointer` | passed | 0.018s |
| `intern_by_span_equals_intern_by_string` | passed | 0.017s |
| `intern_by_span_equals_string` | passed | 0.018s |
| `intern_dangling_key` | passed | 0.018s |
| `intern_dangling_key_40` | passed | 0.017s |
| `intern_embedded_null` | passed | 0.018s |
| `intern_empty` | passed | 0.017s |
| `intern_empty_then_nonempty` | passed | 0.017s |
| `intern_length_1` | passed | 0.018s |
| `intern_length_10k` | passed | 0.017s |
| `intern_length_15` | passed | 0.018s |
| `intern_length_16` | passed | 0.017s |
| `intern_length_17` | passed | 0.017s |
| `intern_length_40` | passed | 0.018s |
| `rehash_pointer_remains_valid` | passed | 0.123s |
| `rehash_recheck_ids` | passed | 0.125s |
| `returned_view_valid_after_names_destroyed` | passed | 0.018s |
| `two_entries_different_text` | passed | 0.014s |
| `two_entries_same_text` | passed | 0.012s |
| `two_names_on_one_arena` | passed | 0.013s |
| `zero_width_span_equals_empty_string` | passed | 0.013s |

</details>

<details><summary><b>parser</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.121s |
| `hello` | passed | 0.019s |
| `negate` | passed | 0.018s |
| `subtract` | passed | 0.119s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.015s |
| `can_check_before_stages_run_false` | passed | 0.013s |
| `can_check_before_stages_run_true` | passed | 0.014s |
| `can_emit_before_stages_run` | passed | 0.014s |
| `check_without_earlier_calls` | passed | 0.015s |
| `checker_error` | passed | 0.016s |
| `checker_twice_same_diagnostic_count` | passed | 0.015s |
| `custom_display_name` | passed | 0.015s |
| `default_display_name` | passed | 0.015s |
| `destroyed_after_full_run` | passed | 0.014s |
| `display_name_with_non_ascii` | passed | 0.018s |
| `display_name_with_path_separator` | passed | 0.018s |
| `empty_source` | passed | 0.017s |
| `get_il_before_stage_requested` | passed | 0.017s |
| `get_il_when_refused` | passed | 0.018s |
| `il_twice_data_pointer` | passed | 0.018s |
| `il_without_earlier_calls` | passed | 0.018s |
| `large_source_1MB` | passed | 0.450s |
| `lexer_error` | passed | 0.019s |
| `lexer_error_in_valid_program` | passed | 0.019s |
| `parser_error` | passed | 0.016s |
| `program_twice_same_pointer` | passed | 0.018s |
| `program_without_earlier_calls` | passed | 0.018s |
| `refused_check_called_twice` | passed | 0.017s |
| `refused_emit_called_twice` | passed | 0.017s |
| `source_containing_null_byte` | passed | 0.018s |
| `source_with_bom` | passed | 0.018s |
| `symbol_dump_before_stage_requested` | passed | 0.018s |
| `symbol_dump_with_parser_error` | passed | 0.018s |
| `token_dump_before_stage_requested` | passed | 0.030s |
| `token_dump_twice_same_string` | passed | 0.032s |
| `tokens_twice_same_address` | passed | 0.032s |
| `two_pipelines_different_sources` | passed | 0.021s |
| `two_pipelines_same_source` | passed | 0.020s |

</details>

<details><summary><b>scopes</b>: 19 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `declare_then_lookup` | passed | 0.021s |
| `first_declare_returns_null` | passed | 0.018s |
| `guard_pops_on_early_return` | passed | 0.018s |
| `guard_pushes_and_pops` | passed | 0.017s |
| `inner_declaration_shadows_outer` | passed | 0.018s |
| `lookup_after_all_popped_returns_null` | passed | 0.017s |
| `lookup_finds_name_five_levels_up` | passed | 0.018s |
| `lookup_finds_name_ten_levels_up` | passed | 0.018s |
| `lookup_finds_name_three_levels_up` | passed | 0.017s |
| `lookup_with_empty_stack` | passed | 0.017s |
| `never_declared_lookup` | passed | 0.018s |
| `one_thousand_nested_scopes` | passed | 0.125s |
| `returned_symbol_is_exact` | passed | 0.018s |
| `same_name_in_different_scopes` | passed | 0.015s |
| `second_declaration_returns_first_symbol` | passed | 0.013s |
| `second_scope_does_not_see_first_scope_names` | passed | 0.015s |
| `shadowing_resolves_to_innermost` | passed | 0.014s |
| `sibling_scopes_leave_depth_unchanged` | passed | 0.126s |
| `ten_thousand_names_in_one_scope` | passed | 0.119s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.018s |
| `division_by_zero` | passed | 0.036s |
| `failing_assert` | passed | 0.019s |
| `failing_check` | passed | 0.019s |
| `hang_blocked` | passed | 1.060s |
| `hang_busy` | passed | 1.059s |
| `invalid_parameter` | passed | 0.019s |
| `no_timeout_flag` | passed | 1.517s |
| `null_dereference` | passed | 0.036s |
| `slow_but_ok` | passed | 1.551s |
| `stack_overflow` | passed | 0.034s |

</details>

<details><summary><b>source_map</b>: 36 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `bom_in_middle` | passed | 0.017s |
| `carriage_return_belongs_to_previous_line` | passed | 0.014s |
| `carriage_return_line_starts` | passed | 0.016s |
| `column_after_three_byte_char` | passed | 0.016s |
| `column_after_two_byte_char` | passed | 0.016s |
| `each_line_comes_back_without_terminator` | passed | 0.018s |
| `empty_file_has_one_line` | passed | 0.019s |
| `empty_file_preserved` | passed | 0.017s |
| `empty_line_returns_empty_view` | passed | 0.018s |
| `file_ids_and_data` | passed | 0.018s |
| `file_with_non_ascii_preserved` | passed | 0.018s |
| `last_line_without_newline_returned_in_full` | passed | 0.017s |
| `leading_bom_stripped` | passed | 0.017s |
| `line_containing_null_returned_with_full_length` | passed | 0.017s |
| `line_with_only_spaces_keeps_spaces` | passed | 0.018s |
| `locate_at_end_of_line` | passed | 0.019s |
| `locate_at_line_start` | passed | 0.018s |
| `locate_at_newline` | passed | 0.018s |
| `locate_one_byte_into_line` | passed | 0.017s |
| `locate_only_newlines` | passed | 0.017s |
| `locate_size_with_newline` | passed | 0.018s |
| `locate_size_without_newline` | passed | 0.018s |
| `lone_carriage_return_is_not_line_break` | passed | 0.018s |
| `middle_carriage_return_kept` | passed | 0.018s |
| `one_hundred_thousand_char_line` | passed | 0.120s |
| `only_bom_becomes_empty` | passed | 0.019s |
| `partial_bom_not_stripped` | passed | 0.018s |
| `path_and_text_unchanged` | passed | 0.017s |
| `path_with_non_ascii_preserved` | passed | 0.017s |
| `path_with_separators_preserved` | passed | 0.017s |
| `single_line_with_no_newline` | passed | 0.017s |
| `tab_is_one_column` | passed | 0.017s |
| `ten_thousand_lines_line_starts` | passed | 0.129s |
| `trailing_carriage_return_trimmed` | passed | 0.017s |
| `two_boms_at_start` | passed | 0.015s |
| `view_remains_valid_after_adding_files` | passed | 0.015s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.016s |
| `carriage_return_in_expected` | passed | 0.015s |
| `carriage_return_in_expected_and_actual` | passed | 0.015s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.014s |
| `curly_braces_in_expected_and_actual` | passed | 0.015s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.015s |
| `e_with_diacritic_in_expected` | passed | 0.015s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.014s |
| `empty_expected` | passed | 0.018s |
| `empty_expected_and_actual` | passed | 0.017s |
| `extra_line_in_actual` | passed | 0.018s |
| `extra_line_in_expected` | passed | 0.018s |
| `fail_message_reused_for_match` | passed | 0.018s |
| `fail_message_reused_for_same_check` | passed | 0.018s |
| `final_newline_in_actual` | passed | 0.018s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.017s |
| `final_newline_in_expected` | passed | 0.018s |
| `final_newline_in_expected_and_actual` | passed | 0.018s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.018s |
| `long_line_last_char_mismatch` | passed | 0.019s |
| `middle_carriage_return_in_expected` | passed | 0.021s |
| `null_byte_in_expected_and_actual` | passed | 0.026s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.036s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.135s |
| `one_line_trailing_tab_in_actual` | passed | 0.022s |
| `only_newlines_in_expected_and_actual` | passed | 0.017s |
| `prefilled_message_for_match` | passed | 0.015s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.120s |
| `ten_thousand_lines_matching` | passed | 0.130s |
| `three_lines_second_line_mismatch` | passed | 0.016s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.013s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.016s |
| `three_lines_third_line_mismatch` | passed | 0.017s |
| `trailing_carriage_return_in_expected` | passed | 0.017s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.019s |
| `trailing_space_in_actual` | passed | 0.019s |
| `trailing_space_in_expected_and_actual` | passed | 0.018s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.017s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.017s |
| `two_carriage_returns_in_expected` | passed | 0.018s |
| `two_extra_lines_in_expected` | passed | 0.018s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.018s |
| `two_lines_final_newline_in_actual` | passed | 0.016s |
| `two_lines_first_line_mismatch` | passed | 0.016s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.016s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.016s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.015s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.015s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.014s |
| `two_newlines_in_expected_and_actual` | passed | 0.015s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.017s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.015s |
| `error_and_string_compatible` | passed | 0.015s |
| `error_and_void_compatible` | passed | 0.018s |
| `error_compatible_with_error` | passed | 0.018s |
| `error_is_error` | passed | 0.018s |
| `error_kind_matches_name` | passed | 0.020s |
| `error_properties` | passed | 0.019s |
| `error_singleton_identity` | passed | 0.019s |
| `int_and_string_incompatible` | passed | 0.018s |
| `int_and_void_incompatible` | passed | 0.018s |
| `int_compatible_with_int` | passed | 0.019s |
| `int_is_not_error` | passed | 0.018s |
| `int_kind_matches_name` | passed | 0.019s |
| `int_properties` | passed | 0.019s |
| `int_singleton_identity` | passed | 0.018s |
| `string_and_void_incompatible` | passed | 0.018s |
| `string_compatible_with_string` | passed | 0.018s |
| `string_is_not_error` | passed | 0.019s |
| `string_kind_matches_name` | passed | 0.018s |
| `string_properties` | passed | 0.018s |
| `string_singleton_identity` | passed | 0.018s |
| `type_pointers_all_unique` | passed | 0.018s |
| `void_compatible_with_void` | passed | 0.019s |
| `void_is_not_error` | passed | 0.019s |
| `void_kind_matches_name` | passed | 0.019s |
| `void_properties` | passed | 0.019s |
| `void_singleton_identity` | passed | 0.019s |

</details>

