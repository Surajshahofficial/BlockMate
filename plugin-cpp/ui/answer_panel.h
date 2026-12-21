#ifndef NOVA_ANSWER_PANEL_H
#define NOVA_ANSWER_PANEL_H

#include "core/nova_types.h"
#include "storage/settings_manager.h"

#include <functional>
#include <string>
#include <wx/panel.h>

class wxButton;
class wxChoice;
class wxStaticText;
class wxTextCtrl;

namespace nova
{

class AnswerPanel : public wxPanel
{
public:
    struct Callbacks
    {
        std::function<void(const std::string& manualQuestion)> onAsk;
        std::function<void()> onCancel;
        std::function<void()> onRegenerate;
        std::function<void()> onExplainAnswer;
        std::function<void()> onOpenSettings;
        std::function<void()> onOpenHistory;
        std::function<void(ProviderKind provider, const std::string& modelId)> onModelQuickSwitch;
    };

    AnswerPanel(wxWindow* parent, Callbacks callbacks);

    void UpdateModeBadge(const NovaSettings& settings);
    void SetStatusState(NovaStatus status, const std::string& statusDetail);
    void SetQuestionPreview(const std::string& question, const std::string& language, TaskKind task);
    void DisplayResponse(const AIResponse& resp);
    void DisplayError(const std::string& errorText);
    void ClearInput();

    const std::string& GetLastAnswer() const { return m_lastAnswer; }

private:
    void RenderFormattedAnswer(const std::string& markdownText);
    void AppendCppHighlighted(const std::string& code);

    void OnAskClicked(wxCommandEvent& evt);
    void OnCopyAnswer(wxCommandEvent& evt);
    void OnCopyCode(wxCommandEvent& evt);
    void OnInsertCursor(wxCommandEvent& evt);
    void OnReplaceSelection(wxCommandEvent& evt);
    void OnRegenerate(wxCommandEvent& evt);
    void OnExplainAnswer(wxCommandEvent& evt);
    void OnCancel(wxCommandEvent& evt);
    void OnClear(wxCommandEvent& evt);
    void OnSettings(wxCommandEvent& evt);
    void OnHistory(wxCommandEvent& evt);
    void OnModelChoiceChanged(wxCommandEvent& evt);
    void RefreshQuickModelLabels();

    Callbacks m_cb;
    std::string m_lastAnswer;
    std::vector<ModelInfo> m_quickModels;

    wxStaticText* m_modeBadge = nullptr;
    wxChoice* m_modelChoice = nullptr;
    wxStaticText* m_statusLabel = nullptr;
    wxStaticText* m_questionPreview = nullptr;
    wxTextCtrl* m_inputBox = nullptr;
    wxTextCtrl* m_answerView = nullptr;

    wxButton* m_btnAsk = nullptr;
    wxButton* m_btnCancel = nullptr;
    wxButton* m_btnCopyAnswer = nullptr;
    wxButton* m_btnCopyCode = nullptr;
    wxButton* m_btnInsert = nullptr;
    wxButton* m_btnReplace = nullptr;
    wxButton* m_btnRegenerate = nullptr;
    wxButton* m_btnExplain = nullptr;
    wxButton* m_btnClear = nullptr;
    wxButton* m_btnSettings = nullptr;
    wxButton* m_btnHistory = nullptr;
};

} // namespace nova

#endif // NOVA_ANSWER_PANEL_H
