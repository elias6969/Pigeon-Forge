#ifndef PROJECTPIGEONFRAME_H
#define PROJECTPIGEONFRAME_H

#include <wx/choice.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/wx.h>

class ProjectPigeonFrame : public wxFrame {
public:
    explicit ProjectPigeonFrame(const wxString &title = "PigeonForge",
                                const wxPoint &pos = wxDefaultPosition,
                                const wxSize &size = wxSize(560, 360));

private:
    wxChoice *ProjectLanguageChoice{nullptr};
    wxChoice *projectTypeChoice{nullptr};
    wxTextCtrl *projectNameCtrl{nullptr};
    wxTextCtrl *projectPathCtrl{nullptr};

    wxStaticText *cppVersionLabel{nullptr};
    wxChoice *cppVersionChoice{nullptr};

    void OnBrowse(wxCommandEvent &);
    void OnGenerate(wxCommandEvent &);
    void OnLanguageChange(wxCommandEvent &);

    wxDECLARE_EVENT_TABLE();
};

#endif
