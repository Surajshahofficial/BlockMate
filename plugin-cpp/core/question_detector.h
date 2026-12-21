#ifndef NOVA_QUESTION_DETECTOR_H
#define NOVA_QUESTION_DETECTOR_H

#include "core/nova_types.h"

#include <string>

namespace nova
{

struct DetectedQuery
{
    bool hasQuery = false;
    bool fromMarker = false;
    bool fromSelection = false;
    std::string questionText;
    std::string codeSnippet;
    TaskKind taskKind = TaskKind::GeneralQuestion;
};

class QuestionDetector
{
public:
    static DetectedQuery Detect(
        const std::string& manualInput,
        const std::string& selectedText,
        const std::string& currentLineText,
        const std::string& nearbyLines,
        bool autoDetectMarkers);

    static TaskKind ClassifyTask(const std::string& question, const std::string& code);
    static bool ExtractNovaMarker(const std::string& text, std::string& outQuestion);
};

} // namespace nova

#endif // NOVA_QUESTION_DETECTOR_H
