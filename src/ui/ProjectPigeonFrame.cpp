#include "ui/ProjectPigeonFrame.h"

#include "pigeon/Paths.h"

#include <filesystem>
#include <wx/dirdlg.h>

namespace {

wxString Utf8(const std::string& text) {
  return wxString::FromUTF8(text.data(), text.size());
}

std::string ToUtf8(const wxString& text) {
  const wxScopedCharBuffer buffer = text.ToUTF8();
  if (!buffer) {
    return {};
  }
  return std::string(buffer.data(), buffer.length());
}

}  // namespace

ProjectPigeonFrame::ProjectPigeonFrame()
    : wxFrame(nullptr, wxID_ANY, "Pigeon Forge", wxDefaultPosition, wxSize(640, 520)),
      generator_(pigeon::FindAssetsRoot()) {
  const wxColour background(30, 32, 34);
  const wxColour foreground(230, 230, 232);
  const wxColour field(45, 47, 49);
  const wxColour accent(88, 140, 235);

  SetBackgroundColour(background);
  SetForegroundColour(foreground);
  SetMinSize(wxSize(560, 460));

  namespace fs = std::filesystem;
  const fs::path images = generator_.AssetsRoot() / "images";
  const fs::path iconPath = images / "pigeon.ico";
  if (fs::is_regular_file(iconPath)) {
    wxIcon icon;
    if (icon.LoadFile(iconPath.string(), wxBITMAP_TYPE_ICO)) {
      SetIcon(icon);
    }
  }

  auto styleText = [&](wxWindow* window) {
    window->SetForegroundColour(foreground);
    window->SetBackgroundColour(field);
  };

  wxStaticBitmap* logo = nullptr;
  const fs::path logoPath = images / "pigeon_64.png";
  if (fs::is_regular_file(logoPath)) {
    wxBitmap bitmap;
    if (bitmap.LoadFile(logoPath.string(), wxBITMAP_TYPE_PNG) && bitmap.IsOk()) {
      logo = new wxStaticBitmap(this, wxID_ANY, bitmap);
    }
  }

  auto* title = new wxStaticText(this, wxID_ANY, "Pigeon Forge");
  title->SetFont(wxFont(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
  title->SetForegroundColour(accent);

  auto* subtitle = new wxStaticText(this, wxID_ANY, "C++ starters you can build on");
  subtitle->SetForegroundColour(foreground);

  templateChoice_ = new wxChoice(this, wxID_ANY);
  for (const auto& info : generator_.Templates()) {
    templateChoice_->Append(Utf8(info.name));
  }
  if (templateChoice_->GetCount() > 0) {
    templateChoice_->SetSelection(0);
  }
  styleText(templateChoice_);
  templateChoice_->Bind(wxEVT_CHOICE, &ProjectPigeonFrame::OnTemplateChange, this);

  description_ = new wxStaticText(this, wxID_ANY, wxEmptyString);
  description_->SetForegroundColour(wxColour(180, 184, 188));

  wxArrayString standards;
  standards.Add("C++17");
  standards.Add("C++20");
  standards.Add("C++23");
  standardChoice_ = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxSize(120, -1), standards);
  standardChoice_->SetSelection(1);
  styleText(standardChoice_);

  nameCtrl_ = new wxTextCtrl(this, wxID_ANY, "MyProject");
  pathCtrl_ = new wxTextCtrl(this, wxID_ANY);
  styleText(nameCtrl_);
  styleText(pathCtrl_);

  auto* browse = new wxButton(this, wxID_ANY, "Browse...");
  browse->SetBackgroundColour(wxColour(50, 52, 54));
  browse->SetForegroundColour(foreground);
  browse->Bind(wxEVT_BUTTON, &ProjectPigeonFrame::OnBrowse, this);

  auto* generate = new wxButton(this, wxID_ANY, "Generate");
  generate->SetBackgroundColour(accent);
  generate->SetForegroundColour(wxColour(255, 255, 255));
  generate->SetDefault();
  generate->Bind(wxEVT_BUTTON, &ProjectPigeonFrame::OnGenerate, this);

  auto* form = new wxFlexGridSizer(2, wxSize(8, 8));
  form->AddGrowableCol(1, 1);

  auto addRow = [&](const wxString& label, wxWindow* fieldWindow) {
    auto* text = new wxStaticText(this, wxID_ANY, label);
    text->SetForegroundColour(foreground);
    form->Add(text, 0, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    form->Add(fieldWindow, 1, wxEXPAND);
  };

  addRow("Template:", templateChoice_);
  addRow("C++ standard:", standardChoice_);
  addRow("Project name:", nameCtrl_);

  auto* locationLabel = new wxStaticText(this, wxID_ANY, "Location:");
  locationLabel->SetForegroundColour(foreground);
  form->Add(locationLabel, 0, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
  auto* pathRow = new wxBoxSizer(wxHORIZONTAL);
  pathRow->Add(pathCtrl_, 1, wxEXPAND);
  pathRow->Add(browse, 0, wxLEFT, 6);
  form->Add(pathRow, 1, wxEXPAND);

  auto* root = new wxBoxSizer(wxVERTICAL);
  root->AddSpacer(12);
  if (logo != nullptr) {
    root->Add(logo, 0, wxALIGN_CENTER | wxBOTTOM, 6);
  }
  root->Add(title, 0, wxALIGN_CENTER);
  root->Add(subtitle, 0, wxALIGN_CENTER | wxBOTTOM, 12);
  root->Add(form, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);
  root->Add(description_, 0, wxEXPAND | wxALL, 20);
  root->AddStretchSpacer(1);
  root->Add(generate, 0, wxALIGN_CENTER | wxBOTTOM, 18);
  SetSizer(root);

  ReloadDescription();
}

void ProjectPigeonFrame::ReloadDescription() {
  const int index = templateChoice_->GetSelection();
  const auto& templates = generator_.Templates();
  wxString text = "No templates found.";
  if (index >= 0 && static_cast<std::size_t>(index) < templates.size()) {
    text = Utf8(templates[static_cast<std::size_t>(index)].description);
  }
  description_->SetLabel(text);
  description_->Wrap(560);
  Layout();
}

void ProjectPigeonFrame::OnTemplateChange(wxCommandEvent&) {
  ReloadDescription();
}

void ProjectPigeonFrame::OnBrowse(wxCommandEvent&) {
  wxDirDialog dialog(this, "Select the folder to create the project in",
                     pathCtrl_->GetValue(), wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
  if (dialog.ShowModal() == wxID_OK) {
    pathCtrl_->SetValue(dialog.GetPath());
  }
}

void ProjectPigeonFrame::OnGenerate(wxCommandEvent&) {
  const int index = templateChoice_->GetSelection();
  const auto& templates = generator_.Templates();
  if (index < 0 || static_cast<std::size_t>(index) >= templates.size()) {
    wxMessageBox("Pick a template.", "Pigeon Forge", wxOK | wxICON_WARNING);
    return;
  }

  pigeon::GenerateRequest request;
  request.templateId = templates[static_cast<std::size_t>(index)].id;
  request.projectName = ToUtf8(nameCtrl_->GetValue());
  request.parentDirectory = ToUtf8(pathCtrl_->GetValue());

  // The combo shows "C++20"; the templates expect the number on its own.
  const wxString standard = standardChoice_->GetStringSelection();
  request.cxxStandard = ToUtf8(standard.Mid(3));

  try {
    const pigeon::GenerateResult result = generator_.Generate(request);
    const wxString where = Utf8(result.projectDirectory.string());
    wxMessageBox("Created " + Utf8(request.projectName) + "\n" + where +
                     "\n\nNext, from that folder:\n"
                     "  ./scripts/configure.sh\n"
                     "  ./scripts/build.sh\n"
                     "  ./scripts/run.sh\n\n"
                     "On Windows, use the scripts with the .ps1 extension.",
                 "Pigeon Forge", wxOK | wxICON_INFORMATION);
  } catch (const std::exception& ex) {
    wxMessageBox(Utf8(ex.what()), "Pigeon Forge", wxOK | wxICON_ERROR);
  }
}
