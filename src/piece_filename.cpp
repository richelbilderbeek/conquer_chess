#include "piece_filename.h"

#include "chess_color.h"
#include "piece_type.h"
#include "race.h"

#include <sstream>
#include <string>

std::string get_piece_filename(const race r, const chess_color color, const piece_type type)
{
  std::stringstream s;
  s << "resources/textures/pieces/" << r << "_" << color << "_" << type;
  // R37.4: a PNG with a transparent background
  if (r == race::classic)
  {
    s << "_with_contour.png";
  }
  else
  {
    s << ".png";
  }
  return s.str();
}
