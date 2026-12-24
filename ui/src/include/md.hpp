#ifndef PATRAM_UI_MD
#define PATRAM_UI_MD

#include <vector>
#include "rope.hpp"

enum class MarkdownFragmentType: uint8_t {
    Normal,
    Bold,
    Italic,
    Underline,
    Strikethrough,
    Code,
    Image,
    Link,
    Separator,
};

enum class MarkdownFragmentHint : uint8_t {
    None,
    CodeStart,
    CodeEnd,
};

struct MarkdownImageOrLink {
    RopeViewData url;
    RopeViewData text;
};

struct MarkdownLink {
    RopeViewData url;
    RopeViewData text;
};

struct MarkdownFragment {
    MarkdownFragmentType fragType;
    MarkdownFragmentHint fragHint;

    union {
        RopeViewData text;
        MarkdownImageOrLink imgOrLink;
    };
};

struct Markdown {
    uint8_t cbType;
    uint32_t startIndex;
    uint16_t columns;
    uint32_t rows;
    std::vector<MarkdownFragment> fragments;
};

class MarkdownParser {
    Rope* rope;
    RopeCharIterator rci;
    std::vector<MarkdownFragment> fragments;

    char current;
    bool start;
    bool error;
    uint8_t cbType;
    uint32_t startIndex;

    char peek();
    char peekNext();
    bool match(char c);
    bool isAtEnd();
    void advance();
    void pushNormalFragment(uint32_t index, uint32_t length);

    void parseHeading();
    void parseBullets();
    bool parseBold();
    bool parseItalics();
    void parseStrikethrough();
    bool parseCode();
    bool parseImage();
    bool parseLink();
    void parseNormalText();
    void parseQuote();
    bool parseTableRow();
public:
    MarkdownParser(Rope* rope);

    Markdown parse();
    Markdown parseAs(uint8_t cbType);
};

bool containsCodeBlockBound(Rope* rope);

#endif // PATRAM_UI_MD 

