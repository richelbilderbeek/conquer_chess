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
| Average | 0.2502 |
| Median  | 0.2757 |
| Slowest | 1.1777 |

## Where the time is spent

These are the 20 functions in which the game spends the most time,
as measured by [gprof](https://sourceware.org/binutils/docs/gprof/):

| % time | Self (s) | Calls | Function |
|--------|----------|-------|----------|
| 23.53 | 0.08 | 12388372 | `std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::__cxx11::regex_traits<char>, true>::_M_dfs(std::__detail::_Executor<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::__cxx11::regex_traits<char>, true>::_Match_mode, long)` |
| 14.71 | 0.05 | 19470888 | `std::_Function_handler<bool (char), std::__detail::_CharMatcher<std::__cxx11::regex_traits<char>, false, false> >::_M_invoke(std::_Any_data const&, char&&)` |
| 8.82 | 0.03 | 49962267 | `operator==(square const&, square const&)` |
| 8.82 | 0.03 | 211536 | `std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > std::__regex_replace<std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__cxx11::regex_traits<char>, char>(std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, __gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::__cxx11::basic_regex<char, std::__cxx11::regex_traits<char> > const&, char const*, unsigned long, std::regex_constants::match_flag_type)` |
| 5.88 | 0.02 | 12823476 | `void std::vector<chess_color, std::allocator<chess_color> >::_M_realloc_insert<chess_color const&>(__gnu_cxx::__normal_iterator<chess_color*, std::vector<chess_color, std::allocator<chess_color> > >, chess_color const&)` |
| 5.88 | 0.02 | 1702156 | `is_piece_at(std::vector<piece, std::allocator<piece> > const&, square const&)` |
| 5.88 | 0.02 | 423072 | `std::__detail::_Compiler<std::__cxx11::regex_traits<char> >::_M_quantifier()` |
| 2.94 | 0.01 | 951912 | `std::_Function_handler<bool (char), std::__detail::_AnyMatcher<std::__cxx11::regex_traits<char>, false, false, false> >::_M_invoke(std::_Any_data const&, char&&)` |
| 2.94 | 0.01 | 951912 | `std::__detail::_StateSeq<std::__cxx11::regex_traits<char> >::_M_clone()` |
| 2.94 | 0.01 | 767390 | `get_piece_at(std::vector<piece, std::allocator<piece> > const&, square const&)` |
| 2.94 | 0.01 | 423072 | `std::__detail::_Compiler<std::__cxx11::regex_traits<char> >::_M_assertion()` |
| 2.94 | 0.01 | 354122 | `std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > std::__cxx11::match_results<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, std::allocator<std::__cxx11::sub_match<__gnu_cxx::__normal_iterator<char const*, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >::format<std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > > >(std::back_insert_iterator<std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > >, char const*, char const*, std::regex_constants::match_flag_type) const` |
| 2.94 | 0.01 | 211536 | `std::__detail::_NFA<std::__cxx11::regex_traits<char> >::_M_insert_subexpr_end()` |
| 2.94 | 0.01 | 211536 | `std::__detail::_Scanner<char>::_M_eat_escape_ecma()` |
| 2.94 | 0.01 | 26442 | `to_fen_str(std::vector<piece, std::allocator<piece> > const&, chess_color, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> >, int, int)` |
| 2.94 | 0.01 |  | `_init` |
| 0.00 | 0.00 | 2115360 | `std::_Function_handler<bool (char), std::__detail::_CharMatcher<std::__cxx11::regex_traits<char>, false, false> >::_M_manager(std::_Any_data&, std::_Any_data const&, std::_Manager_operation)` |
| 0.00 | 0.00 | 1692714 | `square::square(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)` |
| 0.00 | 0.00 | 1692288 | `get_from(fen_string const&, pgn_move_string const&)` |
| 0.00 | 0.00 | 1294470 | `operator==(piece_id const&, piece_id const&)` |

## Call graph

This call graph shows the functions that take at least 2% of the time,
as created by [gprof2dot](https://github.com/jrfonseca/gprof2dot).
Each function shows the percentage of time spent in it and in the functions it calls,
the percentage of time spent in itself (in brackets) and how often it is called.

<svg style="max-width: 100%; height: auto;"
 viewBox="0.00 0.00 1061.00 1705.00" xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink">
<g id="graph0" class="graph" transform="scale(1 1) rotate(0) translate(4 1701)">
<title>%3</title>
<g id="a_graph0"><a xlink:title=" ">
<polygon fill="white" stroke="transparent" points="-4,4 -4,-1701 1057,-1701 1057,4 -4,4"/>
</a>
</g>
<g id="node1" class="node">
<title>1</title>
<polygon fill="#fb1e01" stroke="#fb1e01" points="809.5,-1697 759.5,-1697 759.5,-1656 809.5,-1656 809.5,-1697"/>
<text text-anchor="middle" x="784.5" y="-1685" font-family="Arial" font-size="10.00" fill="#ffffff">main</text>
<text text-anchor="middle" x="784.5" y="-1674" font-family="Arial" font-size="10.00" fill="#ffffff">97.06%</text>
<text text-anchor="middle" x="784.5" y="-1663" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
</g>
<g id="node2" class="node">
<title>3</title>
<polygon fill="#fb1e01" stroke="#fb1e01" points="850,-1616 719,-1616 719,-1564 850,-1564 850,-1616"/>
<text text-anchor="middle" x="784.5" y="-1604" font-family="Arial" font-size="10.00" fill="#ffffff">get_runtime_speed_profile</text>
<text text-anchor="middle" x="784.5" y="-1593" font-family="Arial" font-size="10.00" fill="#ffffff">97.06%</text>
<text text-anchor="middle" x="784.5" y="-1582" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1571" font-family="Arial" font-size="10.00" fill="#ffffff">1×</text>
</g>
<g id="edge1" class="edge">
<title>1&#45;&gt;3</title>
<path fill="none" stroke="#fb1e01" stroke-width="3.88" d="M784.5,-1655.9C784.5,-1647.14 784.5,-1636.55 784.5,-1626.47"/>
<polygon fill="#fb1e01" stroke="#fb1e01" stroke-width="3.88" points="787.97,-1626.17 784.5,-1616.27 781.04,-1626.17 787.97,-1626.17"/>
<text text-anchor="middle" x="801.5" y="-1639" font-family="Arial" font-size="10.00" fill="#fb1e01">97.06%</text>
<text text-anchor="middle" x="801.5" y="-1628" font-family="Arial" font-size="10.00" fill="#fb1e01">1×</text>
</g>
<g id="node3" class="node">
<title>2</title>
<polygon fill="#fb1e01" stroke="#fb1e01" points="849,-1524 720,-1524 720,-1472 849,-1472 849,-1524"/>
<text text-anchor="middle" x="784.5" y="-1512" font-family="Arial" font-size="10.00" fill="#ffffff">measure_frame_durations</text>
<text text-anchor="middle" x="784.5" y="-1501" font-family="Arial" font-size="10.00" fill="#ffffff">97.06%</text>
<text text-anchor="middle" x="784.5" y="-1490" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1479" font-family="Arial" font-size="10.00" fill="#ffffff">1×</text>
</g>
<g id="edge3" class="edge">
<title>3&#45;&gt;2</title>
<path fill="none" stroke="#fb1e01" stroke-width="3.88" d="M784.5,-1563.93C784.5,-1554.74 784.5,-1544.17 784.5,-1534.25"/>
<polygon fill="#fb1e01" stroke="#fb1e01" stroke-width="3.88" points="787.97,-1534.15 784.5,-1524.25 781.04,-1534.15 787.97,-1534.15"/>
<text text-anchor="middle" x="801.5" y="-1547" font-family="Arial" font-size="10.00" fill="#fb1e01">97.06%</text>
<text text-anchor="middle" x="801.5" y="-1536" font-family="Arial" font-size="10.00" fill="#fb1e01">1×</text>
</g>
<g id="node4" class="node">
<title>4</title>
<polygon fill="#fa1e01" stroke="#fa1e01" points="832,-1432 737,-1432 737,-1380 832,-1380 832,-1432"/>
<text text-anchor="middle" x="784.5" y="-1420" font-family="Arial" font-size="10.00" fill="#ffffff">do_random_frame</text>
<text text-anchor="middle" x="784.5" y="-1409" font-family="Arial" font-size="10.00" fill="#ffffff">97.05%</text>
<text text-anchor="middle" x="784.5" y="-1398" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1387" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge2" class="edge">
<title>2&#45;&gt;4</title>
<path fill="none" stroke="#fa1e01" stroke-width="3.88" d="M784.5,-1471.93C784.5,-1462.74 784.5,-1452.17 784.5,-1442.25"/>
<polygon fill="#fa1e01" stroke="#fa1e01" stroke-width="3.88" points="787.97,-1442.15 784.5,-1432.25 781.04,-1442.15 787.97,-1442.15"/>
<text text-anchor="middle" x="801.5" y="-1455" font-family="Arial" font-size="10.00" fill="#fa1e01">97.05%</text>
<text text-anchor="middle" x="801.5" y="-1444" font-family="Arial" font-size="10.00" fill="#fa1e01">8123×</text>
</g>
<g id="node5" class="node">
<title>10</title>
<polygon fill="#50c308" stroke="#50c308" points="754,-1340 647,-1340 647,-1288 754,-1288 754,-1340"/>
<text text-anchor="middle" x="700.5" y="-1328" font-family="Arial" font-size="10.00" fill="#ffffff">game_controller::tick</text>
<text text-anchor="middle" x="700.5" y="-1317" font-family="Arial" font-size="10.00" fill="#ffffff">59.56%</text>
<text text-anchor="middle" x="700.5" y="-1306" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="700.5" y="-1295" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge4" class="edge">
<title>4&#45;&gt;10</title>
<path fill="none" stroke="#50c308" stroke-width="2.38" d="M761.1,-1379.93C751.26,-1369.39 739.72,-1357.02 729.36,-1345.92"/>
<polygon fill="#50c308" stroke="#50c308" stroke-width="2.38" points="731.29,-1344.04 724.06,-1340.25 727.35,-1347.72 731.29,-1344.04"/>
<text text-anchor="middle" x="769.5" y="-1363" font-family="Arial" font-size="10.00" fill="#50c308">59.56%</text>
<text text-anchor="middle" x="769.5" y="-1352" font-family="Arial" font-size="10.00" fill="#50c308">8123×</text>
</g>
<g id="node6" class="node">
<title>14</title>
<polygon fill="#0ba458" stroke="#0ba458" points="976,-1340 763,-1340 763,-1288 976,-1288 976,-1340"/>
<text text-anchor="middle" x="869.5" y="-1328" font-family="Arial" font-size="10.00" fill="#ffffff">game_controller::apply_user_inputs_to_game</text>
<text text-anchor="middle" x="869.5" y="-1317" font-family="Arial" font-size="10.00" fill="#ffffff">37.49%</text>
<text text-anchor="middle" x="869.5" y="-1306" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="869.5" y="-1295" font-family="Arial" font-size="10.00" fill="#ffffff">8123×</text>
</g>
<g id="edge5" class="edge">
<title>4&#45;&gt;14</title>
<path fill="none" stroke="#0ba458" stroke-width="1.5" d="M808.18,-1379.93C818.5,-1369 830.68,-1356.11 841.45,-1344.7"/>
<polygon fill="#0ba458" stroke="#0ba458" stroke-width="1.5" points="843.02,-1346.15 845.65,-1340.25 839.91,-1343.22 843.02,-1346.15"/>
<text text-anchor="middle" x="854.5" y="-1363" font-family="Arial" font-size="10.00" fill="#0ba458">37.49%</text>
<text text-anchor="middle" x="854.5" y="-1352" font-family="Arial" font-size="10.00" fill="#0ba458">8123×</text>
</g>
<g id="node7" class="node">
<title>5</title>
<polygon fill="#fa1f01" stroke="#fa1f01" points="815.5,-1248 753.5,-1248 753.5,-1196 815.5,-1196 815.5,-1248"/>
<text text-anchor="middle" x="784.5" y="-1236" font-family="Arial" font-size="10.00" fill="#ffffff">game::tick</text>
<text text-anchor="middle" x="784.5" y="-1225" font-family="Arial" font-size="10.00" fill="#ffffff">96.94%</text>
<text text-anchor="middle" x="784.5" y="-1214" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1203" font-family="Arial" font-size="10.00" fill="#ffffff">13220×</text>
</g>
<g id="edge14" class="edge">
<title>10&#45;&gt;5</title>
<path fill="none" stroke="#50c308" stroke-width="2.38" d="M723.9,-1287.93C733.74,-1277.39 745.28,-1265.02 755.64,-1253.92"/>
<polygon fill="#50c308" stroke="#50c308" stroke-width="2.38" points="757.65,-1255.72 760.94,-1248.25 753.71,-1252.04 757.65,-1255.72"/>
<text text-anchor="middle" x="769.5" y="-1271" font-family="Arial" font-size="10.00" fill="#50c308">59.56%</text>
<text text-anchor="middle" x="769.5" y="-1260" font-family="Arial" font-size="10.00" fill="#50c308">8123×</text>
</g>
<g id="edge21" class="edge">
<title>14&#45;&gt;5</title>
<path fill="none" stroke="#0ba458" stroke-width="1.5" d="M845.82,-1287.93C835.5,-1277 823.32,-1264.11 812.55,-1252.7"/>
<polygon fill="#0ba458" stroke="#0ba458" stroke-width="1.5" points="814.09,-1251.22 808.35,-1248.25 810.98,-1254.15 814.09,-1251.22"/>
<text text-anchor="middle" x="854.5" y="-1271" font-family="Arial" font-size="10.00" fill="#0ba458">37.38%</text>
<text text-anchor="middle" x="854.5" y="-1260" font-family="Arial" font-size="10.00" fill="#0ba458">5097×</text>
</g>
<g id="node8" class="node">
<title>6</title>
<polygon fill="#fa1f01" stroke="#fa1f01" points="827.5,-1156 741.5,-1156 741.5,-1104 827.5,-1104 827.5,-1156"/>
<text text-anchor="middle" x="784.5" y="-1144" font-family="Arial" font-size="10.00" fill="#ffffff">game::tick_impl</text>
<text text-anchor="middle" x="784.5" y="-1133" font-family="Arial" font-size="10.00" fill="#ffffff">96.94%</text>
<text text-anchor="middle" x="784.5" y="-1122" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1111" font-family="Arial" font-size="10.00" fill="#ffffff">13220×</text>
</g>
<g id="edge6" class="edge">
<title>5&#45;&gt;6</title>
<path fill="none" stroke="#fa1f01" stroke-width="3.88" d="M784.5,-1195.93C784.5,-1186.74 784.5,-1176.17 784.5,-1166.25"/>
<polygon fill="#fa1f01" stroke="#fa1f01" stroke-width="3.88" points="787.93,-1166.05 784.5,-1156.25 781.07,-1166.05 787.93,-1166.05"/>
<text text-anchor="middle" x="801.5" y="-1179" font-family="Arial" font-size="10.00" fill="#fa1f01">96.94%</text>
<text text-anchor="middle" x="801.5" y="-1168" font-family="Arial" font-size="10.00" fill="#fa1f01">13220×</text>
</g>
<g id="node9" class="node">
<title>9</title>
<polygon fill="#fa1f01" stroke="#fa1f01" points="868,-1064 701,-1064 701,-1012 868,-1012 868,-1064"/>
<text text-anchor="middle" x="784.5" y="-1052" font-family="Arial" font-size="10.00" fill="#ffffff">game::check_if_there_is_a_winner</text>
<text text-anchor="middle" x="784.5" y="-1041" font-family="Arial" font-size="10.00" fill="#ffffff">96.94%</text>
<text text-anchor="middle" x="784.5" y="-1030" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-1019" font-family="Arial" font-size="10.00" fill="#ffffff">13221×</text>
</g>
<g id="edge7" class="edge">
<title>6&#45;&gt;9</title>
<path fill="none" stroke="#fa1f01" stroke-width="3.88" d="M784.5,-1103.93C784.5,-1094.74 784.5,-1084.17 784.5,-1074.25"/>
<polygon fill="#fa1f01" stroke="#fa1f01" stroke-width="3.88" points="787.93,-1074.05 784.5,-1064.25 781.07,-1074.05 787.93,-1074.05"/>
<text text-anchor="middle" x="801.5" y="-1087" font-family="Arial" font-size="10.00" fill="#fa1f01">96.93%</text>
<text text-anchor="middle" x="801.5" y="-1076" font-family="Arial" font-size="10.00" fill="#fa1f01">13220×</text>
</g>
<g id="node15" class="node">
<title>8</title>
<polygon fill="#fa1f01" stroke="#fa1f01" points="823,-972 746,-972 746,-920 823,-920 823,-972"/>
<text text-anchor="middle" x="784.5" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">is_checkmate</text>
<text text-anchor="middle" x="784.5" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">96.94%</text>
<text text-anchor="middle" x="784.5" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="784.5" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">26442×</text>
</g>
<g id="edge13" class="edge">
<title>9&#45;&gt;8</title>
<path fill="none" stroke="#fa1f01" stroke-width="3.88" d="M784.5,-1011.93C784.5,-1002.74 784.5,-992.17 784.5,-982.25"/>
<polygon fill="#fa1f01" stroke="#fa1f01" stroke-width="3.88" points="787.93,-982.05 784.5,-972.25 781.07,-982.05 787.93,-982.05"/>
<text text-anchor="middle" x="801.5" y="-995" font-family="Arial" font-size="10.00" fill="#fa1f01">96.94%</text>
<text text-anchor="middle" x="801.5" y="-984" font-family="Arial" font-size="10.00" fill="#fa1f01">26442×</text>
</g>
<g id="node10" class="node">
<title>7</title>
<polygon fill="#fa1f01" stroke="#fa1f01" points="814.5,-880 754.5,-880 754.5,-828 814.5,-828 814.5,-880"/>
<text text-anchor="middle" x="784.5" y="-868" font-family="Arial" font-size="10.00" fill="#ffffff">to_fen_str</text>
<text text-anchor="middle" x="784.5" y="-857" font-family="Arial" font-size="10.00" fill="#ffffff">96.94%</text>
<text text-anchor="middle" x="784.5" y="-846" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="784.5" y="-835" font-family="Arial" font-size="10.00" fill="#ffffff">26442×</text>
</g>
<g id="node11" class="node">
<title>11</title>
<polygon fill="#33be09" stroke="#33be09" points="610,-788 395,-788 395,-736 610,-736 610,-788"/>
<text text-anchor="middle" x="502.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">std::back_insert_iterator std::__regex_replace</text>
<text text-anchor="middle" x="502.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">55.88%</text>
<text text-anchor="middle" x="502.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(8.82%)</text>
<text text-anchor="middle" x="502.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge8" class="edge">
<title>7&#45;&gt;11</title>
<path fill="none" stroke="#33be09" stroke-width="2.24" d="M754.32,-843.37C715.01,-830.82 644.65,-808.37 588.28,-790.38"/>
<polygon fill="#33be09" stroke="#33be09" stroke-width="2.24" points="589.07,-787.87 581.13,-788.09 587.48,-792.88 589.07,-787.87"/>
<text text-anchor="middle" x="696.5" y="-811" font-family="Arial" font-size="10.00" fill="#33be09">55.88%</text>
<text text-anchor="middle" x="696.5" y="-800" font-family="Arial" font-size="10.00" fill="#33be09">211536×</text>
</g>
<g id="node12" class="node">
<title>16</title>
<polygon fill="#0c778e" stroke="#0c778e" points="816,-788 627,-788 627,-736 816,-736 816,-788"/>
<text text-anchor="middle" x="721.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">std::__cxx11::basic_regex::basic_regex</text>
<text text-anchor="middle" x="721.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">20.59%</text>
<text text-anchor="middle" x="721.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="721.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge9" class="edge">
<title>7&#45;&gt;16</title>
<path fill="none" stroke="#0c778e" stroke-width="0.82" d="M766.95,-827.93C759.17,-816.81 749.96,-803.65 741.87,-792.1"/>
<polygon fill="#0c778e" stroke="#0c778e" stroke-width="0.82" points="743.04,-791.03 739.17,-788.25 740.46,-792.84 743.04,-791.03"/>
<text text-anchor="middle" x="779.5" y="-811" font-family="Arial" font-size="10.00" fill="#0c778e">20.59%</text>
<text text-anchor="middle" x="779.5" y="-800" font-family="Arial" font-size="10.00" fill="#0c778e">211536×</text>
</g>
<g id="node13" class="node">
<title>21</title>
<polygon fill="#0d4983" stroke="#0d4983" points="891.5,-788 825.5,-788 825.5,-736 891.5,-736 891.5,-788"/>
<text text-anchor="middle" x="858.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">is_piece_at</text>
<text text-anchor="middle" x="858.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">12.65%</text>
<text text-anchor="middle" x="858.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(5.88%)</text>
<text text-anchor="middle" x="858.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">1702156×</text>
</g>
<g id="edge10" class="edge">
<title>7&#45;&gt;21</title>
<path fill="none" stroke="#0d4883" stroke-width="0.5" d="M805.11,-827.93C814.5,-816.52 825.64,-802.96 835.31,-791.2"/>
<polygon fill="#0d4883" stroke="#0d4883" stroke-width="0.5" points="836.46,-791.73 837.74,-788.25 834.57,-790.17 836.46,-791.73"/>
<text text-anchor="middle" x="852" y="-811" font-family="Arial" font-size="10.00" fill="#0d4883">12.58%</text>
<text text-anchor="middle" x="852" y="-800" font-family="Arial" font-size="10.00" fill="#0d4883">1692288×</text>
</g>
<g id="node14" class="node">
<title>26</title>
<polygon fill="#0d2279" stroke="#0d2279" points="972.5,-788 900.5,-788 900.5,-736 972.5,-736 972.5,-788"/>
<text text-anchor="middle" x="936.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">get_piece_at</text>
<text text-anchor="middle" x="936.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">4.98%</text>
<text text-anchor="middle" x="936.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="936.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">767390×</text>
</g>
<g id="edge11" class="edge">
<title>7&#45;&gt;26</title>
<path fill="none" stroke="#0d2279" stroke-width="0.5" d="M814.51,-844.99C832.92,-839.31 856.52,-830.64 875.5,-819 888.15,-811.24 900.52,-800.63 910.78,-790.73"/>
<polygon fill="#0d2279" stroke="#0d2279" stroke-width="0.5" points="911.69,-791.55 913.34,-788.23 909.98,-789.8 911.69,-791.55"/>
<text text-anchor="middle" x="921.5" y="-811" font-family="Arial" font-size="10.00" fill="#0d2279">4.95%</text>
<text text-anchor="middle" x="921.5" y="-800" font-family="Arial" font-size="10.00" fill="#0d2279">763020×</text>
</g>
<g id="node16" class="node">
<title>12</title>
<polygon fill="#0aad31" stroke="#0aad31" points="352.5,-696 174.5,-696 174.5,-644 352.5,-644 352.5,-696"/>
<text text-anchor="middle" x="263.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">bool std::__detail::__regex_algo_impl</text>
<text text-anchor="middle" x="263.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">44.08%</text>
<text text-anchor="middle" x="263.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="263.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">565658×</text>
</g>
<g id="edge15" class="edge">
<title>11&#45;&gt;12</title>
<path fill="none" stroke="#0aad31" stroke-width="1.76" d="M435.93,-735.93C404.98,-724.28 368.09,-710.39 336.4,-698.45"/>
<polygon fill="#0aad31" stroke="#0aad31" stroke-width="1.76" points="337.12,-696.26 330.13,-696.09 335.49,-700.58 337.12,-696.26"/>
<text text-anchor="middle" x="430.5" y="-719" font-family="Arial" font-size="10.00" fill="#0aad31">44.08%</text>
<text text-anchor="middle" x="430.5" y="-708" font-family="Arial" font-size="10.00" fill="#0aad31">565658×</text>
</g>
<g id="node17" class="node">
<title>30</title>
<polygon fill="#0d1977" stroke="#0d1977" points="643,-696 362,-696 362,-644 643,-644 643,-696"/>
<text text-anchor="middle" x="502.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">std::back_insert_iterator std::__cxx11::match_results::format</text>
<text text-anchor="middle" x="502.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="502.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="502.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">354122×</text>
</g>
<g id="edge16" class="edge">
<title>11&#45;&gt;30</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M502.5,-735.93C502.5,-724.71 502.5,-711.42 502.5,-699.8"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="503.73,-699.75 502.5,-696.25 501.28,-699.75 503.73,-699.75"/>
<text text-anchor="middle" x="521.5" y="-719" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="521.5" y="-708" font-family="Arial" font-size="10.00" fill="#0d1977">354122×</text>
</g>
<g id="node21" class="node">
<title>15</title>
<polygon fill="#0c778e" stroke="#0c778e" points="841,-696 652,-696 652,-644 841,-644 841,-696"/>
<text text-anchor="middle" x="746.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">std::__cxx11::basic_regex::_M_compile</text>
<text text-anchor="middle" x="746.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">20.59%</text>
<text text-anchor="middle" x="746.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="746.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge23" class="edge">
<title>16&#45;&gt;15</title>
<path fill="none" stroke="#0c778e" stroke-width="0.82" d="M728.46,-735.93C731.5,-725 735.08,-712.11 738.25,-700.7"/>
<polygon fill="#0c778e" stroke="#0c778e" stroke-width="0.82" points="739.8,-701.01 739.49,-696.25 736.76,-700.16 739.8,-701.01"/>
<text text-anchor="middle" x="756.5" y="-719" font-family="Arial" font-size="10.00" fill="#0c778e">20.59%</text>
<text text-anchor="middle" x="756.5" y="-708" font-family="Arial" font-size="10.00" fill="#0c778e">211536×</text>
</g>
<g id="node29" class="node">
<title>23</title>
<polygon fill="#0d357e" stroke="#0d357e" points="940,-696 875,-696 875,-644 940,-644 940,-696"/>
<text text-anchor="middle" x="907.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">operator==</text>
<text text-anchor="middle" x="907.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">8.82%</text>
<text text-anchor="middle" x="907.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(8.82%)</text>
<text text-anchor="middle" x="907.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">49962267×</text>
</g>
<g id="edge31" class="edge">
<title>21&#45;&gt;23</title>
<path fill="none" stroke="#0d2b7b" stroke-width="0.5" d="M858.81,-735.78C859.87,-725.68 862.28,-714.27 867.5,-705 868.85,-702.6 870.44,-700.29 872.2,-698.08"/>
<polygon fill="#0d2b7b" stroke="#0d2b7b" stroke-width="0.5" points="873.36,-698.61 874.69,-695.14 871.49,-697.02 873.36,-698.61"/>
<text text-anchor="middle" x="892" y="-719" font-family="Arial" font-size="10.00" fill="#0d2b7b">6.77%</text>
<text text-anchor="middle" x="892" y="-708" font-family="Arial" font-size="10.00" fill="#0d2b7b">38321870×</text>
</g>
<g id="edge34" class="edge">
<title>26&#45;&gt;23</title>
<path fill="none" stroke="#0d1575" stroke-width="0.5" d="M928.42,-735.93C924.81,-724.71 920.52,-711.42 916.78,-699.8"/>
<polygon fill="#0d1575" stroke="#0d1575" stroke-width="0.5" points="917.87,-699.2 915.64,-696.25 915.54,-699.95 917.87,-699.2"/>
<text text-anchor="middle" x="949" y="-719" font-family="Arial" font-size="10.00" fill="#0d1575">2.04%</text>
<text text-anchor="middle" x="949" y="-708" font-family="Arial" font-size="10.00" fill="#0d1575">11544177×</text>
</g>
<g id="edge12" class="edge">
<title>8&#45;&gt;7</title>
<path fill="none" stroke="#fa1f01" stroke-width="3.88" d="M784.5,-919.93C784.5,-910.74 784.5,-900.17 784.5,-890.25"/>
<polygon fill="#fa1f01" stroke="#fa1f01" stroke-width="3.88" points="787.93,-890.05 784.5,-880.25 781.07,-890.05 787.93,-890.05"/>
<text text-anchor="middle" x="801.5" y="-903" font-family="Arial" font-size="10.00" fill="#fa1f01">96.94%</text>
<text text-anchor="middle" x="801.5" y="-892" font-family="Arial" font-size="10.00" fill="#fa1f01">26442×</text>
</g>
<g id="node18" class="node">
<title>13</title>
<polygon fill="#0ba653" stroke="#0ba653" points="163.5,-604 5.5,-604 5.5,-552 163.5,-552 163.5,-604"/>
<text text-anchor="middle" x="84.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Executor::_M_dfs</text>
<text text-anchor="middle" x="84.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">38.40%</text>
<text text-anchor="middle" x="84.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(23.53%)</text>
<text text-anchor="middle" x="84.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">32779040×</text>
</g>
<g id="edge17" class="edge">
<title>12&#45;&gt;13</title>
<path fill="none" stroke="#0ba653" stroke-width="1.54" d="M213.64,-643.93C190.75,-632.42 163.53,-618.73 139.99,-606.9"/>
<polygon fill="#0ba653" stroke="#0ba653" stroke-width="1.54" points="140.92,-604.94 134.4,-604.09 138.97,-608.82 140.92,-604.94"/>
<text text-anchor="middle" x="220" y="-627" font-family="Arial" font-size="10.00" fill="#0ba653">38.40%</text>
<text text-anchor="middle" x="220" y="-616" font-family="Arial" font-size="10.00" fill="#0ba653">12388372×</text>
</g>
<g id="node19" class="node">
<title>25</title>
<polygon fill="#0d267a" stroke="#0d267a" points="407,-604 240,-604 240,-552 407,-552 407,-604"/>
<text text-anchor="middle" x="323.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">void std::vector::_M_realloc_insert</text>
<text text-anchor="middle" x="323.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">5.88%</text>
<text text-anchor="middle" x="323.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(5.88%)</text>
<text text-anchor="middle" x="323.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">12823476×</text>
</g>
<g id="edge18" class="edge">
<title>12&#45;&gt;25</title>
<path fill="none" stroke="#0d267a" stroke-width="0.5" d="M280.21,-643.93C287.82,-632.52 296.86,-618.96 304.7,-607.2"/>
<polygon fill="#0d267a" stroke="#0d267a" stroke-width="0.5" points="305.75,-607.84 306.67,-604.25 303.71,-606.48 305.75,-607.84"/>
<text text-anchor="middle" x="326" y="-627" font-family="Arial" font-size="10.00" fill="#0d267a">5.68%</text>
<text text-anchor="middle" x="326" y="-616" font-family="Arial" font-size="10.00" fill="#0d267a">12388372×</text>
</g>
<g id="edge19" class="edge">
<title>13&#45;&gt;13</title>
<path fill="none" stroke="#0ba653" stroke-width="1.54" d="M163.7,-584.26C169.17,-582.83 172.5,-580.74 172.5,-578 172.5,-576.46 171.45,-575.12 169.55,-574"/>
<polygon fill="#0ba653" stroke="#0ba653" stroke-width="1.54" points="170.26,-571.94 163.7,-571.74 168.7,-575.99 170.26,-571.94"/>
<text text-anchor="middle" x="197" y="-575.5" font-family="Arial" font-size="10.00" fill="#0ba653">20390668×</text>
</g>
<g id="node20" class="node">
<title>18</title>
<polygon fill="#0c5486" stroke="#0c5486" points="169,-512 0,-512 0,-460 169,-460 169,-512"/>
<text text-anchor="middle" x="84.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::_Function_handler::_M_invoke</text>
<text text-anchor="middle" x="84.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">14.71%</text>
<text text-anchor="middle" x="84.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(14.71%)</text>
<text text-anchor="middle" x="84.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">19470888×</text>
</g>
<g id="edge20" class="edge">
<title>13&#45;&gt;18</title>
<path fill="none" stroke="#0c5486" stroke-width="0.59" d="M84.5,-551.93C84.5,-540.81 84.5,-527.65 84.5,-516.1"/>
<polygon fill="#0c5486" stroke="#0c5486" stroke-width="0.59" points="85.83,-516.05 84.5,-512.25 83.17,-516.05 85.83,-516.05"/>
<text text-anchor="middle" x="109" y="-535" font-family="Arial" font-size="10.00" fill="#0c5486">14.71%</text>
<text text-anchor="middle" x="109" y="-524" font-family="Arial" font-size="10.00" fill="#0c5486">19470888×</text>
</g>
<g id="node22" class="node">
<title>17</title>
<polygon fill="#0c778e" stroke="#0c778e" points="831.5,-604 661.5,-604 661.5,-552 831.5,-552 831.5,-604"/>
<text text-anchor="middle" x="746.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_Compiler</text>
<text text-anchor="middle" x="746.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">20.59%</text>
<text text-anchor="middle" x="746.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="746.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge22" class="edge">
<title>15&#45;&gt;17</title>
<path fill="none" stroke="#0c778e" stroke-width="0.82" d="M746.5,-643.93C746.5,-633.1 746.5,-620.34 746.5,-609.01"/>
<polygon fill="#0c778e" stroke="#0c778e" stroke-width="0.82" points="748.08,-608.75 746.5,-604.25 744.93,-608.75 748.08,-608.75"/>
<text text-anchor="middle" x="765.5" y="-627" font-family="Arial" font-size="10.00" fill="#0c778e">20.59%</text>
<text text-anchor="middle" x="765.5" y="-616" font-family="Arial" font-size="10.00" fill="#0c778e">211536×</text>
</g>
<g id="node23" class="node">
<title>20</title>
<polygon fill="#0c5486" stroke="#0c5486" points="632,-512 441,-512 441,-460 632,-460 632,-512"/>
<text text-anchor="middle" x="536.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_disjunction</text>
<text text-anchor="middle" x="536.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">14.71%</text>
<text text-anchor="middle" x="536.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="536.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge24" class="edge">
<title>17&#45;&gt;20</title>
<path fill="none" stroke="#0c5486" stroke-width="0.59" d="M688,-551.93C660.24,-540.03 627.05,-525.81 598.82,-513.71"/>
<polygon fill="#0c5486" stroke="#0c5486" stroke-width="0.59" points="599.06,-512.37 595.05,-512.09 598.02,-514.81 599.06,-512.37"/>
<text text-anchor="middle" x="685.5" y="-535" font-family="Arial" font-size="10.00" fill="#0c5486">14.71%</text>
<text text-anchor="middle" x="685.5" y="-524" font-family="Arial" font-size="10.00" fill="#0c5486">211536×</text>
</g>
<g id="node24" class="node">
<title>31</title>
<polygon fill="#0d1977" stroke="#0d1977" points="851.5,-512 641.5,-512 641.5,-460 851.5,-460 851.5,-512"/>
<text text-anchor="middle" x="746.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_NFA::_M_insert_subexpr_end</text>
<text text-anchor="middle" x="746.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="746.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="746.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge25" class="edge">
<title>17&#45;&gt;31</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M746.5,-551.93C746.5,-540.71 746.5,-527.42 746.5,-515.8"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="747.73,-515.75 746.5,-512.25 745.28,-515.75 747.73,-515.75"/>
<text text-anchor="middle" x="765.5" y="-535" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="765.5" y="-524" font-family="Arial" font-size="10.00" fill="#0d1977">211536×</text>
</g>
<g id="node25" class="node">
<title>33</title>
<polygon fill="#0d1977" stroke="#0d1977" points="1024.5,-512 860.5,-512 860.5,-460 1024.5,-460 1024.5,-512"/>
<text text-anchor="middle" x="942.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Scanner::_Scanner</text>
<text text-anchor="middle" x="942.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="942.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="942.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge26" class="edge">
<title>17&#45;&gt;33</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M801.1,-551.93C827.11,-539.98 858.24,-525.69 884.66,-513.56"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="885.19,-514.67 887.86,-512.09 884.16,-512.44 885.19,-514.67"/>
<text text-anchor="middle" x="886.5" y="-535" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="886.5" y="-524" font-family="Arial" font-size="10.00" fill="#0d1977">211536×</text>
</g>
<g id="node26" class="node">
<title>19</title>
<polygon fill="#0c5486" stroke="#0c5486" points="631.5,-420 441.5,-420 441.5,-368 631.5,-368 631.5,-420"/>
<text text-anchor="middle" x="536.5" y="-408" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_alternative</text>
<text text-anchor="middle" x="536.5" y="-397" font-family="Arial" font-size="10.00" fill="#ffffff">14.71%</text>
<text text-anchor="middle" x="536.5" y="-386" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="536.5" y="-375" font-family="Arial" font-size="10.00" fill="#ffffff">423072×</text>
</g>
<g id="edge30" class="edge">
<title>20&#45;&gt;19</title>
<path fill="none" stroke="#0c5486" stroke-width="0.59" d="M536.5,-459.93C536.5,-448.81 536.5,-435.65 536.5,-424.1"/>
<polygon fill="#0c5486" stroke="#0c5486" stroke-width="0.59" points="537.83,-424.05 536.5,-420.25 535.17,-424.05 537.83,-424.05"/>
<text text-anchor="middle" x="555.5" y="-443" font-family="Arial" font-size="10.00" fill="#0c5486">14.71%</text>
<text text-anchor="middle" x="555.5" y="-432" font-family="Arial" font-size="10.00" fill="#0c5486">211536×</text>
</g>
<g id="node33" class="node">
<title>32</title>
<polygon fill="#0d1977" stroke="#0d1977" points="1053,-420 832,-420 832,-368 1053,-368 1053,-420"/>
<text text-anchor="middle" x="942.5" y="-408" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Scanner::_M_eat_escape_ecma</text>
<text text-anchor="middle" x="942.5" y="-397" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="942.5" y="-386" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="942.5" y="-375" font-family="Arial" font-size="10.00" fill="#ffffff">211536×</text>
</g>
<g id="edge36" class="edge">
<title>33&#45;&gt;32</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M942.5,-459.93C942.5,-448.71 942.5,-435.42 942.5,-423.8"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="943.73,-423.75 942.5,-420.25 941.28,-423.75 943.73,-423.75"/>
<text text-anchor="middle" x="961.5" y="-443" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="961.5" y="-432" font-family="Arial" font-size="10.00" fill="#0d1977">211536×</text>
</g>
<g id="edge27" class="edge">
<title>19&#45;&gt;19</title>
<path fill="none" stroke="#0c5486" stroke-width="0.59" d="M631.64,-399.9C637.18,-398.48 640.5,-396.52 640.5,-394 640.5,-392.11 638.63,-390.54 635.36,-389.27"/>
<polygon fill="#0c5486" stroke="#0c5486" stroke-width="0.59" points="635.66,-387.97 631.64,-388.1 634.87,-390.51 635.66,-387.97"/>
<text text-anchor="middle" x="659.5" y="-391.5" font-family="Arial" font-size="10.00" fill="#0c5486">211536×</text>
</g>
<g id="node27" class="node">
<title>22</title>
<polygon fill="#0d4482" stroke="#0d4482" points="532,-328 347,-328 347,-276 532,-276 532,-328"/>
<text text-anchor="middle" x="439.5" y="-316" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_quantifier</text>
<text text-anchor="middle" x="439.5" y="-305" font-family="Arial" font-size="10.00" fill="#ffffff">11.76%</text>
<text text-anchor="middle" x="439.5" y="-294" font-family="Arial" font-size="10.00" fill="#ffffff">(5.88%)</text>
<text text-anchor="middle" x="439.5" y="-283" font-family="Arial" font-size="10.00" fill="#ffffff">423072×</text>
</g>
<g id="edge28" class="edge">
<title>19&#45;&gt;22</title>
<path fill="none" stroke="#0d4482" stroke-width="0.5" d="M509.48,-367.93C497.08,-356.42 482.32,-342.73 469.57,-330.9"/>
<polygon fill="#0d4482" stroke="#0d4482" stroke-width="0.5" points="470.11,-329.73 466.71,-328.25 468.44,-331.53 470.11,-329.73"/>
<text text-anchor="middle" x="519.5" y="-351" font-family="Arial" font-size="10.00" fill="#0d4482">11.76%</text>
<text text-anchor="middle" x="519.5" y="-340" font-family="Arial" font-size="10.00" fill="#0d4482">423072×</text>
</g>
<g id="node28" class="node">
<title>29</title>
<polygon fill="#0d1977" stroke="#0d1977" points="726,-328 541,-328 541,-276 726,-276 726,-328"/>
<text text-anchor="middle" x="633.5" y="-316" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_Compiler::_M_assertion</text>
<text text-anchor="middle" x="633.5" y="-305" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="633.5" y="-294" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="633.5" y="-283" font-family="Arial" font-size="10.00" fill="#ffffff">423072×</text>
</g>
<g id="edge29" class="edge">
<title>19&#45;&gt;29</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M563.52,-367.93C575.92,-356.42 590.68,-342.73 603.43,-330.9"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="604.56,-331.53 606.29,-328.25 602.89,-329.73 604.56,-331.53"/>
<text text-anchor="middle" x="616.5" y="-351" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="616.5" y="-340" font-family="Arial" font-size="10.00" fill="#0d1977">423072×</text>
</g>
<g id="node30" class="node">
<title>24</title>
<polygon fill="#0d267a" stroke="#0d267a" points="524.5,-236 354.5,-236 354.5,-184 524.5,-184 524.5,-236"/>
<text text-anchor="middle" x="439.5" y="-224" font-family="Arial" font-size="10.00" fill="#ffffff">std::__detail::_StateSeq::_M_clone</text>
<text text-anchor="middle" x="439.5" y="-213" font-family="Arial" font-size="10.00" fill="#ffffff">5.88%</text>
<text text-anchor="middle" x="439.5" y="-202" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="439.5" y="-191" font-family="Arial" font-size="10.00" fill="#ffffff">951912×</text>
</g>
<g id="edge32" class="edge">
<title>22&#45;&gt;24</title>
<path fill="none" stroke="#0d267a" stroke-width="0.5" d="M439.5,-275.93C439.5,-264.71 439.5,-251.42 439.5,-239.8"/>
<polygon fill="#0d267a" stroke="#0d267a" stroke-width="0.5" points="440.73,-239.75 439.5,-236.25 438.28,-239.75 440.73,-239.75"/>
<text text-anchor="middle" x="458.5" y="-259" font-family="Arial" font-size="10.00" fill="#0d267a">5.88%</text>
<text text-anchor="middle" x="458.5" y="-248" font-family="Arial" font-size="10.00" fill="#0d267a">951912×</text>
</g>
<g id="node31" class="node">
<title>28</title>
<polygon fill="#0d1977" stroke="#0d1977" points="548.5,-144 330.5,-144 330.5,-92 548.5,-92 548.5,-144"/>
<text text-anchor="middle" x="439.5" y="-132" font-family="Arial" font-size="10.00" fill="#ffffff">std::_Sp_counted_ptr_inplace::_M_get_deleter</text>
<text text-anchor="middle" x="439.5" y="-121" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="439.5" y="-110" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="439.5" y="-99" font-family="Arial" font-size="10.00" fill="#ffffff">951912×</text>
</g>
<g id="edge33" class="edge">
<title>24&#45;&gt;28</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M439.5,-183.93C439.5,-172.71 439.5,-159.42 439.5,-147.8"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="440.73,-147.75 439.5,-144.25 438.28,-147.75 440.73,-147.75"/>
<text text-anchor="middle" x="458.5" y="-167" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="458.5" y="-156" font-family="Arial" font-size="10.00" fill="#0d1977">951912×</text>
</g>
<g id="node32" class="node">
<title>27</title>
<polygon fill="#0d1977" stroke="#0d1977" points="524,-52 355,-52 355,0 524,0 524,-52"/>
<text text-anchor="middle" x="439.5" y="-40" font-family="Arial" font-size="10.00" fill="#ffffff">std::_Function_handler::_M_invoke</text>
<text text-anchor="middle" x="439.5" y="-29" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="439.5" y="-18" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
<text text-anchor="middle" x="439.5" y="-7" font-family="Arial" font-size="10.00" fill="#ffffff">951912×</text>
</g>
<g id="edge35" class="edge">
<title>28&#45;&gt;27</title>
<path fill="none" stroke="#0d1977" stroke-width="0.5" d="M439.5,-91.93C439.5,-80.71 439.5,-67.42 439.5,-55.8"/>
<polygon fill="#0d1977" stroke="#0d1977" stroke-width="0.5" points="440.73,-55.75 439.5,-52.25 438.28,-55.75 440.73,-55.75"/>
<text text-anchor="middle" x="458.5" y="-75" font-family="Arial" font-size="10.00" fill="#0d1977">2.94%</text>
<text text-anchor="middle" x="458.5" y="-64" font-family="Arial" font-size="10.00" fill="#0d1977">951912×</text>
</g>
<g id="node34" class="node">
<title>34</title>
<polygon fill="#0d1977" stroke="#0d1977" points="868.5,-1697 818.5,-1697 818.5,-1656 868.5,-1656 868.5,-1697"/>
<text text-anchor="middle" x="843.5" y="-1685" font-family="Arial" font-size="10.00" fill="#ffffff">_init</text>
<text text-anchor="middle" x="843.5" y="-1674" font-family="Arial" font-size="10.00" fill="#ffffff">2.94%</text>
<text text-anchor="middle" x="843.5" y="-1663" font-family="Arial" font-size="10.00" fill="#ffffff">(2.94%)</text>
</g>
</g>
</svg>

