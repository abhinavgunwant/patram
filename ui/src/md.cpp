#include "include/md.hpp"
#include <cctype>
#include <stack>
#include "include/ui.hpp"

bool containsCodeBlockBound(Rope* rope) {
    uint32_t consecutiveTickCount = 0;
    uint32_t maxConsecutiveTickCount = 0;

    RopeCharIterator rci(rope);

    char lastChar = '`';

    while (rci.hasNext()) {
        char ch = rci.next();

        if (ch == '`') {
            if (lastChar != '`') {
                consecutiveTickCount = 1;
            } else {
                ++consecutiveTickCount;
            }
        }

        if (consecutiveTickCount > maxConsecutiveTickCount) {
            maxConsecutiveTickCount = consecutiveTickCount;
        }

        lastChar = ch;
    }

    return maxConsecutiveTickCount == 3;
}

MarkdownParser::MarkdownParser(Rope* rope): rope(rope), rci(rope), error(false), start(true) {}

char MarkdownParser::peek() {
    if (start) {
        start = false;

        if (rci.hasNext()) {
            current = rci.next();
        } else {
            error = true;
        }
    }

    return current;
}

char MarkdownParser::peekNext() { return rci.peekNext(); }

bool MarkdownParser::match(char c) {
    if (current == c) {
        advance();
        return true;
    }

    return false;
}

bool MarkdownParser::isAtEnd() {
    return !rci.hasNext();
}

void MarkdownParser::advance() {
    if (rci.hasNext()) {
        current = rci.next();
        return;
    }

    error = true;
}

inline void MarkdownParser::pushNormalFragment(uint32_t index, uint32_t length) {
    fragments.push_back({
        MarkdownFragmentType::Normal,
        MarkdownFragmentHint::None,
        { index, length },
    });
}

void MarkdownParser::parseHeading() {
    uint32_t hashes = 0;

    while (!isAtEnd()) {
        if (match('#')) {
            ++hashes;
        } else {
            break;
        }
    }

    if (peek() == ' ') {
        switch (hashes) {
            case 1: cbType = static_cast<uint8_t>(ContentBlockType::Heading1); break;
            case 2: cbType = static_cast<uint8_t>(ContentBlockType::Heading2); break;
            case 3: cbType = static_cast<uint8_t>(ContentBlockType::Heading3); break;
            case 4: cbType = static_cast<uint8_t>(ContentBlockType::Heading4); break;
            case 5: cbType = static_cast<uint8_t>(ContentBlockType::Heading5); break;
            case 6: cbType = static_cast<uint8_t>(ContentBlockType::Heading6); break;
        }

        if (hashes > 0 && hashes < 7) {
            startIndex = rci.index() + 1;
        }
    }

    // parseNormalText();
}

void MarkdownParser::parseBullets() {
    uint32_t index = rci.index();

    if (match('-') || match('*')) {
        while (match(' ')) {}
        startIndex = rci.index();
        cbType = static_cast<uint8_t>(ContentBlockType::Bullet);
    } else {
        rci.setIndex(index);
    }
}

bool MarkdownParser::parseBold() {
    uint32_t initialIndex = rci.index();
    uint32_t index = initialIndex;
    std::stack<uint32_t> asteriskStack;

    if (initialIndex == 0) {
        startIndex = 0;
    }

    if (!(match('*') && match('*'))) {
        rci.setIndex(initialIndex);
        return false;
    }

    index += 2;

    if (startIndex == 0) {
        startIndex = 2;
    }

    uint32_t length = 0;

    while (!isAtEnd()) {
        if (peek() == '*') {
            if (peekNext() == '*') {
                advance();
                break;
            }

            fragments.push_back({
                MarkdownFragmentType::Bold,
                MarkdownFragmentHint::None,
                { index, length },
            });

            parseItalics();

            advance();

            index = rci.index();
            length = 0;
            continue;
        }

        advance();
        ++length;
    }

    if (length) {
        fragments.push_back({
            MarkdownFragmentType::Bold,
            MarkdownFragmentHint::None,
            { index, length },
        });
    }

    return true;
}

bool MarkdownParser::parseItalics() {
    uint32_t initialIndex = rci.index();
    uint32_t index = initialIndex;
    std::stack<uint32_t> asteriskStack;

    if (initialIndex == 0) {
        startIndex = 0;
    }

    if (!match('*')) {
        rci.setIndex(initialIndex);
        return false;
    }

    ++index;

    uint32_t length = 0;

    while (!isAtEnd()) {
        if (peek() == '*') {
            if (peekNext() != '*') {
                break;
            }

            fragments.push_back({
                MarkdownFragmentType::Italic,
                MarkdownFragmentHint::None,
                { index, length },
            });

            parseBold();

            advance();

            index = rci.index();
            length = 0;
            continue;
        }

        advance();
        ++length;
    }

    if (length) {
        fragments.push_back({
            MarkdownFragmentType::Italic,
            MarkdownFragmentHint::None,
            { index, length },
        });
    }

    return true;
}

void MarkdownParser::parseStrikethrough() {
    while (!isAtEnd()) {
    }
}

bool MarkdownParser::parseCode() {
    uint32_t beginIndex = rci.index();

    uint32_t index = beginIndex;

    while (match(' ') || match('\t')) {
        ++index;
    }

    if (!(match('`') && match('`') && match('`'))) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    uint32_t length = 0;
    uint32_t tickCount = 0;
    bool foundTick = false;
    bool threeTicks = false;

    cbType = static_cast<uint8_t>(ContentBlockType::Code);
    startIndex = index + 3;

    while (!isAtEnd()) {
        if (match('`')) {
            ++tickCount;

            if (foundTick && tickCount == 3) {
                threeTicks = true;
                break;
            }

            foundTick = true;
        } else {
            ++length;

            if (foundTick) {
                length += tickCount;
            }

            foundTick = false;
        }

        advance();
    }

    MarkdownFragmentHint hint = MarkdownFragmentHint::None;

    if (threeTicks) {
        hint = MarkdownFragmentHint::CodeEnd;
    } else {
        if (length) {
            hint = MarkdownFragmentHint::CodeStart;
        } else {
            hint = MarkdownFragmentHint::CodeEnd;
        }
    }

    fragments.push_back({
        MarkdownFragmentType::Code,
        hint,
        { index + tickCount, length },
    });

    return true;
}

bool MarkdownParser::parseImage() {
    uint32_t beginIndex = rci.index();

    if (!(match('!') && match('['))) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    uint32_t altTextStartIndex = rci.index();
    uint32_t altTextLength = 0;

    bool foundText = false;

    while (!isAtEnd()) {
        if (match(']')) {
            foundText = true;
            break;
        }

        ++altTextLength;
        advance();
    }

    if (!foundText || !match('(')) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    uint32_t urlStartIndex = rci.index();
    uint32_t urlLength = 0;
    bool foundUrl = false;

    while (!isAtEnd()) {
        if (match(')')) {
            foundUrl = true;
            break;
        }

        ++urlLength;
        advance();
    }

    if (!foundUrl) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    cbType = static_cast<uint8_t>(ContentBlockType::Image);

    fragments.push_back({
        .fragType = MarkdownFragmentType::Image,
        .fragHint = MarkdownFragmentHint::None,
        .imgOrLink = {
            .url = { .startIndex = urlStartIndex, .length = urlLength },
            .text = { .startIndex = altTextStartIndex, .length = altTextLength }
        },
    });

    while (!isAtEnd() && match(' ')) { advance(); }

    if (!isAtEnd()) {
        // parseNormalText();
        return false;
    }

    return true;
}

// TODO: parse [[Such Links]]
bool MarkdownParser::parseLink() {
    uint32_t beginIndex = rci.index();

    advance();

    uint32_t textStartIndex = rci.index();
    uint32_t textLength = 0;

    bool foundText = false;

    while (!isAtEnd()) {
        if (match(']')) {
            foundText = true;
            break;
        }

        ++textLength;
        advance();
    }

    if (!foundText || !match('(')) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    uint32_t urlStartIndex = rci.index();
    uint32_t urlLength = 0;
    bool foundUrl = false;

    while (!isAtEnd()) {
        if (match(')')) {
            foundUrl = true;
            break;
        }

        ++urlLength;
        advance();
    }

    if (!foundUrl) {
        rci.setIndex(beginIndex);
        // parseNormalText();
        return false;
    }

    cbType = static_cast<uint8_t>(ContentBlockType::Link);

    fragments.push_back({
        .fragType = MarkdownFragmentType::Link,
        .imgOrLink = {
            .url = { .startIndex = urlStartIndex, .length = urlLength },
            .text = { .startIndex = textStartIndex, .length = textLength }
        },
    });

    while (!isAtEnd() && match(' ')) { advance(); }

    if (!isAtEnd()) {
        // parseNormalText();
        return false;
    }

    return true;
}

void MarkdownParser::parseNormalText() {
    uint32_t length = 0;
    uint32_t index = 0;

    if (rci.index() == 0) { startIndex = 0; } else {
        index = rci.index();
    }

    while (!isAtEnd()) {
        advance();
        ++length;
    }

    fragments.push_back({
        MarkdownFragmentType::Normal,
        MarkdownFragmentHint::None,
        { index, length },
    });
}

void MarkdownParser::parseQuote() {
    uint32_t index = rci.index();

    if (match('>')) {
        while (match(' ')) {}
        startIndex = rci.index();
        cbType = static_cast<uint8_t>(ContentBlockType::Quote);
    } else {
        rci.setIndex(index);
    }
}

bool MarkdownParser::parseTableRow() {
    uint32_t oldIndex = rci.index();
    bool expectedEnd = false;

    cbType = static_cast<uint8_t>(ContentBlockType::TableRow);

    if (match('|')) {
        while (match(' ')) {} // TODO: change this to match any whitespace

        bool gotFirstNonWhitespaceChar = true;
        bool gotDash = false;
        bool isLastCharWhitespace = false;

        uint32_t startIndex = rci.index();
        uint32_t length = 0;
        uint32_t trailingWhitespaceLength = 0;

        while (!isAtEnd()) {
            if (match('|')) {
                // append fragment
                gotFirstNonWhitespaceChar = false;

                if (gotDash) {
                    fragments.push_back({
                        MarkdownFragmentType::Separator,
                        MarkdownFragmentHint::None,
                        { 0, 0 },
                    });
                    gotDash = false;
                } else {
                    fragments.push_back({
                        MarkdownFragmentType::Normal,
                        MarkdownFragmentHint::None,
                        { startIndex, length },
                    });
                }

                startIndex = 0;
                length = 0;
                expectedEnd = true;
            } else if (match(' ')) { // TODO: change this to match any whitespace
                if (isLastCharWhitespace) {
                    ++trailingWhitespaceLength;
                } else {
                    isLastCharWhitespace = true;
                    trailingWhitespaceLength = 1;
                }
                expectedEnd = true;
            } else if (length == 0 && match('-')) {
                gotDash = true;
            } else {
                if (!gotFirstNonWhitespaceChar) {
                    startIndex = rci.index();
                    gotFirstNonWhitespaceChar = true;
                    trailingWhitespaceLength = 0;
                }

                length += trailingWhitespaceLength + 1;
                isLastCharWhitespace = false;
                trailingWhitespaceLength = 0;
                expectedEnd = false;
                advance();
            }
        }
    }

    if (!expectedEnd) {
        rci.setIndex(oldIndex);
        cbType = static_cast<uint8_t>(ContentBlockType::Paragraph);
        return false;
    }

    return true;
}

Markdown MarkdownParser::parse() {
    #define PUSH_NORMAL_TEXT() if (parsingNormalText) {\
            pushNormalFragment(normalTextIndex, normalTextLength);\
            parsingNormalText = false;\
        }

    cbType = static_cast<uint8_t>(ContentBlockType::Paragraph);
    bool _start = true;
    bool parsingNormalText = false;

    uint32_t hashes = 0;
    uint32_t dashes = 0;
    uint32_t indent = 0;
    uint32_t spaces = 0;
    uint32_t count = 0;

    uint32_t normalTextIndex = 0;
    uint32_t normalTextLength = 0;

    while (!isAtEnd()) {
        if (_start && isspace(peek())) {
            ++spaces;

            if (spaces % 4 == 0) {
                ++indent;
            }

            advance();
            continue;
        }

        switch (peek()) {
            case '#':
                PUSH_NORMAL_TEXT();

                if (_start) {
                    parseHeading();
                } else {
                    parseNormalText();
                }
                _start = false;
                break;

            case '-':
                PUSH_NORMAL_TEXT();

                if (_start && isspace(peekNext())) {
                    parseBullets();
                }

                goto just_parse_normal;

                break;

            case '*':
                PUSH_NORMAL_TEXT();

                if (peekNext() == '*') {
                    if (!parseBold()) {
                        goto just_parse_normal;
                    }
                } else if (_start && (peekNext() == ' ' || peekNext() == '\t')) {
                    parseBullets();
                } else {
                    if (!parseItalics()) {
                        goto just_parse_normal;
                    }
                }
                _start = false;
                break;

            case '~':
                PUSH_NORMAL_TEXT();

                parseStrikethrough();
                break;

            case '`':
                PUSH_NORMAL_TEXT();

                if (!parseCode()) {
                    goto just_parse_normal;
                }
                break;

            case '!':
                PUSH_NORMAL_TEXT();

                if (peekNext() == '[') {
                    if (!parseImage()) {
                        goto just_parse_normal;
                    }
                } else {
                    goto just_parse_normal;
                }
                break;

            case '[':
                PUSH_NORMAL_TEXT();

                parseLink();
                break;

            case '|':
                PUSH_NORMAL_TEXT();

                if (!parseTableRow()) {
                    goto just_parse_normal;
                }
                break;

            case '>':
                if (_start) {
                    PUSH_NORMAL_TEXT();
                    parseQuote();
                }

                goto just_parse_normal;
                break;

            default:
            just_parse_normal:
                if (!parsingNormalText) {
                    parsingNormalText = true;
                    normalTextIndex = rci.index();
                    normalTextLength = 1;
                } else {
                    ++normalTextLength;
                }

                _start = false;
        }

        count++;

        if (count > 100) {
            break;
        }

        advance();
    }

    if (parsingNormalText) {
        pushNormalFragment(normalTextIndex, normalTextLength);
    }

    return { cbType, startIndex, 0, 0, fragments };

    #undef PUSH_NORMAL_TEXT
}

Markdown MarkdownParser::parseAs(uint8_t cbType) {
    fragments.push_back({
        MarkdownFragmentType::Normal,
        MarkdownFragmentHint::None,
        { 0, rope->length() },
    });

    return { cbType, 0, 0, 0, fragments };
}

