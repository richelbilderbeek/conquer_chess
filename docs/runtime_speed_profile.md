<!-- markdownlint-disable MD013 MD033 -->
<!-- This page is created by scripts/create_runtime_speed_profile_page.py: do not edit it -->

# Run-time speed profile

This page shows where the game spends its time while it is played.
It is created by the script that builds the website,
which plays a random game of 8123 frames with a release build of the game,
without graphics.

## How long a frame takes

| Frame   | Time (ms) |
|---------|-----------|
| Average | 0.2942 |
| Median  | 0.2969 |
| Slowest | 1.5535 |

## Flame graph

This flame graph shows where the time is spent:
each bar is a function, with the functions it calls above it.
The wider a bar, the more time is spent in that function and the functions it calls.
Hover over a bar to see its full name.
It is created from the call graph measured by [gprof](https://sourceware.org/binutils/docs/gprof/),
which assumes that each call to a function takes an equal amount of time.
Functions that take less than 0.5% of the time are not shown.

<svg viewBox="0 0 1000 324" style="max-width: 100%; height: auto;" xmlns="http://www.w3.org/2000/svg">
<g><title>main (95.2%)</title><rect x="0.0" y="306" width="952.4" height="17" fill="hsl(49, 85%, 60%)"/><text x="3.0" y="319" font-size="12" font-family="monospace">main (95.2%)</text></g>
<g><title>get_runtime_speed_profile (95.2%)</title><rect x="0.0" y="288" width="952.4" height="17" fill="hsl(36, 85%, 60%)"/><text x="3.0" y="301" font-size="12" font-family="monospace">get_runtime_speed_profile (95.2%)</text></g>
<g><title>measure_frame_durations (95.2%)</title><rect x="0.0" y="270" width="952.4" height="17" fill="hsl(17, 85%, 60%)"/><text x="3.0" y="283" font-size="12" font-family="monospace">measure_frame_durations (95.2%)</text></g>
<g><title>do_random_frame (92.9%)</title><rect x="0.0" y="252" width="928.6" height="17" fill="hsl(3, 85%, 60%)"/><text x="3.0" y="265" font-size="12" font-family="monospace">do_random_frame (92.9%)</text></g>
<g><title>game_controller::tick (54.8%)</title><rect x="0.0" y="234" width="547.6" height="17" fill="hsl(28, 85%, 60%)"/><text x="3.0" y="247" font-size="12" font-family="monospace">game_controller::tick (54.8%)</text></g>
<g><title>game::tick (54.8%)</title><rect x="0.0" y="216" width="547.6" height="17" fill="hsl(40, 85%, 60%)"/><text x="3.0" y="229" font-size="12" font-family="monospace">game::tick (54.8%)</text></g>
<g><title>game::tick_impl (54.8%)</title><rect x="0.0" y="198" width="547.6" height="17" fill="hsl(23, 85%, 60%)"/><text x="3.0" y="211" font-size="12" font-family="monospace">game::tick_impl (54.8%)</text></g>
<g><title>game::check_if_there_is_a_winner (53.3%)</title><rect x="0.0" y="180" width="533.2" height="17" fill="hsl(1, 85%, 60%)"/><text x="3.0" y="193" font-size="12" font-family="monospace">game::check_if_there_is_a_winner (53.3%)</text></g>
<g><title>is_checkmate (53.3%)</title><rect x="0.0" y="162" width="533.2" height="17" fill="hsl(27, 85%, 60%)"/><text x="3.0" y="175" font-size="12" font-family="monospace">is_checkmate (53.3%)</text></g>
<g><title>to_fen_str (53.3%)</title><rect x="0.0" y="144" width="533.2" height="17" fill="hsl(43, 85%, 60%)"/><text x="3.0" y="157" font-size="12" font-family="monospace">to_fen_str (53.3%)</text></g>
<g><title>std::back_insert_iterator std::__regex_replace (31.7%)</title><rect x="0.0" y="126" width="317.0" height="17" fill="hsl(23, 85%, 60%)"/><text x="3.0" y="139" font-size="12" font-family="monospace">std::back_insert_iterator std::__regex_repl..</text></g>
<g><title>bool std::__detail::__regex_algo_impl (24.5%)</title><rect x="0.0" y="108" width="245.0" height="17" fill="hsl(26, 85%, 60%)"/><text x="3.0" y="121" font-size="12" font-family="monospace">bool std::__detail::__regex_algo..</text></g>
<g><title>std::__detail::_Executor::_M_dfs (17.3%)</title><rect x="0.0" y="90" width="172.9" height="17" fill="hsl(7, 85%, 60%)"/><text x="3.0" y="103" font-size="12" font-family="monospace">std::__detail::_Execut..</text></g>
<g><title>void std::vector::_M_realloc_insert (2.9%)</title><rect x="172.9" y="90" width="28.8" height="17" fill="hsl(41, 85%, 60%)"/><text x="175.9" y="103" font-size="12" font-family="monospace">vo..</text></g>
<g><title>std::__cxx11::basic_regex::basic_regex (11.5%)</title><rect x="317.0" y="126" width="115.3" height="17" fill="hsl(13, 85%, 60%)"/><text x="320.0" y="139" font-size="12" font-family="monospace">std::__cxx11::..</text></g>
<g><title>std::__cxx11::basic_regex::_M_compile (11.5%)</title><rect x="317.0" y="108" width="115.3" height="17" fill="hsl(5, 85%, 60%)"/><text x="320.0" y="121" font-size="12" font-family="monospace">std::__cxx11::..</text></g>
<g><title>std::__detail::_Compiler::_Compiler (11.5%)</title><rect x="317.0" y="90" width="115.3" height="17" fill="hsl(27, 85%, 60%)"/><text x="320.0" y="103" font-size="12" font-family="monospace">std::__detail:..</text></g>
<g><title>std::__detail::_Compiler::_M_disjunction (8.6%)</title><rect x="317.0" y="72" width="86.5" height="17" fill="hsl(22, 85%, 60%)"/><text x="320.0" y="85" font-size="12" font-family="monospace">std::__det..</text></g>
<g><title>std::__detail::_Compiler::_M_alternative (8.6%)</title><rect x="317.0" y="54" width="86.5" height="17" fill="hsl(18, 85%, 60%)"/><text x="320.0" y="67" font-size="12" font-family="monospace">std::__det..</text></g>
<g><title>std::__detail::_Compiler::_M_quantifier (8.6%)</title><rect x="317.0" y="36" width="86.5" height="17" fill="hsl(34, 85%, 60%)"/><text x="320.0" y="49" font-size="12" font-family="monospace">std::__det..</text></g>
<g><title>std::__detail::_StateSeq::_M_clone (5.8%)</title><rect x="317.0" y="18" width="57.6" height="17" fill="hsl(41, 85%, 60%)"/><text x="320.0" y="31" font-size="12" font-family="monospace">std::_..</text></g>
<g><title>std::_Deque_base::_M_initialize_map (1.4%)</title><rect x="317.0" y="0" width="14.4" height="17" fill="hsl(40, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (1.4%)</title><rect x="331.5" y="0" width="14.4" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>std::__detail::_NFA::_M_insert_dummy (1.4%)</title><rect x="374.7" y="18" width="14.4" height="17" fill="hsl(45, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (1.4%)</title><rect x="374.7" y="0" width="14.4" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>is_piece_at (7.2%)</title><rect x="432.3" y="126" width="72.1" height="17" fill="hsl(3, 85%, 60%)"/><text x="435.3" y="139" font-size="12" font-family="monospace">is_piece..</text></g>
<g><title>operator== (2.9%)</title><rect x="432.3" y="108" width="28.8" height="17" fill="hsl(47, 85%, 60%)"/><text x="435.3" y="121" font-size="12" font-family="monospace">op..</text></g>
<g><title>collect_message_types (1.4%)</title><rect x="533.2" y="180" width="14.4" height="17" fill="hsl(48, 85%, 60%)"/></g>
<g><title>game_controller::apply_user_inputs_to_game (38.1%)</title><rect x="547.6" y="234" width="381.0" height="17" fill="hsl(28, 85%, 60%)"/><text x="550.6" y="247" font-size="12" font-family="monospace">game_controller::apply_user_inputs_to_game (38.1%)</text></g>
<g><title>game::tick (35.7%)</title><rect x="547.6" y="216" width="357.1" height="17" fill="hsl(40, 85%, 60%)"/><text x="550.6" y="229" font-size="12" font-family="monospace">game::tick (35.7%)</text></g>
<g><title>game::tick_impl (35.7%)</title><rect x="547.6" y="198" width="357.1" height="17" fill="hsl(23, 85%, 60%)"/><text x="550.6" y="211" font-size="12" font-family="monospace">game::tick_impl (35.7%)</text></g>
<g><title>game::check_if_there_is_a_winner (34.8%)</title><rect x="547.6" y="180" width="347.7" height="17" fill="hsl(1, 85%, 60%)"/><text x="550.6" y="193" font-size="12" font-family="monospace">game::check_if_there_is_a_winner (34.8%)</text></g>
<g><title>is_checkmate (34.8%)</title><rect x="547.6" y="162" width="347.7" height="17" fill="hsl(27, 85%, 60%)"/><text x="550.6" y="175" font-size="12" font-family="monospace">is_checkmate (34.8%)</text></g>
<g><title>to_fen_str (34.8%)</title><rect x="547.6" y="144" width="347.7" height="17" fill="hsl(43, 85%, 60%)"/><text x="550.6" y="157" font-size="12" font-family="monospace">to_fen_str (34.8%)</text></g>
<g><title>std::back_insert_iterator std::__regex_replace (20.7%)</title><rect x="547.6" y="126" width="206.8" height="17" fill="hsl(23, 85%, 60%)"/><text x="550.6" y="139" font-size="12" font-family="monospace">std::back_insert_iterator s..</text></g>
<g><title>bool std::__detail::__regex_algo_impl (16.0%)</title><rect x="547.6" y="108" width="159.8" height="17" fill="hsl(26, 85%, 60%)"/><text x="550.6" y="121" font-size="12" font-family="monospace">bool std::__detail::..</text></g>
<g><title>std::__detail::_Executor::_M_dfs (11.3%)</title><rect x="547.6" y="90" width="112.8" height="17" fill="hsl(7, 85%, 60%)"/><text x="550.6" y="103" font-size="12" font-family="monospace">std::__detail:..</text></g>
<g><title>void std::vector::_M_realloc_insert (1.9%)</title><rect x="660.4" y="90" width="18.8" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>std::__cxx11::basic_regex::basic_regex (7.5%)</title><rect x="754.4" y="126" width="75.2" height="17" fill="hsl(13, 85%, 60%)"/><text x="757.4" y="139" font-size="12" font-family="monospace">std::__c..</text></g>
<g><title>std::__cxx11::basic_regex::_M_compile (7.5%)</title><rect x="754.4" y="108" width="75.2" height="17" fill="hsl(5, 85%, 60%)"/><text x="757.4" y="121" font-size="12" font-family="monospace">std::__c..</text></g>
<g><title>std::__detail::_Compiler::_Compiler (7.5%)</title><rect x="754.4" y="90" width="75.2" height="17" fill="hsl(27, 85%, 60%)"/><text x="757.4" y="103" font-size="12" font-family="monospace">std::__d..</text></g>
<g><title>std::__detail::_Compiler::_M_disjunction (5.6%)</title><rect x="754.4" y="72" width="56.4" height="17" fill="hsl(22, 85%, 60%)"/><text x="757.4" y="85" font-size="12" font-family="monospace">std::_..</text></g>
<g><title>std::__detail::_Compiler::_M_alternative (5.6%)</title><rect x="754.4" y="54" width="56.4" height="17" fill="hsl(18, 85%, 60%)"/><text x="757.4" y="67" font-size="12" font-family="monospace">std::_..</text></g>
<g><title>std::__detail::_Compiler::_M_quantifier (5.6%)</title><rect x="754.4" y="36" width="56.4" height="17" fill="hsl(34, 85%, 60%)"/><text x="757.4" y="49" font-size="12" font-family="monospace">std::_..</text></g>
<g><title>std::__detail::_StateSeq::_M_clone (3.8%)</title><rect x="754.4" y="18" width="37.6" height="17" fill="hsl(41, 85%, 60%)"/><text x="757.4" y="31" font-size="12" font-family="monospace">std..</text></g>
<g><title>std::_Deque_base::_M_initialize_map (0.9%)</title><rect x="754.4" y="0" width="9.4" height="17" fill="hsl(40, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (0.9%)</title><rect x="763.8" y="0" width="9.4" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>std::__detail::_NFA::_M_insert_dummy (0.9%)</title><rect x="792.0" y="18" width="9.4" height="17" fill="hsl(45, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (0.9%)</title><rect x="792.0" y="0" width="9.4" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>is_piece_at (4.7%)</title><rect x="829.6" y="126" width="47.0" height="17" fill="hsl(3, 85%, 60%)"/><text x="832.6" y="139" font-size="12" font-family="monospace">is_p..</text></g>
<g><title>operator== (1.9%)</title><rect x="829.6" y="108" width="18.8" height="17" fill="hsl(47, 85%, 60%)"/></g>
<g><title>collect_message_types (0.9%)</title><rect x="895.4" y="180" width="9.4" height="17" fill="hsl(48, 85%, 60%)"/></g>
<g><title>game_controller::apply_user_input_to_game (2.4%)</title><rect x="904.8" y="216" width="23.8" height="17" fill="hsl(0, 85%, 60%)"/></g>
<g><title>get_piece_actions (2.4%)</title><rect x="904.8" y="198" width="23.8" height="17" fill="hsl(46, 85%, 60%)"/></g>
<g><title>_init (4.8%)</title><rect x="952.4" y="306" width="47.6" height="17" fill="hsl(10, 85%, 60%)"/><text x="955.4" y="319" font-size="12" font-family="monospace">_ini..</text></g>
</svg>

## History

This plot shows how long a frame takes,
for each commit that changed the run-time speed,
from old (left) to new (right).
The dashed line is the maximum time a frame can take, at 60 frames per second:

[![How long a frame takes per commit](runtime_speed_profiles.png)](runtime_speed_profiles.png)

A commit changed the run-time speed if its average or median frame takes at least 10% longer or shorter
than at the previous commit in the history.
The history, with 1 commits, is stored in [this table](runtime_speed_profiles.csv).
The plot is created by
[`docs/scripts/create_runtime_speed_profile_plot.py`](https://github.com/richelbilderbeek/conquer_chess/blob/main/docs/scripts/create_runtime_speed_profile_plot.py).

## Where the time is spent

These are the 20 functions in which the game spends the most time,
as measured by [gprof](https://sourceware.org/binutils/docs/gprof/):

| % time | Self (s) | Calls | Function |
|--------|----------|-------|----------|
| 28.57 | 0.12 | 12388372 | `std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::__cxx11::regex_traits<char>, true>::_M_dfs(std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::__cxx11::regex_traits<char>, true>::_Match_mode, long)` |
| 11.90 | 0.05 | 211536 | `std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > std::__regex_replace<std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__cxx11::regex_traits<char>, char>(std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__cxx11::basic_regex<char, std::__cxx11::regex_traits<char> > const&, char const*, unsigned long, std::regex_constants::match_flag_type)` |
| 7.14 | 0.03 | 1702156 | `is_piece_at(std::vector<piece, std::allocator<piece> > const&, square const&)` |
| 7.14 | 0.03 | 951912 | `std::__detail::_StateSeq<std::__cxx11::regex_traits<char> >::_M_clone()` |
| 7.14 | 0.03 | 565658 | `bool std::__detail::__regex_algo_impl<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, char, std::__cxx11::regex_traits<char> >(__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__cxx11::match_results<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >&, std::__cxx11::basic_regex<char, std::__cxx11::regex_traits<char> > const&, std::regex_constants::match_flag_type, std::__detail::_RegexExecutorPolicy, bool)` |
| 4.76 | 0.02 | 49962326 | `operator==(square const&, square const&)` |
| 4.76 | 0.02 | 12823476 | `void std::vector<chess_color, std::allocator<chess_color> >::_M_realloc_insert<chess_color const&>(__gnu_cxx::__normal_iterator<chess_color*, std::vector<chess_color, std::allocator<chess_color> > >, chess_color const&)` |
| 4.76 | 0.02 | 1031238 | `void std::vector<std::__detail::_State<char>, std::allocator<std::__detail::_State<char> > >::_M_realloc_insert<std::__detail::_State<char> >(__gnu_cxx::__normal_iterator<std::__detail::_State<char>*, std::vector<std::__detail::_State<char>, std::allocator<std::__detail::_State<char> > > >, std::__detail::_State<char>&&)` |
| 4.76 | 0.02 | 26442 | `to_fen_str(std::vector<piece, std::allocator<piece> > const&, chess_color, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, int, int)` |
| 4.76 | 0.02 |  | `_init` |
| 2.38 | 0.01 | 1163448 | `std::_Deque_base<long, std::allocator<long> >::_M_initialize_map(unsigned long)` |
| 2.38 | 0.01 | 423072 | `std::__detail::_Compiler<std::__cxx11::regex_traits<char> >::_M_quantifier()` |
| 2.38 | 0.01 | 211536 | `std::__detail::_Compiler<std::__cxx11::regex_traits<char> >::_Compiler(char const*, char const*, std::locale const&, std::regex_constants::syntax_option_type)` |
| 2.38 | 0.01 | 89097 | `piece::piece(piece const&)` |
| 2.38 | 0.01 | 13220 | `collect_message_types(game const&)` |
| 2.38 | 0.01 | 1 | `measure_frame_durations(int, unsigned int)` |
| 0.00 | 0.00 | 19470888 | `std::_Function_handler<bool (char), std::__detail::_CharMatcher<std::__cxx11::regex_traits<char>, false, false> >::_M_invoke(std::_Any_data const&, char&&)` |
| 0.00 | 0.00 | 2115360 | `std::_Function_handler<bool (char), std::__detail::_CharMatcher<std::__cxx11::regex_traits<char>, false, false> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)` |
| 0.00 | 0.00 | 1692714 | `square::square(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)` |
| 0.00 | 0.00 | 1692288 | `get_from(fen_string const&, pgn_move_string const&)` |

## Call graph

This call graph shows the functions that take at least 2% of the time,
as created by [gprof2dot](https://github.com/jrfonseca/gprof2dot).
Each function shows the percentage of time spent in it and in the functions it calls,
the percentage of time spent in itself (in brackets) and how often it is called.

<svg style="max-width: 100%; height: auto;"
 viewBox="0.00 0.00 860.00 1624.00" xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink">
<g id="graph0" class="graph" transform="scale(1 1) rotate(0) translate(4 1620)">
<title>%3</title>
<g id="a_graph0"><a xlink:title=" ">
<polygon fill="white" stroke="transparent" points="-4,4 -4,-1620 856,-1620 856,4 -4,4"/>
</a>
</g>
<g id="node1" class="node">
<title>1</title>
<polygon fill="#f83001" stroke="#f83001" points="678,-1610.5 628,-1610.5 628,-1569.5 678,-1569.5 678,-1610.5"/>
<text text-anchor="middle" x="653" y="-1598.5" font-family="Arial" font-size="10.00" fill="#ffffff">main</text>
<text text-anchor="middle" x="653" y="-1587.5" font-family="Arial" font-size="10.00" fill="#ffffff">95.24%</text>
<text text-anchor="middle" x="653" y="-1576.5" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
</g>
<g id="node2" class="node">
<title>3</title>
<polygon fill="#f83001" stroke="#f83001" points="718.5,-1524 587.5,-1524 587.5,-1472 718.5,-1472 718.5,-1524"/>
<text text-anchor="middle" x="653" y="-1512" font-family="Arial" font-size="10.00" fill="#ffffff">get_runtime_speed_profile</text>
<text text-anchor="middle" x="653" y="-1501" font-family="Arial" font-size="10.00" fill="#ffffff">95.24%</text>
<text text-anchor="middle" x="653" y="-1490" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="653" y="-1479" font-family="Arial" font-size="10.00" fill="#ffffff">1×</text>
</g>
<g id="edge1" class="edge">
<title>1&#45;&gt;3</title>
<path fill="none" stroke="#f83001" stroke-width="3.81" d="M653,-1569.47C653,-1559.24 653,-1546.38 653,-1534.46"/>
<polygon fill="#f83001" stroke="#f83001" stroke-width="3.81" points="656.43,-1534.11 653,-1524.31 649.57,-1534.11 656.43,-1534.11"/>
<text text-anchor="middle" x="670" y="-1547" font-family="Arial" font-size="10.00" fill="#f83001">95.24%</text>
<text text-anchor="middle" x="670" y="-1536" font-family="Arial" font-size="10.00" fill="#f83001">1×</text>
</g>
<g id="node3" class="node">
<title>2</title>
<polygon fill="#f83001" stroke="#f83001" points="717.5,-1432 588.5,-1432 588.5,-1380 717.5,-1380 717.5,-1432"/>
<text text-anchor="middle" x="653" y="-1420" font-family="Arial" font-size="10.00" fill="#ffffff">measure_frame_durations</text>
<text text-anchor="middle" x="653" y="-1409" font-family="Arial" font-size="10.00" fill="#ffffff">95.24%</text>
<text text-anchor="middle" x="653" y="-1398" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="653" y="-1387" font-family="Arial" font-size="10.00" fill="#ffffff">1×</text>
</g>
<g id="edge3" class="edge">
<title>3&#45;&gt;2</title>
<path fill="none" stroke="#f83001" stroke-width="3.81" d="M653,-1471.93C653,-1462.74 653,-1452.17 653,-1442.25"/>
<polygon fill="#f83001" stroke="#f83001" stroke-width="3.81" points="656.43,-1442.05 653,-1432.25 649.57,-1442.05 656.43,-1442.05"/>
<text text-anchor="middle" x="670" y="-1455" font-family="Arial" font-size="10.00" fill="#f83001">95.24%</text>
<text text-anchor="middle" x="670" y="-1444" font-family="Arial" font-size="10.00" fill="#f83001">1×</text>
</g>
<g id="node4" class="node">
<title>4</title>
<polygon fill="#f44702" stroke="#f44702" points="700.5,-1340 605.5,-1340 605.5,-1288 700.5,-1288 700.5,-1340"/>
<text text-anchor="middle" x="653" y="-1328" font-family="Arial" font-size="10.00" fill="#ffffff">do_random_frame</text>
<text text-anchor="middle" x="653" y="-1317" font-family="Arial" font-size="10.00" fill="#ffffff">92.85%</text>
<text text-anchor="middle" x="653" y="-1306" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="653" y="-1295" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge2" class="edge">
<title>2&#45;&gt;4</title>
<path fill="none" stroke="#f44702" stroke-width="3.71" d="M653,-1379.93C653,-1370.65 653,-1359.94 653,-1349.94"/>
<polygon fill="#f44702" stroke="#f44702" stroke-width="3.71" points="656.36,-1349.85 653,-1340.25 649.64,-1349.85 656.36,-1349.85"/>
<text text-anchor="middle" x="670" y="-1363" font-family="Arial" font-size="10.00" fill="#f44702">92.85%</text>
<text text-anchor="middle" x="670" y="-1352" font-family="Arial" font-size="10.00" fill="#f44702">8123×</text>
</g>
<g id="node5" class="node">
<title>10</title>
<polygon fill="#31be09" stroke="#31be09" points="622.5,-1248 515.5,-1248 515.5,-1196 622.5,-1196 622.5,-1248"/>
<text text-anchor="middle" x="569" y="-1236" font-family="Arial" font-size="10.00" fill="#ffffff">game_controller::tick</text>
<text text-anchor="middle" x="569" y="-1225" font-family="Arial" font-size="10.00" fill="#ffffff">55.54%</text>
<text text-anchor="middle" x="569" y="-1214" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="569" y="-1203" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge4" class="edge">
<title>4&#45;&gt;10</title>
<path fill="none" stroke="#31be09" stroke-width="2.22" d="M629.6,-1287.93C619.76,-1277.39 608.22,-1265.02 597.86,-1253.92"/>
<polygon fill="#31be09" stroke="#31be09" stroke-width="2.22" points="599.6,-1251.94 592.56,-1248.25 595.76,-1255.52 599.6,-1251.94"/>
<text text-anchor="middle" x="638" y="-1271" font-family="Arial" font-size="10.00" fill="#31be09">55.54%</text>
<text text-anchor="middle" x="638" y="-1260" font-family="Arial" font-size="10.00" fill="#31be09">8123×</text>
</g>
<g id="node6" class="node">
<title>13</title>
<polygon fill="#0ba459" stroke="#0ba459" points="844.5,-1248 631.5,-1248 631.5,-1196 844.5,-1196 844.5,-1248"/>
<text text-anchor="middle" x="738" y="-1236" font-family="Arial" font-size="10.00" fill="#ffffff">game_controller::apply_user_inputs_to_game</text>
<text text-anchor="middle" x="738" y="-1225" font-family="Arial" font-size="10.00" fill="#ffffff">37.30%</text>
<text text-anchor="middle" x="738" y="-1214" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="738" y="-1203" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge5" class="edge">
<title>4&#45;&gt;13</title>
<path fill="none" stroke="#0ba459" stroke-width="1.49" d="M676.68,-1287.93C687,-1277 699.18,-1264.11 709.95,-1252.7"/>
<polygon fill="#0ba459" stroke="#0ba459" stroke-width="1.49" points="711.52,-1254.15 714.15,-1248.25 708.41,-1251.22 711.52,-1254.15"/>
<text text-anchor="middle" x="723" y="-1271" font-family="Arial" font-size="10.00" fill="#0ba459">37.30%</text>
<text text-anchor="middle" x="723" y="-1260" font-family="Arial" font-size="10.00" fill="#0ba459">8123×</text>
</g>
<g id="node7" class="node">
<title>5</title>
<polygon fill="#f05e02" stroke="#f05e02" points="619,-1156 557,-1156 557,-1104 619,-1104 619,-1156"/>
<text text-anchor="middle" x="588" y="-1144" font-family="Arial" font-size="10.00" fill="#ffffff">game::tick</text>
<text text-anchor="middle" x="588" y="-1133" font-family="Arial" font-size="10.00" fill="#ffffff">90.40%</text>
<text text-anchor="middle" x="588" y="-1122" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="588" y="-1111" font-family="Arial" font-size="10.00" fill="#ffffff">13220×</text>
</g>
<g id="edge14" class="edge">
<title>10&#45;&gt;5</title>
<path fill="none" stroke="#31be09" stroke-width="2.22" d="M574.29,-1195.93C576.4,-1185.97 578.84,-1174.37 581.08,-1163.76"/>
<polygon fill="#31be09" stroke="#31be09" stroke-width="2.22" points="583.69,-1164.13 582.67,-1156.25 578.55,-1163.04 583.69,-1164.13"/>
<text text-anchor="middle" x="598" y="-1179" font-family="Arial" font-size="10.00" fill="#31be09">55.54%</text>
<text text-anchor="middle" x="598" y="-1168" font-family="Arial" font-size="10.00" fill="#31be09">8123×</text>
</g>
<g id="edge18" class="edge">
<title>13&#45;&gt;5</title>
<path fill="none" stroke="#0ba166" stroke-width="1.39" d="M695.76,-1195.94C675.53,-1183.91 650.98,-1169.26 629,-1156 627.53,-1155.11 626.03,-1154.2 624.51,-1153.29"/>
<polygon fill="#0ba166" stroke="#0ba166" stroke-width="1.39" points="625.44,-1151.43 619.32,-1150.14 623.29,-1154.97 625.44,-1151.43"/>
<text text-anchor="middle" x="697" y="-1179" font-family="Arial" font-size="10.00" fill="#0ba166">34.85%</text>
<text text-anchor="middle" x="697" y="-1168" font-family="Arial" font-size="10.00" fill="#0ba166">5097×</text>
</g>
<g id="node19" class="node">
<title>27</title>
<polygon fill="#0d1776" stroke="#0d1776" points="842,-1156 634,-1156 634,-1104 842,-1104 842,-1156"/>
<text text-anchor="middle" x="738" y="-1144" font-family="Arial" font-size="10.00" fill="#ffffff">game_controller::apply_user_input_to_game</text>
<text text-anchor="middle" x="738" y="-1133" font-family="Arial" font-size="10.00" fill="#ffffff">2.45%</text>
<text text-anchor="middle" x="738" y="-1122" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="738" y="-1111" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge19" class="edge">
<title>13&#45;&gt;27</title>
<path fill="none" stroke="#0d1776" stroke-width="0.5" d="M738,-1195.93C738,-1184.71 738,-1171.42 738,-1159.8"/>
<polygon fill="#0d1776" stroke="#0d1776" stroke-width="0.5" points="739.23,-1159.75 738,-1156.25 736.78,-1159.75 739.23,-1159.75"/>
<text text-anchor="middle" x="752" y="-1179" font-family="Arial" font-size="10.00" fill="#0d1776">2.45%</text>
<text text-anchor="middle" x="752" y="-1168" font-family="Arial" font-size="10.00" fill="#0d1776">8123×</text>
</g>
<g id="node8" class="node">
<title>6</title>
<polygon fill="#f05e02" stroke="#f05e02" points="631,-1064 545,-1064 545,-1012 631,-1012 631,-1064"/>
<text text-anchor="middle" x="588" y="-1052" font-family="Arial" font-size="10.00" fill="#ffffff">game::tick_impl</text>
<text text-anchor="middle" x="588" y="-1041" font-family="Arial" font-size="10.00" fill="#ffffff">90.40%</text>
<text text-anchor="middle" x="588" y="-1030" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="588" y="-1019" font-family="Arial" font-size="10.00" fill="#ffffff">13220×</text>
</g>
<g id="edge6" class="edge">
<title>5&#45;&gt;6</title>
<path fill="none" stroke="#f05e02" stroke-width="3.62" d="M588,-1103.93C588,-1094.65 588,-1083.94 588,-1073.94"/>
<polygon fill="#f05e02" stroke="#f05e02" stroke-width="3.62" points="591.33,-1073.75 588,-1064.25 584.68,-1073.75 591.33,-1073.75"/>
<text text-anchor="middle" x="605" y="-1087" font-family="Arial" font-size="10.00" fill="#f05e02">90.40%</text>
<text text-anchor="middle" x="605" y="-1076" font-family="Arial" font-size="10.00" fill="#f05e02">13220×</text>
</g>
<g id="node9" class="node">
<title>9</title>
<polygon fill="#ed7303" stroke="#ed7303" points="595.5,-972 428.5,-972 428.5,-920 595.5,-920 595.5,-972"/>
<text text-anchor="middle" x="512" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">game::check_if_there_is_a_winner</text>
<text text-anchor="middle" x="512" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">88.02%</text>
<text text-anchor="middle" x="512" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">13221×</text>
</g>
<g id="edge7" class="edge">
<title>6&#45;&gt;9</title>
<path fill="none" stroke="#ed7303" stroke-width="3.52" d="M566.83,-1011.93C558.34,-1001.87 548.44,-990.15 539.41,-979.45"/>
<polygon fill="#ed7303" stroke="#ed7303" stroke-width="3.52" points="541.9,-977.31 533.32,-972.25 536.87,-981.55 541.9,-977.31"/>
<text text-anchor="middle" x="577" y="-995" font-family="Arial" font-size="10.00" fill="#ed7303">88.01%</text>
<text text-anchor="middle" x="577" y="-984" font-family="Arial" font-size="10.00" fill="#ed7303">13220×</text>
</g>
<g id="node10" class="node">
<title>31</title>
<polygon fill="#0d1776" stroke="#0d1776" points="723.5,-972 604.5,-972 604.5,-920 723.5,-920 723.5,-972"/>
<text text-anchor="middle" x="664" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">collect_message_types</text>
<text text-anchor="middle" x="664" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">2.38%</text>
<text text-anchor="middle" x="664" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="664" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">13220×</text>
</g>
<g id="edge8" class="edge">
<title>6&#45;&gt;31</title>
<path fill="none" stroke="#0d1776" stroke-width="0.5" d="M609.17,-1011.93C618.81,-1000.52 630.25,-986.96 640.19,-975.2"/>
<polygon fill="#0d1776" stroke="#0d1776" stroke-width="0.5" points="641.36,-975.71 642.68,-972.25 639.49,-974.13 641.36,-975.71"/>
<text text-anchor="middle" x="652.5" y="-995" font-family="Arial" font-size="10.00" fill="#0d1776">2.38%</text>
<text text-anchor="middle" x="652.5" y="-984" font-family="Arial" font-size="10.00" fill="#0d1776">13220×</text>
</g>
<g id="node15" class="node">
<title>8</title>
<polygon fill="#ed7303" stroke="#ed7303" points="550.5,-880 473.5,-880 473.5,-828 550.5,-828 550.5,-880"/>
<text text-anchor="middle" x="512" y="-868" font-family="Arial" font-size="10.00" fill="#ffffff">is_checkmate</text>
<text text-anchor="middle" x="512" y="-857" font-family="Arial" font-size="10.00" fill="#ffffff">88.02%</text>
<text text-anchor="middle" x="512" y="-846" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-835" font-family="Arial" font-size="10.00" fill="#ffffff">26442×</text>
</g>
<g id="edge13" class="edge">
<title>9&#45;&gt;8</title>
<path fill="none" stroke="#ed7303" stroke-width="3.52" d="M512,-919.93C512,-910.65 512,-899.94 512,-889.94"/>
<polygon fill="#ed7303" stroke="#ed7303" stroke-width="3.52" points="515.29,-889.65 512,-880.25 508.71,-889.65 515.29,-889.65"/>
<text text-anchor="middle" x="529" y="-903" font-family="Arial" font-size="10.00" fill="#ed7303">88.02%</text>
<text text-anchor="middle" x="529" y="-892" font-family="Arial" font-size="10.00" fill="#ed7303">26442×</text>
</g>
<g id="node11" class="node">
<title>7</title>
<polygon fill="#ed7303" stroke="#ed7303" points="542,-788 482,-788 482,-736 542,-736 542,-788"/>
<text text-anchor="middle" x="512" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">to_fen_str</text>
<text text-anchor="middle" x="512" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">88.02%</text>
<text text-anchor="middle" x="512" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(4.76%)</text>
<text text-anchor="middle" x="512" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">26442×</text>
</g>
<g id="node12" class="node">
<title>11</title>
<polygon fill="#1ab909" stroke="#1ab909" points="408.5,-696 193.5,-696 193.5,-644 408.5,-644 408.5,-696"/>
<text text-anchor="middle" x="301" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">std::back_insert_iterator std::__regex_replace</text>
<text text-anchor="middle" x="301" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">52.38%</text>
<text text-anchor="middle" x="301" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(11.90%)</text>
<text text-anchor="middle" x="301" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge9" class="edge">
<title>7&#45;&gt;11</title>
<path fill="none" stroke="#1ab909" stroke-width="2.1" d="M481.77,-748.11C451.95,-735.38 405.38,-715.52 366.98,-699.14"/>
<polygon fill="#1ab909" stroke="#1ab909" stroke-width="2.1" points="367.52,-696.63 359.91,-696.13 365.55,-701.27 367.52,-696.63"/>
<text text-anchor="middle" x="451" y="-719" font-family="Arial" font-size="10.00" fill="#1ab909">52.38%</text>
<text text-anchor="middle" x="451" y="-708" font-family="Arial" font-size="10.00" fill="#1ab909">211536×</text>
</g>
<g id="node13" class="node">
<title>16</title>
<polygon fill="#0c6d8b" stroke="#0c6d8b" points="606.5,-696 417.5,-696 417.5,-644 606.5,-644 606.5,-696"/>
<text text-anchor="middle" x="512" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">std::__cxx11::basic_regex::basic_regex</text>
<text text-anchor="middle" x="512" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">19.05%</text>
<text text-anchor="middle" x="512" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge10" class="edge">
<title>7&#45;&gt;16</title>
<path fill="none" stroke="#0c6d8b" stroke-width="0.76" d="M512,-735.93C512,-725 512,-712.11 512,-700.7"/>
<polygon fill="#0c6d8b" stroke="#0c6d8b" stroke-width="0.76" points="513.54,-700.65 512,-696.25 510.46,-700.65 513.54,-700.65"/>
<text text-anchor="middle" x="531" y="-719" font-family="Arial" font-size="10.00" fill="#0c6d8b">19.05%</text>
<text text-anchor="middle" x="531" y="-708" font-family="Arial" font-size="10.00" fill="#0c6d8b">211536×</text>
</g>
<g id="node14" class="node">
<title>21</title>
<polygon fill="#0d3f81" stroke="#0d3f81" points="682,-696 616,-696 616,-644 682,-644 682,-696"/>
<text text-anchor="middle" x="649" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">is_piece_at</text>
<text text-anchor="middle" x="649" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">10.80%</text>
<text text-anchor="middle" x="649" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(7.14%)</text>
<text text-anchor="middle" x="649" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">1702156×</text>
</g>
<g id="edge11" class="edge">
<title>7&#45;&gt;21</title>
<path fill="none" stroke="#0d3e81" stroke-width="0.5" d="M542.33,-741.09C561.93,-728.23 587.98,-711.13 611,-696 611.59,-695.61 612.19,-695.22 612.8,-694.82"/>
<polygon fill="#0d3e81" stroke="#0d3e81" stroke-width="0.5" points="613.59,-695.76 615.84,-692.82 612.24,-693.72 613.59,-695.76"/>
<text text-anchor="middle" x="616.5" y="-719" font-family="Arial" font-size="10.00" fill="#0d3e81">10.73%</text>
<text text-anchor="middle" x="616.5" y="-708" font-family="Arial" font-size="10.00" fill="#0d3e81">1692288×</text>
</g>
<g id="node16" class="node">
<title>12</title>
<polygon fill="#0ba847" stroke="#0ba847" points="390,-604 212,-604 212,-552 390,-552 390,-604"/>
<text text-anchor="middle" x="301" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">bool std::__detail::__regex_algo_impl</text>
<text text-anchor="middle" x="301" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">40.45%</text>
<text text-anchor="middle" x="301" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(7.14%)</text>
<text text-anchor="middle" x="301" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">565658×</text>
</g>
<g id="edge15" class="edge">
<title>11&#45;&gt;12</title>
<path fill="none" stroke="#0ba847" stroke-width="1.62" d="M301,-643.93C301,-633.68 301,-621.7 301,-610.84"/>
<polygon fill="#0ba847" stroke="#0ba847" stroke-width="1.62" points="303.24,-610.65 301,-604.25 298.76,-610.65 303.24,-610.65"/>
<text text-anchor="middle" x="320" y="-627" font-family="Arial" font-size="10.00" fill="#0ba847">40.45%</text>
<text text-anchor="middle" x="320" y="-616" font-family="Arial" font-size="10.00" fill="#0ba847">565658×</text>
</g>
<g id="node20" class="node">
<title>15</title>
<polygon fill="#0c6d8b" stroke="#0c6d8b" points="606.5,-604 417.5,-604 417.5,-552 606.5,-552 606.5,-604"/>
<text text-anchor="middle" x="512" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">std::__cxx11::basic_regex::_M_compile</text>
<text text-anchor="middle" x="512" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">19.05%</text>
<text text-anchor="middle" x="512" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge22" class="edge">
<title>16&#45;&gt;15</title>
<path fill="none" stroke="#0c6d8b" stroke-width="0.76" d="M512,-643.93C512,-633 512,-620.11 512,-608.7"/>
<polygon fill="#0c6d8b" stroke="#0c6d8b" stroke-width="0.76" points="513.54,-608.65 512,-604.25 510.46,-608.65 513.54,-608.65"/>
<text text-anchor="middle" x="531" y="-627" font-family="Arial" font-size="10.00" fill="#0c6d8b">19.05%</text>
<text text-anchor="middle" x="531" y="-616" font-family="Arial" font-size="10.00" fill="#0c6d8b">211536×</text>
</g>
<g id="node26" class="node">
<title>26</title>
<polygon fill="#0d2179" stroke="#0d2179" points="681.5,-604 616.5,-604 616.5,-552 681.5,-552 681.5,-604"/>
<text text-anchor="middle" x="649" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">operator==</text>
<text text-anchor="middle" x="649" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">4.76%</text>
<text text-anchor="middle" x="649" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(4.76%)</text>
<text text-anchor="middle" x="649" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">49962326×</text>
</g>
<g id="edge28" class="edge">
<title>21&#45;&gt;26</title>
<path fill="none" stroke="#0d1c77" stroke-width="0.5" d="M649,-643.93C649,-632.71 649,-619.42 649,-607.8"/>
<polygon fill="#0d1c77" stroke="#0d1c77" stroke-width="0.5" points="650.23,-607.75 649,-604.25 647.78,-607.75 650.23,-607.75"/>
<text text-anchor="middle" x="673.5" y="-627" font-family="Arial" font-size="10.00" fill="#0d1c77">3.65%</text>
<text text-anchor="middle" x="673.5" y="-616" font-family="Arial" font-size="10.00" fill="#0d1c77">38321870×</text>
</g>
<g id="edge12" class="edge">
<title>8&#45;&gt;7</title>
<path fill="none" stroke="#ed7303" stroke-width="3.52" d="M512,-827.93C512,-818.65 512,-807.94 512,-797.94"/>
<polygon fill="#ed7303" stroke="#ed7303" stroke-width="3.52" points="515.29,-797.65 512,-788.25 508.71,-797.65 515.29,-797.65"/>
<text text-anchor="middle" x="529" y="-811" font-family="Arial" font-size="10.00" fill="#ed7303">88.02%</text>
<text text-anchor="middle" x="529" y="-800" font-family="Arial" font-size="10.00" fill="#ed7303">26442×</text>
</g>
<g id="node17" class="node">
<title>14</title>
<polygon fill="#0c9884" stroke="#0c9884" points="158,-512 0,-512 0,-460 158,-460 158,-512"/>
<text text-anchor="middle" x="79" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Executor::_M_dfs</text>
<text text-anchor="middle" x="79" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">28.70%</text>
<text text-anchor="middle" x="79" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(28.57%)</text>
<text text-anchor="middle" x="79" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">32779040×</text>
</g>
<g id="edge16" class="edge">
<title>12&#45;&gt;14</title>
<path fill="none" stroke="#0c9884" stroke-width="1.15" d="M239.16,-551.93C210.17,-540.18 175.58,-526.16 145.98,-514.15"/>
<polygon fill="#0c9884" stroke="#0c9884" stroke-width="1.15" points="146.61,-512.37 140.89,-512.09 145.19,-515.87 146.61,-512.37"/>
<text text-anchor="middle" x="241.5" y="-535" font-family="Arial" font-size="10.00" fill="#0c9884">28.70%</text>
<text text-anchor="middle" x="241.5" y="-524" font-family="Arial" font-size="10.00" fill="#0c9884">12388372×</text>
</g>
<g id="node18" class="node">
<title>25</title>
<polygon fill="#0d2179" stroke="#0d2179" points="401.5,-512 234.5,-512 234.5,-460 401.5,-460 401.5,-512"/>
<text text-anchor="middle" x="318" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">void std::vector::_M_realloc_insert</text>
<text text-anchor="middle" x="318" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">4.76%</text>
<text text-anchor="middle" x="318" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(4.76%)</text>
<text text-anchor="middle" x="318" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">12823476×</text>
</g>
<g id="edge17" class="edge">
<title>12&#45;&gt;25</title>
<path fill="none" stroke="#0d2179" stroke-width="0.5" d="M305.74,-551.93C307.85,-540.71 310.36,-527.42 312.56,-515.8"/>
<polygon fill="#0d2179" stroke="#0d2179" stroke-width="0.5" points="313.78,-515.91 313.23,-512.25 311.38,-515.46 313.78,-515.91"/>
<text text-anchor="middle" x="336.5" y="-535" font-family="Arial" font-size="10.00" fill="#0d2179">4.60%</text>
<text text-anchor="middle" x="336.5" y="-524" font-family="Arial" font-size="10.00" fill="#0d2179">12388372×</text>
</g>
<g id="edge20" class="edge">
<title>14&#45;&gt;14</title>
<path fill="none" stroke="#0c9884" stroke-width="1.15" d="M158.2,-492.26C163.67,-490.83 167,-488.74 167,-486 167,-484.29 165.7,-482.83 163.39,-481.63"/>
<polygon fill="#0c9884" stroke="#0c9884" stroke-width="1.15" points="163.92,-479.81 158.2,-479.74 162.63,-483.36 163.92,-479.81"/>
<text text-anchor="middle" x="191.5" y="-483.5" font-family="Arial" font-size="10.00" fill="#0c9884">20390668×</text>
</g>
<g id="node30" class="node">
<title>28</title>
<polygon fill="#0d1776" stroke="#0d1776" points="785.5,-1064 690.5,-1064 690.5,-1012 785.5,-1012 785.5,-1064"/>
<text text-anchor="middle" x="738" y="-1052" font-family="Arial" font-size="10.00" fill="#ffffff">get_piece_actions</text>
<text text-anchor="middle" x="738" y="-1041" font-family="Arial" font-size="10.00" fill="#ffffff">2.43%</text>
<text text-anchor="middle" x="738" y="-1030" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="738" y="-1019" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge31" class="edge">
<title>27&#45;&gt;28</title>
<path fill="none" stroke="#0d1776" stroke-width="0.5" d="M738,-1103.93C738,-1092.71 738,-1079.42 738,-1067.8"/>
<polygon fill="#0d1776" stroke="#0d1776" stroke-width="0.5" points="739.23,-1067.75 738,-1064.25 736.78,-1067.75 739.23,-1067.75"/>
<text text-anchor="middle" x="752" y="-1087" font-family="Arial" font-size="10.00" fill="#0d1776">2.43%</text>
<text text-anchor="middle" x="752" y="-1076" font-family="Arial" font-size="10.00" fill="#0d1776">8123×</text>
</g>
<g id="node21" class="node">
<title>17</title>
<polygon fill="#0c6d8b" stroke="#0c6d8b" points="597,-512 427,-512 427,-460 597,-460 597,-512"/>
<text text-anchor="middle" x="512" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_Compiler</text>
<text text-anchor="middle" x="512" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">19.05%</text>
<text text-anchor="middle" x="512" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="512" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge21" class="edge">
<title>15&#45;&gt;17</title>
<path fill="none" stroke="#0c6d8b" stroke-width="0.76" d="M512,-551.93C512,-541 512,-528.11 512,-516.7"/>
<polygon fill="#0c6d8b" stroke="#0c6d8b" stroke-width="0.76" points="513.54,-516.65 512,-512.25 510.46,-516.65 513.54,-516.65"/>
<text text-anchor="middle" x="531" y="-535" font-family="Arial" font-size="10.00" fill="#0c6d8b">19.05%</text>
<text text-anchor="middle" x="531" y="-524" font-family="Arial" font-size="10.00" fill="#0c6d8b">211536×</text>
</g>
<g id="node22" class="node">
<title>19</title>
<polygon fill="#0c5887" stroke="#0c5887" points="607.5,-420 416.5,-420 416.5,-368 607.5,-368 607.5,-420"/>
<text text-anchor="middle" x="512" y="-408" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_disjunction</text>
<text text-anchor="middle" x="512" y="-397" font-family="Arial" font-size="10.00" fill="#ffffff">15.45%</text>
<text text-anchor="middle" x="512" y="-386" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-375" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge23" class="edge">
<title>17&#45;&gt;19</title>
<path fill="none" stroke="#0c5887" stroke-width="0.62" d="M512,-459.93C512,-448.91 512,-435.88 512,-424.4"/>
<polygon fill="#0c5887" stroke="#0c5887" stroke-width="0.62" points="513.37,-424.15 512,-420.25 510.64,-424.15 513.37,-424.15"/>
<text text-anchor="middle" x="531" y="-443" font-family="Arial" font-size="10.00" fill="#0c5887">15.45%</text>
<text text-anchor="middle" x="531" y="-432" font-family="Arial" font-size="10.00" fill="#0c5887">211536×</text>
</g>
<g id="node23" class="node">
<title>18</title>
<polygon fill="#0c5887" stroke="#0c5887" points="607,-328 417,-328 417,-276 607,-276 607,-328"/>
<text text-anchor="middle" x="512" y="-316" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_alternative</text>
<text text-anchor="middle" x="512" y="-305" font-family="Arial" font-size="10.00" fill="#ffffff">15.45%</text>
<text text-anchor="middle" x="512" y="-294" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="512" y="-283" font-family="Arial" font-size="10.00" fill="#ffffff">423072×</text>
</g>
<g id="edge26" class="edge">
<title>19&#45;&gt;18</title>
<path fill="none" stroke="#0c5887" stroke-width="0.62" d="M512,-367.93C512,-356.91 512,-343.88 512,-332.4"/>
<polygon fill="#0c5887" stroke="#0c5887" stroke-width="0.62" points="513.37,-332.15 512,-328.25 510.64,-332.15 513.37,-332.15"/>
<text text-anchor="middle" x="531" y="-351" font-family="Arial" font-size="10.00" fill="#0c5887">15.45%</text>
<text text-anchor="middle" x="531" y="-340" font-family="Arial" font-size="10.00" fill="#0c5887">211536×</text>
</g>
<g id="edge24" class="edge">
<title>18&#45;&gt;18</title>
<path fill="none" stroke="#0c5887" stroke-width="0.62" d="M607.14,-307.9C612.68,-306.48 616,-304.52 616,-302 616,-300.11 614.13,-298.54 610.86,-297.27"/>
<polygon fill="#0c5887" stroke="#0c5887" stroke-width="0.62" points="611.27,-295.96 607.14,-296.1 610.45,-298.57 611.27,-295.96"/>
<text text-anchor="middle" x="635" y="-299.5" font-family="Arial" font-size="10.00" fill="#0c5887">211536×</text>
</g>
<g id="node24" class="node">
<title>20</title>
<polygon fill="#0c5285" stroke="#0c5285" points="604.5,-236 419.5,-236 419.5,-184 604.5,-184 604.5,-236"/>
<text text-anchor="middle" x="512" y="-224" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_quantifier</text>
<text text-anchor="middle" x="512" y="-213" font-family="Arial" font-size="10.00" fill="#ffffff">14.35%</text>
<text text-anchor="middle" x="512" y="-202" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="512" y="-191" font-family="Arial" font-size="10.00" fill="#ffffff">423072×</text>
</g>
<g id="edge25" class="edge">
<title>18&#45;&gt;20</title>
<path fill="none" stroke="#0c5285" stroke-width="0.57" d="M512,-275.93C512,-264.81 512,-251.65 512,-240.1"/>
<polygon fill="#0c5285" stroke="#0c5285" stroke-width="0.57" points="513.33,-240.05 512,-236.25 510.67,-240.05 513.33,-240.05"/>
<text text-anchor="middle" x="531" y="-259" font-family="Arial" font-size="10.00" fill="#0c5285">14.35%</text>
<text text-anchor="middle" x="531" y="-248" font-family="Arial" font-size="10.00" fill="#0c5285">423072×</text>
</g>
<g id="node25" class="node">
<title>22</title>
<polygon fill="#0d3c80" stroke="#0d3c80" points="597,-144 427,-144 427,-92 597,-92 597,-144"/>
<text text-anchor="middle" x="512" y="-132" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_StateSeq::_M_clone</text>
<text text-anchor="middle" x="512" y="-121" font-family="Arial" font-size="10.00" fill="#ffffff">10.31%</text>
<text text-anchor="middle" x="512" y="-110" font-family="Arial" font-size="10.00" fill="#ffffff">(7.14%)</text>
<text text-anchor="middle" x="512" y="-99" font-family="Arial" font-size="10.00" fill="#ffffff">951912×</text>
</g>
<g id="edge27" class="edge">
<title>20&#45;&gt;22</title>
<path fill="none" stroke="#0d3c80" stroke-width="0.5" d="M512,-183.93C512,-172.71 512,-159.42 512,-147.8"/>
<polygon fill="#0d3c80" stroke="#0d3c80" stroke-width="0.5" points="513.23,-147.75 512,-144.25 510.78,-147.75 513.23,-147.75"/>
<text text-anchor="middle" x="531" y="-167" font-family="Arial" font-size="10.00" fill="#0d3c80">10.31%</text>
<text text-anchor="middle" x="531" y="-156" font-family="Arial" font-size="10.00" fill="#0d3c80">951912×</text>
</g>
<g id="node27" class="node">
<title>23</title>
<polygon fill="#0d2179" stroke="#0d2179" points="504.5,-52 337.5,-52 337.5,0 504.5,0 504.5,-52"/>
<text text-anchor="middle" x="421" y="-40" font-family="Arial" font-size="10.00" fill="#ffffff">void std::vector::_M_realloc_insert</text>
<text text-anchor="middle" x="421" y="-29" font-family="Arial" font-size="10.00" fill="#ffffff">4.76%</text>
<text text-anchor="middle" x="421" y="-18" font-family="Arial" font-size="10.00" fill="#ffffff">(4.76%)</text>
<text text-anchor="middle" x="421" y="-7" font-family="Arial" font-size="10.00" fill="#ffffff">1031238×</text>
</g>
<g id="edge29" class="edge">
<title>22&#45;&gt;23</title>
<path fill="none" stroke="#0d1274" stroke-width="0.5" d="M486.65,-91.93C475.02,-80.42 461.18,-66.73 449.21,-54.9"/>
<polygon fill="#0d1274" stroke="#0d1274" stroke-width="0.5" points="449.88,-53.84 446.53,-52.25 448.16,-55.58 449.88,-53.84"/>
<text text-anchor="middle" x="497" y="-75" font-family="Arial" font-size="10.00" fill="#0d1274">1.22%</text>
<text text-anchor="middle" x="497" y="-64" font-family="Arial" font-size="10.00" fill="#0d1274">264420×</text>
</g>
<g id="node28" class="node">
<title>30</title>
<polygon fill="#0d1776" stroke="#0d1776" points="694,-52 514,-52 514,0 694,0 694,-52"/>
<text text-anchor="middle" x="604" y="-40" font-family="Arial" font-size="10.00" fill="#ffffff">std::_Deque_base::_M_initialize_map</text>
<text text-anchor="middle" x="604" y="-29" font-family="Arial" font-size="10.00" fill="#ffffff">2.38%</text>
<text text-anchor="middle" x="604" y="-18" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="604" y="-7" font-family="Arial" font-size="10.00" fill="#ffffff">1163448×</text>
</g>
<g id="edge30" class="edge">
<title>22&#45;&gt;30</title>
<path fill="none" stroke="#0d1575" stroke-width="0.5" d="M537.63,-91.93C549.39,-80.42 563.38,-66.73 575.48,-54.9"/>
<polygon fill="#0d1575" stroke="#0d1575" stroke-width="0.5" points="576.55,-55.57 578.19,-52.25 574.83,-53.82 576.55,-55.57"/>
<text text-anchor="middle" x="588" y="-75" font-family="Arial" font-size="10.00" fill="#0d1575">1.95%</text>
<text text-anchor="middle" x="588" y="-64" font-family="Arial" font-size="10.00" fill="#0d1575">951912×</text>
</g>
<g id="node29" class="node">
<title>24</title>
<polygon fill="#0d2179" stroke="#0d2179" points="737,-1610.5 687,-1610.5 687,-1569.5 737,-1569.5 737,-1610.5"/>
<text text-anchor="middle" x="712" y="-1598.5" font-family="Arial" font-size="10.00" fill="#ffffff">_init</text>
<text text-anchor="middle" x="712" y="-1587.5" font-family="Arial" font-size="10.00" fill="#ffffff">4.76%</text>
<text text-anchor="middle" x="712" y="-1576.5" font-family="Arial" font-size="10.00" fill="#ffffff">(4.76%)</text>
</g>
<g id="node31" class="node">
<title>29</title>
<polygon fill="#0d1776" stroke="#0d1776" points="833.5,-1524 764.5,-1524 764.5,-1472 833.5,-1472 833.5,-1524"/>
<text text-anchor="middle" x="799" y="-1512" font-family="Arial" font-size="10.00" fill="#ffffff">piece::piece</text>
<text text-anchor="middle" x="799" y="-1501" font-family="Arial" font-size="10.00" fill="#ffffff">2.38%</text>
<text text-anchor="middle" x="799" y="-1490" font-family="Arial" font-size="10.00" fill="#ffffff">(2.38%)</text>
<text text-anchor="middle" x="799" y="-1479" font-family="Arial" font-size="10.00" fill="#ffffff">89097×</text>
</g>
<g id="node32" class="node">
<title>32</title>
<polygon fill="#0d1676" stroke="#0d1676" points="852,-1616 746,-1616 746,-1564 852,-1564 852,-1616"/>
<text text-anchor="middle" x="799" y="-1604" font-family="Arial" font-size="10.00" fill="#ffffff">get_selected_pieces</text>
<text text-anchor="middle" x="799" y="-1593" font-family="Arial" font-size="10.00" fill="#ffffff">2.20%</text>
<text text-anchor="middle" x="799" y="-1582" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="799" y="-1571" font-family="Arial" font-size="10.00" fill="#ffffff">62026×</text>
</g>
<g id="edge32" class="edge">
<title>32&#45;&gt;29</title>
<path fill="none" stroke="#0d1676" stroke-width="0.5" d="M799,-1563.93C799,-1552.71 799,-1539.42 799,-1527.8"/>
<polygon fill="#0d1676" stroke="#0d1676" stroke-width="0.5" points="800.23,-1527.75 799,-1524.25 797.78,-1527.75 800.23,-1527.75"/>
<text text-anchor="middle" x="815.5" y="-1547" font-family="Arial" font-size="10.00" fill="#0d1676">2.20%</text>
<text text-anchor="middle" x="815.5" y="-1536" font-family="Arial" font-size="10.00" fill="#0d1676">82234×</text>
</g>
</g>
</svg>

