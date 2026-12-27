# Test Results

**577 passed, 0 failed, 0 skipped** (577 total)

## All tests

<details><summary><b>arena</b>: 29 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `adjacent_arrays_no_overlap` | passed | 0.020s |
| `alignment_char_then_double` | passed | 0.021s |
| `alignment_same_different_sizes` | passed | 0.019s |
| `alignment_various` | passed | 0.022s |
| `allocate_mixed_objects` | passed | 0.015s |
| `allocation_larger_than_block` | passed | 0.017s |
| `allocation_one_larger_than_block` | passed | 0.024s |
| `allocation_one_smaller_than_block` | passed | 0.017s |
| `allocation_same_size_as_block` | passed | 0.024s |
| `allocation_straddling_block_boundary` | passed | 0.022s |
| `arena_not_affected_by_other_arena_destruction` | passed | 0.020s |
| `consecutive_allocations_no_overlap` | passed | 0.016s |
| `copy_array_changing_source` | passed | 0.018s |
| `copy_array_empty` | passed | 0.018s |
| `copy_array_roundtrips_ints` | passed | 0.018s |
| `copy_array_roundtrips_pointers` | passed | 0.018s |
| `copy_array_roundtrips_structs` | passed | 0.017s |
| `copy_array_text_with_embedded_null` | passed | 0.017s |
| `create_4kB_struct` | passed | 0.017s |
| `create_array_empty` | passed | 0.017s |
| `create_array_reads_back_zeroes` | passed | 0.016s |
| `create_default_initializes` | passed | 0.016s |
| `create_fills_aggregate_in_order` | passed | 0.015s |
| `create_no_default_initializers_zeroes` | passed | 0.015s |
| `first_allocation_new_block_realigns` | passed | 0.016s |
| `first_pointer_same_after_100k_allocations` | passed | 0.129s |
| `one_hundred_thousand_ints_summed_under_time_bound` | passed | 0.117s |
| `one_size_allocation_then_block_size_allocation` | passed | 0.014s |
| `small_objects_1MB` | passed | 0.117s |

</details>

<details><summary><b>checker</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.124s |
| `hello` | passed | 0.114s |
| `negate` | passed | 0.126s |
| `subtract` | passed | 0.126s |

</details>

<details><summary><b>diagnostics</b>: 67 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `all_returns_same_list_across_calls` | passed | 0.011s |
| `bom_file_gives_correct_line_and_column` | passed | 0.117s |
| `count_index_renders_empty` | passed | 0.012s |
| `crlf_file_renders_with_no_carriage_return` | passed | 0.014s |
| `diagnostic_on_first_line_after_bom_is_column_one` | passed | 0.014s |
| `diagnostics_stored_unchanged` | passed | 0.018s |
| `displayed_line_has_tabs_expanded` | passed | 0.016s |
| `emit_stores_after_limit_reached` | passed | 0.016s |
| `empty_message` | passed | 0.016s |
| `errors_sets_and_increments` | passed | 0.015s |
| `five_hundred_char_line_rendered_in_full` | passed | 0.017s |
| `fresh_container` | passed | 0.015s |
| `gutter_width_at_nine_lines` | passed | 0.016s |
| `gutter_width_at_ninety_nine_lines` | passed | 0.016s |
| `gutter_width_at_one_hundred_lines` | passed | 0.016s |
| `gutter_width_at_one_thousand_lines` | passed | 0.015s |
| `gutter_width_at_ten_lines` | passed | 0.015s |
| `index_past_range_renders_empty` | passed | 0.016s |
| `index_zero_returns_all_in_order` | passed | 0.016s |
| `limit_reached_at_custom_one` | passed | 0.016s |
| `limit_reached_at_custom_one_hundred` | passed | 0.016s |
| `limit_reached_at_default` | passed | 0.017s |
| `line_of_only_tabs` | passed | 0.016s |
| `message_containing_backslash` | passed | 0.015s |
| `message_containing_close_curly_brace` | passed | 0.016s |
| `message_containing_open_curly_brace` | passed | 0.017s |
| `message_containing_percent_sign` | passed | 0.016s |
| `message_with_newline` | passed | 0.015s |
| `middle_index_renders_later_errors_only` | passed | 0.015s |
| `mixed_tabs_and_spaces_before_span` | passed | 0.016s |
| `multi_byte_char_in_span` | passed | 0.016s |
| `multi_char_span_gives_caret_plus_tildes` | passed | 0.015s |
| `note_appears_after_its_parent_with_label` | passed | 0.016s |
| `note_in_different_file` | passed | 0.015s |
| `note_severity_is_not_error` | passed | 0.015s |
| `note_with_zero_width_span` | passed | 0.015s |
| `notes_do_not_count_towards_limit` | passed | 0.017s |
| `one_char_span_gives_one_caret` | passed | 0.016s |
| `order_preserved_over_one_hundred_emissions` | passed | 0.016s |
| `render_error_label` | passed | 0.016s |
| `render_header_format` | passed | 0.017s |
| `render_note_label` | passed | 0.017s |
| `render_warning_label` | passed | 0.017s |
| `rendering_twice_gives_identical_text` | passed | 0.017s |
| `source_containing_null_byte` | passed | 0.016s |
| `span_at_exact_end_of_file_with_newline` | passed | 0.016s |
| `span_at_exact_end_of_file_without_newline` | passed | 0.016s |
| `span_at_exact_start_and_end_of_line` | passed | 0.016s |
| `span_covering_whole_line` | passed | 0.017s |
| `span_crossing_two_lines_clamped_to_first` | passed | 0.017s |
| `span_on_empty_line` | passed | 0.017s |
| `span_on_line_of_only_whitespace` | passed | 0.017s |
| `span_starting_on_continuation_byte` | passed | 0.022s |
| `span_with_end_beyond_line_is_clamped` | passed | 0.026s |
| `tab_as_first_character` | passed | 0.027s |
| `tab_before_span_aligns_caret` | passed | 0.018s |
| `tab_inside_span_widens_tildes` | passed | 0.027s |
| `ten_thousand_character_message` | passed | 0.025s |
| `three_byte_char_before_span` | passed | 0.025s |
| `two_byte_char_before_span` | passed | 0.025s |
| `two_notes_in_order` | passed | 0.019s |
| `warning_does_not_set_has_errors` | passed | 0.019s |
| `warnings_do_not_count_towards_limit` | passed | 0.019s |
| `zero_diagnostics_renders_empty` | passed | 0.018s |
| `zero_width_at_end_puts_caret_one_past_last_column` | passed | 0.017s |
| `zero_width_at_start_of_file` | passed | 0.016s |
| `zero_width_in_middle_gives_one_caret` | passed | 0.017s |

</details>

<details><summary><b>emitter</b>: 4 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `add` | passed | 0.115s |
| `hello` | passed | 0.014s |
| `negate` | passed | 0.119s |
| `subtract` | passed | 0.116s |

</details>

<details><summary><b>lexer</b>: 169 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `_return_counted_as_identifier` | passed | 0.010s |
| `a_plus_b_minus_c` | passed | 0.123s |
| `a_slash_b_three_tokens` | passed | 0.012s |
| `add` | passed | 0.127s |
| `assign_token` | passed | 0.013s |
| `bom_positions` | passed | 0.124s |
| `code_followed_by_double_slash_on_same_line` | passed | 0.127s |
| `comma_token` | passed | 0.011s |
| `comment_as_last_line_of_file_without_newline` | passed | 0.011s |
| `comment_containing_backslash` | passed | 0.011s |
| `comment_containing_non_ascii` | passed | 0.010s |
| `comment_containing_null_byte` | passed | 0.011s |
| `comment_containing_quotes` | passed | 0.012s |
| `comment_ending_at_crlf` | passed | 0.014s |
| `comment_ending_at_newline` | passed | 0.017s |
| `consecutive_unknowns_give_one_error_each` | passed | 0.016s |
| `crlf_positions` | passed | 0.016s |
| `double_assign_tokens` | passed | 0.016s |
| `double_slash_alone` | passed | 0.015s |
| `double_slash_at_end_of_file_without_newline` | passed | 0.017s |
| `double_slash_inside_string_is_not_comment` | passed | 0.016s |
| `double_slash_with_code_on_next_line` | passed | 0.016s |
| `dump_assign_name` | passed | 0.016s |
| `dump_comma_name` | passed | 0.018s |
| `dump_eof_name` | passed | 0.015s |
| `dump_error_name` | passed | 0.016s |
| `dump_identifier_name` | passed | 0.016s |
| `dump_int_literal_name` | passed | 0.016s |
| `dump_kw_last_status_name` | passed | 0.015s |
| `dump_kw_return_name` | passed | 0.016s |
| `dump_kw_void_name` | passed | 0.016s |
| `dump_left_brace_name` | passed | 0.016s |
| `dump_left_paren_name` | passed | 0.016s |
| `dump_minus_name` | passed | 0.015s |
| `dump_plus_name` | passed | 0.016s |
| `dump_positions_one_based` | passed | 0.016s |
| `dump_right_brace_name` | passed | 0.016s |
| `dump_right_paren_name` | passed | 0.016s |
| `dump_semicolon_name` | passed | 0.016s |
| `dump_slash_name` | passed | 0.016s |
| `dump_star_name` | passed | 0.016s |
| `dump_string_literal_name` | passed | 0.016s |
| `empty_file_dump` | passed | 0.015s |
| `empty_source` | passed | 0.014s |
| `eof_after_trailing_newline` | passed | 0.017s |
| `eof_without_trailing_newline` | passed | 0.016s |
| `f_a_comma_b` | passed | 0.016s |
| `f_call_with_two_string_literals` | passed | 0.114s |
| `hello` | passed | 0.121s |
| `identifier_A` | passed | 0.014s |
| `identifier_a1` | passed | 0.013s |
| `identifier_abc` | passed | 0.011s |
| `identifier_double_underscore` | passed | 0.012s |
| `identifier_ten_thousand_chars` | passed | 0.114s |
| `identifier_underscore` | passed | 0.011s |
| `identifier_x1` | passed | 0.010s |
| `integer_before_comma` | passed | 0.112s |
| `integer_before_left_paren` | passed | 0.114s |
| `integer_before_right_paren` | passed | 0.126s |
| `integer_before_semicolon` | passed | 0.118s |
| `integer_literal_0` | passed | 0.011s |
| `integer_literal_0007` | passed | 0.011s |
| `integer_literal_007` | passed | 0.010s |
| `integer_literal_1234567890` | passed | 0.011s |
| `integer_literal_7` | passed | 0.012s |
| `integer_literal_error_0b1` | passed | 0.012s |
| `integer_literal_error_0x10` | passed | 0.113s |
| `integer_literal_error_1__` | passed | 0.112s |
| `integer_literal_error_1_000` | passed | 0.113s |
| `integer_literal_error_12abc` | passed | 0.112s |
| `integer_literal_error_1a` | passed | 0.114s |
| `integer_literal_with_period_in_middle` | passed | 0.122s |
| `integer_literal_with_twenty_digits` | passed | 0.011s |
| `keyword_LastStatus` | passed | 0.012s |
| `keyword_return` | passed | 0.012s |
| `keyword_void` | passed | 0.011s |
| `lastStatus_counted_as_identifier` | passed | 0.012s |
| `Laststatus_counted_as_identifier` | passed | 0.011s |
| `left_brace_token` | passed | 0.012s |
| `left_paren_token` | passed | 0.011s |
| `line_and_column_after_multi_byte_char` | passed | 0.012s |
| `line_and_column_after_tab` | passed | 0.012s |
| `line_and_column_for_several_lines` | passed | 0.113s |
| `lone_continuation_byte` | passed | 0.011s |
| `lone_quote_at_end_of_file` | passed | 0.111s |
| `max_byte` | passed | 0.010s |
| `minus_pointer_tokens` | passed | 0.112s |
| `minus_token` | passed | 0.011s |
| `mixed_whitespace_source` | passed | 0.010s |
| `negate` | passed | 0.112s |
| `negative_integer_is_two_tokens` | passed | 0.125s |
| `newlines_only_source` | passed | 0.011s |
| `null_byte` | passed | 0.011s |
| `one_div_two_is_three_tokens` | passed | 0.012s |
| `one_hundred_thousand_consecutive_comment_lines` | passed | 0.114s |
| `one_hundred_thousand_tokens` | passed | 1.488s |
| `one_mb_identifier` | passed | 0.119s |
| `one_minus_two_is_three_tokens` | passed | 0.127s |
| `one_plus_two_is_three_tokens` | passed | 0.014s |
| `one_times_two_is_three_tokens` | passed | 0.014s |
| `plus_assign_tokens` | passed | 0.013s |
| `plus_token` | passed | 0.014s |
| `quadruple_slash` | passed | 0.013s |
| `quote_abc_at_end_of_file` | passed | 0.013s |
| `return__counted_as_identifier` | passed | 0.013s |
| `RETURN_counted_as_identifier` | passed | 0.010s |
| `Return_counted_as_identifier` | passed | 0.010s |
| `return_followed_by_semicolon` | passed | 0.013s |
| `return_inside_comment_is_not_keyword` | passed | 0.013s |
| `return_inside_string_is_not_keyword` | passed | 0.013s |
| `return_with_parentheses` | passed | 0.015s |
| `returned_counted_as_identifier` | passed | 0.014s |
| `right_brace_token` | passed | 0.015s |
| `right_paren_token` | passed | 0.016s |
| `semicolon_in_braces` | passed | 0.015s |
| `semicolon_token` | passed | 0.015s |
| `slash_star_tokens` | passed | 0.015s |
| `slash_token` | passed | 0.015s |
| `spaces_only_source` | passed | 0.016s |
| `star_token` | passed | 0.016s |
| `string_literal_abc` | passed | 0.016s |
| `string_literal_abc_backslash_at_end_of_file` | passed | 0.015s |
| `string_literal_abc_backslash_newline` | passed | 0.016s |
| `string_literal_empty` | passed | 0.015s |
| `string_literal_escaped_backslash_ends_at_second_quote` | passed | 0.016s |
| `string_literal_plus_string_literal` | passed | 0.015s |
| `string_literal_unterminated_crlf` | passed | 0.017s |
| `string_literal_unterminated_followed_by_line_of_code` | passed | 0.015s |
| `string_literal_with_backslash_and_quote_ends_at_third_quote` | passed | 0.016s |
| `string_literal_with_escaped_backslash` | passed | 0.016s |
| `string_literal_with_escaped_n` | passed | 0.016s |
| `string_literal_with_escaped_q` | passed | 0.016s |
| `string_literal_with_escaped_quote` | passed | 0.015s |
| `string_literal_with_escaped_t` | passed | 0.015s |
| `string_literal_with_non_ascii` | passed | 0.016s |
| `string_literal_with_null_byte` | passed | 0.015s |
| `string_literal_with_space` | passed | 0.016s |
| `string_literal_with_tab` | passed | 0.016s |
| `string_literal_with_ten_thousand_chars` | passed | 0.115s |
| `subtract` | passed | 0.123s |
| `tabs_only_source` | passed | 0.012s |
| `token_lexes_correctly_after_error` | passed | 0.113s |
| `triple_slash` | passed | 0.014s |
| `truncated_lead_byte` | passed | 0.016s |
| `two_slashes_with_space_are_two_slashes` | passed | 0.016s |
| `two_string_literal_tokens` | passed | 0.016s |
| `unknown_char_ampersand` | passed | 0.016s |
| `unknown_char_apostrophe` | passed | 0.016s |
| `unknown_char_at` | passed | 0.016s |
| `unknown_char_backslash` | passed | 0.015s |
| `unknown_char_backtick` | passed | 0.015s |
| `unknown_char_between_valid_tokens` | passed | 0.016s |
| `unknown_char_caret` | passed | 0.015s |
| `unknown_char_colon` | passed | 0.016s |
| `unknown_char_dollar` | passed | 0.015s |
| `unknown_char_exclamation` | passed | 0.015s |
| `unknown_char_hashtag` | passed | 0.016s |
| `unknown_char_left_bracket` | passed | 0.016s |
| `unknown_char_left_chevron` | passed | 0.016s |
| `unknown_char_period` | passed | 0.016s |
| `unknown_char_pipe` | passed | 0.016s |
| `unknown_char_question` | passed | 0.018s |
| `unknown_char_right_bracket` | passed | 0.022s |
| `unknown_char_right_chevron` | passed | 0.025s |
| `unknown_char_tilde` | passed | 0.023s |
| `unknown_three_byte_char_is_one_error` | passed | 0.020s |
| `unknown_two_byte_char_is_one_error` | passed | 0.019s |
| `voi_counted_as_identifier` | passed | 0.020s |
| `voided_counted_as_identifier` | passed | 0.017s |

</details>

<details><summary><b>names</b>: 24 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `differing_case` | passed | 0.016s |
| `differing_prefix` | passed | 0.015s |
| `differing_suffix` | passed | 0.016s |
| `intern_1k_times_returns_same_pointer` | passed | 0.016s |
| `intern_by_span_equals_intern_by_string` | passed | 0.016s |
| `intern_by_span_equals_string` | passed | 0.015s |
| `intern_dangling_key` | passed | 0.015s |
| `intern_dangling_key_40` | passed | 0.015s |
| `intern_embedded_null` | passed | 0.015s |
| `intern_empty` | passed | 0.015s |
| `intern_empty_then_nonempty` | passed | 0.015s |
| `intern_length_1` | passed | 0.015s |
| `intern_length_10k` | passed | 0.016s |
| `intern_length_15` | passed | 0.015s |
| `intern_length_16` | passed | 0.015s |
| `intern_length_17` | passed | 0.015s |
| `intern_length_40` | passed | 0.015s |
| `rehash_pointer_remains_valid` | passed | 0.120s |
| `rehash_recheck_ids` | passed | 0.131s |
| `returned_view_valid_after_names_destroyed` | passed | 0.014s |
| `two_entries_different_text` | passed | 0.012s |
| `two_entries_same_text` | passed | 0.011s |
| `two_names_on_one_arena` | passed | 0.011s |
| `zero_width_span_equals_empty_string` | passed | 0.011s |

</details>

<details><summary><b>parser</b>: 102 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `a_b_call_stmt` | passed | 0.124s |
| `a_b_declaration` | passed | 0.114s |
| `a_expression_stmt` | passed | 0.126s |
| `add` | passed | 0.115s |
| `call_expr` | passed | 0.012s |
| `call_missing_close_paren` | passed | 0.113s |
| `call_missing_comma` | passed | 0.125s |
| `call_missing_first_arg` | passed | 0.118s |
| `call_missing_second_arg` | passed | 0.120s |
| `call_nested` | passed | 0.114s |
| `call_no_args` | passed | 0.116s |
| `call_three_args` | passed | 0.125s |
| `comment_only` | passed | 0.012s |
| `comments_between_tokens` | passed | 0.124s |
| `double_close_brace` | passed | 0.119s |
| `double_divide` | passed | 0.124s |
| `double_minus` | passed | 0.114s |
| `double_minus_grouped` | passed | 0.113s |
| `double_plus` | passed | 0.113s |
| `double_plus_grouped` | passed | 0.121s |
| `empty_block` | passed | 0.121s |
| `empty_main` | passed | 0.113s |
| `empty_source` | passed | 0.012s |
| `empty_source_gives_empty_program` | passed | 0.011s |
| `errors_in_two_funcs` | passed | 0.113s |
| `expr_at_max_depth` | passed | 0.113s |
| `expr_one_above_max_depth` | passed | 0.114s |
| `expr_one_below_max_depth` | passed | 0.120s |
| `exprs_as_args` | passed | 0.114s |
| `fifty_thousand_term_chain` | passed | 0.124s |
| `func_decl_comma_only` | passed | 0.115s |
| `func_decl_missing_comma` | passed | 0.126s |
| `func_decl_missing_param_name` | passed | 0.127s |
| `func_decl_missing_second_param` | passed | 0.115s |
| `func_decl_no_body` | passed | 0.120s |
| `func_decl_no_close_paren` | passed | 0.126s |
| `func_decl_no_name` | passed | 0.114s |
| `func_decl_no_paren` | passed | 0.122s |
| `func_decl_semicolon` | passed | 0.126s |
| `hello` | passed | 0.112s |
| `literal_in_paren` | passed | 0.120s |
| `minus_divide` | passed | 0.124s |
| `minus_negative` | passed | 0.125s |
| `minus_negative_literal` | passed | 0.123s |
| `minus_plus` | passed | 0.125s |
| `name_in_paren` | passed | 0.125s |
| `negate` | passed | 0.113s |
| `negative_call` | passed | 0.124s |
| `negative_plus` | passed | 0.113s |
| `negative_plus_grouped` | passed | 0.114s |
| `negative_times` | passed | 0.120s |
| `one_hundred_errors_before_func` | passed | 0.011s |
| `one_hundred_independent_errors` | passed | 0.113s |
| `one_thousand_stmts_in_block` | passed | 0.115s |
| `open_brace_at_end_of_file` | passed | 0.118s |
| `open_brace_before_func` | passed | 0.125s |
| `param_list_none` | passed | 0.012s |
| `param_list_one` | passed | 0.011s |
| `param_list_twenty` | passed | 0.116s |
| `plus_minus` | passed | 0.112s |
| `plus_times` | passed | 0.125s |
| `plus_unknown_char` | passed | 0.125s |
| `return_close_paren` | passed | 0.125s |
| `return_expr` | passed | 0.112s |
| `return_expr_brace` | passed | 0.127s |
| `return_half_expr` | passed | 0.126s |
| `return_literal_brace` | passed | 0.114s |
| `return_missing_close_paren` | passed | 0.114s |
| `return_name` | passed | 0.114s |
| `return_none` | passed | 0.112s |
| `return_paren` | passed | 0.122s |
| `return_value` | passed | 0.113s |
| `stray_assign` | passed | 0.115s |
| `stray_brace` | passed | 0.112s |
| `stray_brace_between_funcs` | passed | 0.112s |
| `stray_integer` | passed | 0.119s |
| `stray_paren` | passed | 0.113s |
| `stray_paren_in_block` | passed | 0.112s |
| `stray_return` | passed | 0.124s |
| `stray_semicolon` | passed | 0.114s |
| `stray_string` | passed | 0.113s |
| `subtract` | passed | 0.120s |
| `ten_thousand_open_parens` | passed | 0.115s |
| `three_functions` | passed | 0.124s |
| `three_missing_semicolons` | passed | 0.128s |
| `three_name_stmt` | passed | 0.126s |
| `times_plus` | passed | 0.113s |
| `type_named_like_kw_prefix` | passed | 0.114s |
| `unary_minus_double` | passed | 0.125s |
| `unary_minus_single` | passed | 0.126s |
| `valid_after_missing_semicolon` | passed | 0.112s |
| `var_decl_binary` | passed | 0.112s |
| `var_decl_call` | passed | 0.126s |
| `var_decl_empty` | passed | 0.126s |
| `var_decl_literal` | passed | 0.113s |
| `var_decl_name` | passed | 0.120s |
| `var_decl_no_assign` | passed | 0.018s |
| `var_decl_no_assign_empty` | passed | 0.015s |
| `var_decl_no_name` | passed | 0.015s |
| `var_decl_paren` | passed | 0.021s |
| `var_decl_string` | passed | 0.020s |
| `whitespace_only` | passed | 0.020s |

</details>

<details><summary><b>pipeline</b>: 34 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `ast_dump_before_stage_requested` | passed | 0.017s |
| `can_check_before_stages_run_false` | passed | 0.017s |
| `can_check_before_stages_run_true` | passed | 0.017s |
| `can_emit_before_stages_run` | passed | 0.016s |
| `check_without_earlier_calls` | passed | 0.016s |
| `checker_error` | passed | 0.016s |
| `checker_twice_same_diagnostic_count` | passed | 0.017s |
| `custom_display_name` | passed | 0.017s |
| `default_display_name` | passed | 0.017s |
| `destroyed_after_full_run` | passed | 0.017s |
| `display_name_with_non_ascii` | passed | 0.017s |
| `display_name_with_path_separator` | passed | 0.017s |
| `empty_source` | passed | 0.023s |
| `get_il_before_stage_requested` | passed | 0.024s |
| `get_il_when_refused` | passed | 0.024s |
| `il_twice_data_pointer` | passed | 0.022s |
| `il_without_earlier_calls` | passed | 0.023s |
| `large_source_1MB` | passed | 0.331s |
| `lexer_error` | passed | 0.020s |
| `lexer_error_in_valid_program` | passed | 0.018s |
| `parser_error` | passed | 0.022s |
| `program_twice_same_pointer` | passed | 0.022s |
| `program_without_earlier_calls` | passed | 0.022s |
| `refused_check_called_twice` | passed | 0.021s |
| `refused_emit_called_twice` | passed | 0.022s |
| `source_containing_null_byte` | passed | 0.018s |
| `source_with_bom` | passed | 0.014s |
| `symbol_dump_before_stage_requested` | passed | 0.015s |
| `symbol_dump_with_parser_error` | passed | 0.016s |
| `token_dump_before_stage_requested` | passed | 0.016s |
| `token_dump_twice_same_string` | passed | 0.015s |
| `tokens_twice_same_address` | passed | 0.016s |
| `two_pipelines_different_sources` | passed | 0.016s |
| `two_pipelines_same_source` | passed | 0.016s |

</details>

<details><summary><b>scopes</b>: 19 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `declare_then_lookup` | passed | 0.017s |
| `first_declare_returns_null` | passed | 0.026s |
| `guard_pops_on_early_return` | passed | 0.020s |
| `guard_pushes_and_pops` | passed | 0.021s |
| `inner_declaration_shadows_outer` | passed | 0.022s |
| `lookup_after_all_popped_returns_null` | passed | 0.019s |
| `lookup_finds_name_five_levels_up` | passed | 0.022s |
| `lookup_finds_name_ten_levels_up` | passed | 0.014s |
| `lookup_finds_name_three_levels_up` | passed | 0.015s |
| `lookup_with_empty_stack` | passed | 0.015s |
| `never_declared_lookup` | passed | 0.015s |
| `one_thousand_nested_scopes` | passed | 0.119s |
| `returned_symbol_is_exact` | passed | 0.016s |
| `same_name_in_different_scopes` | passed | 0.015s |
| `second_declaration_returns_first_symbol` | passed | 0.013s |
| `second_scope_does_not_see_first_scope_names` | passed | 0.013s |
| `shadowing_resolves_to_innermost` | passed | 0.012s |
| `sibling_scopes_leave_depth_unchanged` | passed | 0.118s |
| `ten_thousand_names_in_one_scope` | passed | 0.123s |

</details>

<details><summary><b>selftest</b>: 11 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `abort_call` | passed | 0.016s |
| `division_by_zero` | passed | 0.033s |
| `failing_assert` | passed | 0.016s |
| `failing_check` | passed | 0.016s |
| `hang_blocked` | passed | 1.075s |
| `hang_busy` | passed | 1.047s |
| `invalid_parameter` | passed | 0.016s |
| `no_timeout_flag` | passed | 1.521s |
| `null_dereference` | passed | 0.032s |
| `slow_but_ok` | passed | 1.572s |
| `stack_overflow` | passed | 0.033s |

</details>

<details><summary><b>source_map</b>: 36 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `bom_in_middle` | passed | 0.012s |
| `carriage_return_belongs_to_previous_line` | passed | 0.011s |
| `carriage_return_line_starts` | passed | 0.012s |
| `column_after_three_byte_char` | passed | 0.014s |
| `column_after_two_byte_char` | passed | 0.015s |
| `each_line_comes_back_without_terminator` | passed | 0.017s |
| `empty_file_has_one_line` | passed | 0.016s |
| `empty_file_preserved` | passed | 0.017s |
| `empty_line_returns_empty_view` | passed | 0.017s |
| `file_ids_and_data` | passed | 0.016s |
| `file_with_non_ascii_preserved` | passed | 0.016s |
| `last_line_without_newline_returned_in_full` | passed | 0.016s |
| `leading_bom_stripped` | passed | 0.016s |
| `line_containing_null_returned_with_full_length` | passed | 0.016s |
| `line_with_only_spaces_keeps_spaces` | passed | 0.016s |
| `locate_at_end_of_line` | passed | 0.016s |
| `locate_at_line_start` | passed | 0.016s |
| `locate_at_newline` | passed | 0.016s |
| `locate_one_byte_into_line` | passed | 0.016s |
| `locate_only_newlines` | passed | 0.015s |
| `locate_size_with_newline` | passed | 0.015s |
| `locate_size_without_newline` | passed | 0.015s |
| `lone_carriage_return_is_not_line_break` | passed | 0.015s |
| `middle_carriage_return_kept` | passed | 0.017s |
| `one_hundred_thousand_char_line` | passed | 0.119s |
| `only_bom_becomes_empty` | passed | 0.015s |
| `partial_bom_not_stripped` | passed | 0.017s |
| `path_and_text_unchanged` | passed | 0.015s |
| `path_with_non_ascii_preserved` | passed | 0.015s |
| `path_with_separators_preserved` | passed | 0.015s |
| `single_line_with_no_newline` | passed | 0.015s |
| `tab_is_one_column` | passed | 0.015s |
| `ten_thousand_lines_line_starts` | passed | 0.123s |
| `trailing_carriage_return_trimmed` | passed | 0.015s |
| `two_boms_at_start` | passed | 0.014s |
| `view_remains_valid_after_adding_files` | passed | 0.013s |

</details>

<details><summary><b>text_diff</b>: 51 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `carriage_return_in_actual` | passed | 0.012s |
| `carriage_return_in_expected` | passed | 0.011s |
| `carriage_return_in_expected_and_actual` | passed | 0.011s |
| `carriage_return_in_expected_and_newline_in_expected_and_actual` | passed | 0.012s |
| `curly_braces_in_expected_and_actual` | passed | 0.012s |
| `curly_braces_in_expected_and_actual_and_mismatch` | passed | 0.011s |
| `e_with_diacritic_in_expected` | passed | 0.012s |
| `e_with_diacritic_in_expected_and_actual` | passed | 0.013s |
| `empty_expected` | passed | 0.013s |
| `empty_expected_and_actual` | passed | 0.014s |
| `extra_line_in_actual` | passed | 0.013s |
| `extra_line_in_expected` | passed | 0.013s |
| `fail_message_reused_for_match` | passed | 0.015s |
| `fail_message_reused_for_same_check` | passed | 0.013s |
| `final_newline_in_actual` | passed | 0.013s |
| `final_newline_in_empty_expected_and_empty_actual` | passed | 0.014s |
| `final_newline_in_expected` | passed | 0.015s |
| `final_newline_in_expected_and_actual` | passed | 0.017s |
| `final_newline_in_expected_and_actual_and_trailing_space_in_actual_and_mismatch` | passed | 0.021s |
| `long_line_last_char_mismatch` | passed | 0.016s |
| `middle_carriage_return_in_expected` | passed | 0.018s |
| `null_byte_in_expected_and_actual` | passed | 0.016s |
| `null_byte_in_expected_and_actual_and_mismatch` | passed | 0.022s |
| `one_hundred_thousand_characters_last_mismatch` | passed | 0.123s |
| `one_line_trailing_tab_in_actual` | passed | 0.020s |
| `only_newlines_in_expected_and_actual` | passed | 0.020s |
| `prefilled_message_for_match` | passed | 0.014s |
| `ten_thousand_lines_last_line_mismatch` | passed | 0.116s |
| `ten_thousand_lines_matching` | passed | 0.131s |
| `three_lines_second_line_mismatch` | passed | 0.011s |
| `three_lines_second_line_only_space_in_expected_and_actual` | passed | 0.011s |
| `three_lines_second_line_trailing_space_in_expected_and_actual` | passed | 0.014s |
| `three_lines_third_line_mismatch` | passed | 0.012s |
| `trailing_carriage_return_in_expected` | passed | 0.011s |
| `trailing_space_and_carriage_return_in_expected` | passed | 0.011s |
| `trailing_space_in_actual` | passed | 0.011s |
| `trailing_space_in_expected_and_actual` | passed | 0.012s |
| `trailing_space_in_expected_and_actual_and_final_newline_in_expected` | passed | 0.012s |
| `trailing_space_in_expected_and_mismatch` | passed | 0.013s |
| `two_carriage_returns_in_expected` | passed | 0.013s |
| `two_extra_lines_in_expected` | passed | 0.013s |
| `two_final_newlines_in_expected_and_actual` | passed | 0.016s |
| `two_lines_final_newline_in_actual` | passed | 0.016s |
| `two_lines_first_line_mismatch` | passed | 0.015s |
| `two_lines_first_line_trailing_space_in_actual` | passed | 0.017s |
| `two_lines_first_line_trailing_space_in_expected` | passed | 0.016s |
| `two_lines_first_line_trailing_space_in_expected_and_actual` | passed | 0.016s |
| `two_lines_second_line_trailing_tab_in_actual` | passed | 0.016s |
| `two_lines_with_trailing_spaces_in_expected_and_actual` | passed | 0.015s |
| `two_newlines_in_expected_and_actual` | passed | 0.016s |
| `two_trailing_spaces_in_expected_and_actual` | passed | 0.016s |

</details>

<details><summary><b>types</b>: 27 passed, 0 failed, 0 skipped</summary>

| Test | Result | Time |
|---|---|---|
| `error_and_int_compatible` | passed | 0.017s |
| `error_and_string_compatible` | passed | 0.015s |
| `error_and_void_compatible` | passed | 0.017s |
| `error_compatible_with_error` | passed | 0.015s |
| `error_is_error` | passed | 0.015s |
| `error_kind_matches_name` | passed | 0.019s |
| `error_properties` | passed | 0.015s |
| `error_singleton_identity` | passed | 0.017s |
| `int_and_string_incompatible` | passed | 0.018s |
| `int_and_void_incompatible` | passed | 0.017s |
| `int_compatible_with_int` | passed | 0.017s |
| `int_is_not_error` | passed | 0.015s |
| `int_kind_matches_name` | passed | 0.016s |
| `int_properties` | passed | 0.018s |
| `int_singleton_identity` | passed | 0.017s |
| `string_and_void_incompatible` | passed | 0.017s |
| `string_compatible_with_string` | passed | 0.016s |
| `string_is_not_error` | passed | 0.016s |
| `string_kind_matches_name` | passed | 0.016s |
| `string_properties` | passed | 0.016s |
| `string_singleton_identity` | passed | 0.016s |
| `type_pointers_all_unique` | passed | 0.016s |
| `void_compatible_with_void` | passed | 0.016s |
| `void_is_not_error` | passed | 0.016s |
| `void_kind_matches_name` | passed | 0.016s |
| `void_properties` | passed | 0.016s |
| `void_singleton_identity` | passed | 0.016s |

</details>

