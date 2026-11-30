// WebAssembly interface to PreDickAdvocaTor,
// used by the 'Run' page of the website.
//
// Build with ./scripts/build_wasm.sh
#include "predickadvocatormaindialog.h"

#include <memory>
#include <string>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

namespace {

std::unique_ptr<ribi::PreDickAdvocaTorMainDialog> dialog;
const std::vector<std::string> team_names {
  ribi::PreDickAdvocaTorMainDialog::GetTeamNames()
};

} //~namespace

extern "C" {

/// Create the predictions for a lucky number
EMSCRIPTEN_KEEPALIVE void predickadvocator_set_seed(const int seed)
{
  dialog.reset(new ribi::PreDickAdvocaTorMainDialog(seed));
}

EMSCRIPTEN_KEEPALIVE int predickadvocator_get_n_teams()
{
  return static_cast<int>(team_names.size());
}

EMSCRIPTEN_KEEPALIVE const char * predickadvocator_get_team_name(const int i)
{
  if (i < 0 || i >= predickadvocator_get_n_teams()) return "";
  return team_names[i].c_str();
}

/// The number of goals team i scores against team j.
/// Returns -1 if the input is invalid or no seed has been set
EMSCRIPTEN_KEEPALIVE int predickadvocator_get_score(const int i, const int j)
{
  const int n = predickadvocator_get_n_teams();
  if (!dialog || i < 0 || j < 0 || i >= n || j >= n || i == j) return -1;
  return dialog->GetTeamScores()[i][j];
}

} //~extern "C"
