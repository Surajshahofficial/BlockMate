#ifndef NOVA_EDITOR_MANAGER_H
#define NOVA_EDITOR_MANAGER_H

#include <string>

class cbEditor;
class cbStyledTextCtrl;

namespace nova
{

struct EditorSnapshot
{
    bool hasEditor = false;
    std::string fileName;
    std::string selectedText;
    std::string currentLine;
    std::string surroundingCode;
    int cursorPos = 0;
    int selStart = 0;
    int selEnd = 0;
    bool hasSelection = false;
};

class EditorIntegration
{
public:
    static cbEditor* GetActiveBuiltinEditor();
    static cbStyledTextCtrl* GetActiveControl();

    static EditorSnapshot CaptureSnapshot(int contextLinesRadius = 25);

    static bool InsertAtCursor(const std::string& text, std::string& errorOut);
    static bool ReplaceSelection(const std::string& text, std::string& errorOut);
};

} // namespace nova

#endif // NOVA_EDITOR_MANAGER_H
