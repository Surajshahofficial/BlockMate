#include "core/ai_engine.h"
#include "core/context_analyzer.h"
#include "core/json_mini.h"
#include "core/question_detector.h"
#include "core/response_parser.h"
#include "providers/ollama_provider.h"
#include "providers/openai_compat_provider.h"
#include "storage/secret_store.h"

#include <cassert>
#include <iostream>
#include <string>

using namespace nova;

int main()
{
    int passed = 0;

    // 1. JSON parser & serializer
    {
        JsonValue v;
        std::string err;
        bool ok = JsonValue::Parse("{\"ok\":true,\"n\":42,\"s\":\"hello\\nworld\",\"arr\":[1,2]}", v, err);
        assert(ok && err.empty());
        assert(v.GetBool("ok", false) == true);
        assert(static_cast<int>(v.GetNumber("n", 0)) == 42);
        assert(v.GetString("s") == "hello\nworld");
        assert(v.Get("arr")->arrVal.size() == 2);
        ++passed;
        std::cout << "[PASS] 1. JsonValue Parse & Dump\n";
    }

    // 2. QuestionDetector: // NOVA: marker
    {
        DetectedQuery dq = QuestionDetector::Detect(
            "",
            "",
            "    // NOVA: Explain why this pointer dereference crashes.",
            "int* p = nullptr;\n*p = 5;",
            true);
        assert(dq.hasQuery);
        assert(dq.fromMarker);
        assert(dq.taskKind == TaskKind::ExplainCode || dq.taskKind == TaskKind::DebugCode);
        assert(dq.questionText == "Explain why this pointer dereference crashes.");
        ++passed;
        std::cout << "[PASS] 2. QuestionDetector // NOVA: marker\n";
    }

    // 3. QuestionDetector: Selected C code
    {
        DetectedQuery dq = QuestionDetector::Detect(
            "",
            "#include <stdio.h>\nint main() { printf(\"hi\"); return 0; }",
            "",
            "",
            true);
        assert(dq.hasQuery);
        assert(dq.fromSelection);
        assert(dq.taskKind == TaskKind::AnalyzeCode);
        ++passed;
        std::cout << "[PASS] 3. QuestionDetector selected C code\n";
    }

    // 4. ContextAnalyzer: language detection & bounded context
    {
        NovaSettings s;
        s.allowSurroundingCode = false;
        AIRequest req = ContextAnalyzer::BuildRequest(
            "Explain this",
            "std::vector<int> v = {1,2,3};",
            "int secret_surrounding = 99;",
            "main.cpp",
            TaskKind::ExplainCode,
            s);
        assert(req.language == "C++");
        assert(req.userQuestion.find("secret_surrounding") == std::string::npos);
        ++passed;
        std::cout << "[PASS] 4. ContextAnalyzer C++ detection & privacy boundary\n";
    }

    // 5. ResponseParser: fenced code extraction
    {
        std::string md = "Here is the fix:\n```cpp\nint x = 10;\n```\nDone.";
        auto segs = ResponseParser::Parse(md);
        assert(segs.size() == 3);
        assert(!segs[0].isCode && segs[1].isCode && !segs[2].isCode);
        assert(segs[1].language == "cpp");
        assert(ResponseParser::ExtractInsertableCode(md) == "int x = 10;");
        ++passed;
        std::cout << "[PASS] 5. ResponseParser code extraction\n";
    }

    // 6. SecretStore (Windows Credential Manager)
    {
        const std::string testKey = "nova_unit_test_ephemeral_key";
        assert(SecretStore::SaveToken(testKey, "hf_test_secret_123"));
        assert(SecretStore::HasToken(testKey));
        assert(SecretStore::LoadToken(testKey) == "hf_test_secret_123");
        assert(SecretStore::DeleteToken(testKey));
        assert(!SecretStore::HasToken(testKey));
        ++passed;
        std::cout << "[PASS] 6. SecretStore OS Credential Manager round-trip\n";
    }

    // 7. Live Hugging Face Router /v1/models discovery & 4-model verification
    {
        OpenAICompatConfig cfg;
        cfg.kind = ProviderKind::HuggingFace;
        cfg.displayName = "Hugging Face";
        cfg.baseUrl = "https://router.huggingface.co/v1";
        OpenAICompatProvider hf(cfg);
        std::string err;
        auto models = hf.ListModels(err);
        assert(err.empty());
        assert(!models.empty());

        bool foundQwen = false, foundGptOss = false, foundDeepSeek = false, foundGlm = false;
        for (const auto& m : models)
        {
            if (m.id == "Qwen/Qwen3-Coder-Next") foundQwen = true;
            if (m.id == "openai/gpt-oss-120b") foundGptOss = true;
            if (m.id == "deepseek-ai/DeepSeek-V3.2") foundDeepSeek = true;
            if (m.id == "zai-org/GLM-4.7-Flash") foundGlm = true;
        }
        assert(foundQwen && foundGptOss && foundDeepSeek && foundGlm);
        ++passed;
        std::cout << "[PASS] 7. Live Hugging Face /v1/models (" << models.size()
                  << " models, all 4 target models verified live)\n";
    }

    // 8. Ollama hardware summary & unreachable error handling
    {
        std::string hw = OllamaProvider::GetHardwareCompatibilitySummary();
        assert(!hw.empty());
        OllamaProvider ol(OllamaConfig{"http://127.0.0.1:19999", 2});
        std::string err;
        auto mods = ol.ListModels(err);
        assert(mods.empty() && !err.empty());
        ++passed;
        std::cout << "[PASS] 8. Ollama hardware summary & unreachable handling (" << hw << ")\n";
    }

    std::cout << "\nALL " << passed << " TESTS PASSED.\n";
    return 0;
}
