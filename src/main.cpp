#include "ui/ProjectPigeonFrame.h"

#include <wx/wx.h>

class PigeonApp : public wxApp {
public:
  bool OnInit() override;
};

wxIMPLEMENT_APP(PigeonApp);

bool PigeonApp::OnInit() {
  try {
    auto* frame = new ProjectPigeonFrame();
    frame->Show(true);
    return true;
  } catch (const std::exception& ex) {
    wxMessageBox(wxString::FromUTF8(ex.what()), "Pigeon Forge", wxOK | wxICON_ERROR);
    return false;
  }
}
