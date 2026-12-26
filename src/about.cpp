#include "about.h"

#include <SFML/System/String.hpp>
#include <cassert>
#include <ctime>
#include <string>
#include <vector>
std::wstring get_author_name() noexcept
{
  return L"Richèl Bilderbeek";
}

std::string get_discord_url() noexcept
{
  return "https://discord.gg/ExXmWjkmbp";
}

std::string get_homepage_url() noexcept
{
  return "https://richelbilderbeek.github.io/conquer_chess/";
}

int get_current_year()
{
  const std::time_t now{std::time(nullptr)};
  std::tm local_time{};
#ifdef _WIN32
  localtime_s(&local_time, &now);
#else
  localtime_r(&now, &local_time);
#endif
  constexpr int first_year_of_tm{1900};
  return local_time.tm_year + first_year_of_tm;
}

std::string get_development_years_str(const int current_year)
{
  // The year development started
  constexpr int first_year{2022};
  return std::to_string(first_year) + "-" + std::to_string(current_year);
}

std::string get_licence_name() noexcept
{
  return "GPL-3.0";
}

std::vector<sf::String> get_contributor_names() noexcept
{
  return {
    sf::String(L"Björn Engström"),
    sf::String(L"Herman Adsten"),
    sf::String(L"Johanna Söderström"),
    sf::String(L"Leonid Rutkowski")
  };
}

// Tests use literal values, and assume values are present, and can be long: NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
void test_about()
{
#ifndef NDEBUG
  // get_author_name
  {
    assert(get_author_name().length() > 10);
  }
  // `R13.1`: The 'About' screen shows the URL of the Discord server
  {
    assert(get_discord_url() == "https://discord.gg/ExXmWjkmbp");
  }
  // get_homepage_url
  {
    assert(get_homepage_url().length() > 10);
  }
  /// Tests R13.5: The 'About' screen shows when the game has been under development,
  /// which is from 2022 to the present, e.g. 2022-2026
  {
    assert(get_development_years_str(2026) == "2022-2026");
    assert(get_development_years_str(2030) == "2022-2030");
    assert(get_development_years_str(get_current_year()).find("2022-") == 0);
    assert(get_current_year() >= 2026);
  }
  /// Tests R13.4: The 'About' screen shows the licence
  {
    assert(get_licence_name() == "GPL-3.0");
  }
  // get_contributor_names
  {
    assert(get_contributor_names().size() == 4);
  }
#endif // NDEBUG
  // NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers,bugprone-unchecked-optional-access,cert-msc32-c,cert-msc51-cpp,readability-function-size,google-readability-function-size,hicpp-function-size)
}

