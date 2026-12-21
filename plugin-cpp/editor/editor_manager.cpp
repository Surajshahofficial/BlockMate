#include "editor_manager.h"

#include <cbeditor.h>
#include <cbstyledtextctrl.h>
#include <editormanager.h>
#include <globals.h>
#include <manager.h>

#include <algorithm>
#include <sstream>

namespace nova
{
namespace
{

std::string FromWx(const wxString& w)
{
    wxCharBuffer buf = w.ToUTF8();
    return buf.data() ? std::string(buf.data()) : std::string();
}

wxString ToWx(const std::string& s)
{
    return wxString::FromUTF8(s.data(), s.size());
}

std::string ReindentToLine(const std::string& text, const std::string& indentPrefix)
{
    if (indentPrefix.empty()) return text;
    std::istringstream iss(text);
    std::ostringstream oss;
    std::string line;
    bool first = true;
    while (std::getline(iss, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!first)
        {
            oss << "\n";
            if (!line.empty()) oss << indentPrefix;
        }
        oss << line;
        first = false;
    }
    return oss.str();
}

std::string GetLeadingWhitespace(const std::string& line)
{
    std::string ws;
    for (char c : line)
    {
        if (c == ' ' || c == '\t') ws.push_back(c);
        else break;
    }
    return ws;
}

} // namespace

cbEditor* EditorIntegration::GetActiveBuiltinEditor()
{
    EditorManager* em = Manager::Get()->GetEditorManager();
    if (!em) return nullptr;
    return em->GetBuiltinActiveEditor();
}

cbStyledTextCtrl* EditorIntegration::GetActiveControl()
{
    cbEditor* ed = GetActiveBuiltinEditor();
    if (!ed) return nullptr;
    return ed->GetControl();
}

EditorSnapshot EditorIntegration::CaptureSnapshot(int contextLinesRadius)
{
    EditorSnapshot snap;
    cbEditor* ed = GetActiveBuiltinEditor();
    if (!ed) return snap;

    cbStyledTextCtrl* ctrl = ed->GetControl();
    if (!ctrl) return snap;

    snap.hasEditor = true;
    snap.fileName = FromWx(ed->GetFilename());
    snap.selectedText = FromWx(ctrl->GetSelectedText());
    snap.cursorPos = ctrl->GetCurrentPos();
    snap.selStart = ctrl->GetSelectionStart();
    snap.selEnd = ctrl->GetSelectionEnd();
    snap.hasSelection = (snap.selEnd > snap.selStart);

    int curLine = ctrl->GetCurrentLine();
    snap.currentLine = FromWx(ctrl->GetLine(curLine));

    int totalLines = ctrl->GetLineCount();
    int startLine = std::max(0, curLine - contextLinesRadius);
    int endLine = std::min(totalLines - 1, curLine + contextLinesRadius);

    std::ostringstream oss;
    for (int i = startLine; i <= endLine; ++i)
    {
        oss << FromWx(ctrl->GetLine(i));
    }
    snap.surroundingCode = oss.str();
    return snap;
}

bool EditorIntegration::InsertAtCursor(const std::string& text, std::string& errorOut)
{
    if (text.empty())
    {
        errorOut = "Nothing to insert.";
        return false;
    }
    cbEditor* ed = GetActiveBuiltinEditor();
    cbStyledTextCtrl* ctrl = ed ? ed->GetControl() : nullptr;
    if (!ed || !ctrl)
    {
        errorOut = "No active Code::Blocks text editor is open.";
        return false;
    }
    if (ctrl->GetReadOnly())
    {
        errorOut = "Active editor is read-only.";
        return false;
    }

    int curLine = ctrl->GetCurrentLine();
    std::string indent = GetLeadingWhitespace(FromWx(ctrl->GetLine(curLine)));
    std::string formatted = ReindentToLine(text, indent);

    wxString wxText = ToWx(formatted);
    int pos = ctrl->GetCurrentPos();

    ctrl->BeginUndoAction();
    ctrl->InsertText(pos, wxText);
    // Move cursor to end of inserted text
    wxCharBuffer utf8Buf = wxText.ToUTF8();
    int byteLen = utf8Buf.data() ? static_cast<int>(strlen(utf8Buf.data())) : 0;
    ctrl->GotoPos(pos + byteLen);
    ctrl->EndUndoAction();
    ed->SetModified(true);
    return true;
}

bool EditorIntegration::ReplaceSelection(const std::string& text, std::string& errorOut)
{
    if (text.empty())
    {
        errorOut = "Replacement text is empty.";
        return false;
    }
    cbEditor* ed = GetActiveBuiltinEditor();
    cbStyledTextCtrl* ctrl = ed ? ed->GetControl() : nullptr;
    if (!ed || !ctrl)
    {
        errorOut = "No active Code::Blocks text editor is open.";
        return false;
    }
    if (ctrl->GetReadOnly())
    {
        errorOut = "Active editor is read-only.";
        return false;
    }
    if (ctrl->GetSelectionEnd() <= ctrl->GetSelectionStart())
    {
        errorOut = "No text is currently selected in the editor.";
        return false;
    }

    int selStartLine = ctrl->LineFromPosition(ctrl->GetSelectionStart());
    std::string indent = GetLeadingWhitespace(FromWx(ctrl->GetLine(selStartLine)));
    std::string formatted = ReindentToLine(text, indent);

    wxString wxText = ToWx(formatted);
    ctrl->BeginUndoAction();
    ctrl->ReplaceSelection(wxText);
    ctrl->EndUndoAction();
    ed->SetModified(true);
    return true;
}

} // namespace nova
