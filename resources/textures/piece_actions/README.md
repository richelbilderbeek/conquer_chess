# piece_actions

| File                     | Image                                         |
| ------------------------ | --------------------------------------------- |
| <attack.png>             | ![attack.png](attack.png)                     |
| <castle_kingside.png>    | ![castle_kingside.png](castle_kingside.png)   |
| <castle_queenside.png>   | ![castle_queenside.png](castle_queenside.png) |
| <move.png>               | ![move.png](move.png)                         |
| <select.png>             | ![select.png](select.png)                     |
| <unselect.png>           | ![unselect.png](unselect.png)                 |

No image is stored twice (R4.9), so some piece actions use another image:

| Piece action        | Image                                       |
| ------------------- | ------------------------------------------- |
| `attack_en_passant` | `attack.png`                                |
| `promote_to_bishop` | `../pieces/classic_white_bishop.png`        |
| `promote_to_knight` | `../pieces/classic_white_knight.png`        |
| `promote_to_queen`  | `../pieces/classic_white_queen.png`         |
| `promote_to_rook`   | `../pieces/classic_white_rook.png`          |
