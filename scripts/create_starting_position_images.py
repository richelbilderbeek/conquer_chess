#!/usr/bin/env python3
"""Create an image of each starting position, as shown at requirement R16.2.

The starting positions are those of `starting_position_type`
in `include/starting_position_type.h`, where each FEN string below
is the one created by `to_fen_str(get_starting_pieces(t))`.
The images are created in `docs/images/starting_positions`.

Usage, from the project root:

    pip install chess
    python3 scripts/create_starting_position_images.py
"""
import pathlib

import chess
import chess.svg

FOLDER = pathlib.Path('docs/images/starting_positions')

# The name in the code, the English name and the FEN string of each starting position
STARTING_POSITIONS = [
    ('before_en_passant', 'Before en passant', '4k3/1p6/8/P1P5/5p1p/8/6P1/4K3'),
    ('before_scholars_mate', 'Before scholars mate', 'r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR'),
    ('bishop_and_knight_end_game', 'Bishop and knight end game', '8/8/4K3/8/2N3B1/8/3k4/8'),
    ('kasparov_vs_topalov', 'Kasparov vs Topalov', '3r3r/1R3p1p/p4Qp1/1p6/kPq5/P4PPB/2P4P/1K6'),
    ('kings_only', 'Kings only', '4k3/8/8/8/8/8/8/4K3'),
    ('pawn_all_out_assault', 'Pawn all out assault', 'rnbqkbnr/8/8/pppppppp/PPPPPPPP/8/8/RNBQKBNR'),
    ('pawns_at_promotion', 'Pawns at promotion', 'P3k3/8/8/8/8/8/8/4K2p'),
    ('pawns_near_promotion', 'Pawns near promotion', '4k3/P7/8/8/8/8/7p/4K3'),
    ('pawns_nearly_near_promotion', 'Pawns nearly near promotion', '4k3/8/P7/8/8/7p/8/4K3'),
    ('queen_end_game', 'Queen end game', '3qk3/8/8/8/8/8/8/3QK3'),
    ('ready_to_castle', 'Ready to castle', 'r3k2r/8/8/8/8/8/8/R3K2R'),
    ('ready_to_not_castle', 'Ready to not castle', 'r3k2r/pppppppp/2N4N/8/8/2n4n/PPPPPPPP/R3K2R'),
    ('standard', 'Standard', 'rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR'),
]


def main():
    FOLDER.mkdir(parents=True, exist_ok=True)
    for name, _, fen in STARTING_POSITIONS:
        svg = chess.svg.board(chess.Board(fen + ' w - - 0 1'), size=200)
        (FOLDER / f'{name}.svg').write_text(svg, encoding='utf-8')
    print(f'Created {len(STARTING_POSITIONS)} images in {FOLDER}')


main()
