#pragma once

#include "pigeon/ProjectGenerator.h"

#include <wx/choice.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/wx.h>

// The window is a thin form over ProjectGenerator. Template discovery, file
// copy, and placeholder replacement live in the pigeon library so the CLI
// (tools/pigeon-gen.cpp) does the same work without wxWidgets.
class ProjectPigeonFrame : public wxFrame {
public:
  ProjectPigeonFrame();

private:
  void ReloadDescription();
  void OnTemplateChange(wxCommandEvent& event);
  void OnBrowse(wxCommandEvent& event);
  void OnGenerate(wxCommandEvent& event);

  pigeon::ProjectGenerator generator_;

  wxChoice* templateChoice_ = nullptr;
  wxStaticText* description_ = nullptr;
  wxChoice* standardChoice_ = nullptr;
  wxTextCtrl* nameCtrl_ = nullptr;
  wxTextCtrl* pathCtrl_ = nullptr;
};
