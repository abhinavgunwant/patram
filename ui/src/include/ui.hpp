#ifndef PATRAM_UI
#define PATRAM_UI

#include <filesystem>
#include <string>
#include <vector>
#include <atomic>
#include <thread>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "command.hpp"
#include "rope.hpp"
#include "arena.hpp"
#include "md.hpp"

#define OPENGL_MAJOR 4
#define OPENGL_MINOR 6

#define WINDOW_WIDTH 550
#define WINDOW_HEIGHT 600

#define INITIAL_PARENT_CAPACITY     8
#define GROWTH_FACTOR               2
#define GROWTH_THRESHOLD            1000
#define INCR_POST_GROWTH_THRESHOLD  128

#define TOTAL_ICONS                 3

#define TAB_BAR_HEIGHT              36.0f
#define TAB_HORIZONTAL_PADDING      16.0f
#define CONTENT_BLOCK_DRAGTAB_WIDTH 20.0f
#define CONTENT_MAX_WIDTH           760.0f
#define CONTENT_IMAGE_MAX_HEIGHT    980.0f
#define CONTENT_BREAKPOINT          800
#define CONTENT_HORIZONTAL_MARGIN   20.0f
#define TOOLTIP_PADDING             4.0f
#define TOOLTIP_ARROW_WIDTH         4.0f
#define TOOLTIP_DELAY_TIME          0.4f

// TOOD: remove these:
#define CONTENT_BLOCK_VISIBLE       0b00000001 // This is always set
#define CONTENT_BLOCK_REDRAW        0b00000010 // This has been moved to CBTextRenderInfo.redraw
#define CONTENT_BLOCK_DRAGGING      0b00000100 // This is being set but not used
#define CONTENT_BLOCK_EDITING       0b00001000 // This is never set or used.

#define CURRENT_TAB                 (&tabs[activeTabIndex])

// Generic colors
#define WHITE               Color { 1.0, 1.0, 1.0, 1.0 }
#define RED                 Color { 1.0, 0.0, 0.0, 1.0 }
#define BLACK               Color { 0.0, 0.0, 0.0, 1.0 }
#define TRANSPARENT_COLOR   Color { 0.0, 0.0, 0.0, 0.0 }
#define OVERLAY_COLOR       Color { 0.0, 0.0, 0.0, 0.8 }

// Theme colors
//// Light theme colors
#define ROOT_BG                     Color { 1.0, 1.0, 1.0, 1.0 }
#define TOOL_BAR_BG                 Color { 0.93, 0.84, 0.85, 1.0 }

#define TEXT_INPUT_BG               Color { 1.0, 0.8, 0.8, 1.0 }
#define TEXT_INPUT_HOVER_BG         Color { 0.8, 0.7, 0.71, 1.0 }

#define ICON_BUTTON_BG              Color { 0.93, 0.84, 0.85, 1.0 }
#define ICON_BUTTON_HOVER_BG        Color { 0.8, 0.7, 0.71, 1.0 }
#define ICON_BUTTON_COLOR           Color { 0.5, 0.45, 0.4, 1.0 }

#define BUTTON_BG                   Color { 0.93, 0.7, 0.7, 1.0 }
#define CM_DELETE_BUTTON_BG         Color { 0.66, 0.0, 0.0, 1.0 }
#define BUTTON_HOVER_BG             Color { 0.8, 0.7, 0.71, 1.0 }
#define BUTTON_COLOR                Color { 0.5, 0.45, 0.4, 1.0 }
#define EXPLORER_BG                 Color { 0.82, 0.82, 0.82, 1.0 }
#define EXPLORER_HOVER_BG           Color { 0.89, 0.827, 0.827, 1.0 }
#define EXPLORER_LINE_COLOR         Color { 1.0, 0.7, 0.7, 1.0 }

#define SCROLL_BAR_TRACK_COLOR      Color { 0.9f, 0.9f, 0.9f, 1.0f }
#define SCROLL_BAR_THUMB_COLOR      Color { 0.6f, 0.6f, 0.6f, 1.0f }

#define CURSOR_COLOR                Color { 0.0, 0.38, 0.65, 1.0 }
#define SELECT_COLOR                Color { 0.0, 0.38, 0.65, 0.25 }

#define CONTENT_HIGHLIGHT_BG        Color { 0.85f, 0.85f, 0.85f, 1.0 }
#define CONTENT_HIGHLIGHT_DRAG      Color { 0.75f, 0.75f, 0.75f, 1.0 }
#define CONTENT_MOVE_COLOR          Color { 1.0, 0.0, 0.0, 1.0 }

#define LIGHT_TEXT_COLOR            Color { 0.5f, 0.5f, 0.5f, 1.0 }
#define CODE_COLOR                  Color { 0.9f, 0.9f, 0.9f, 1.0 }
#define LINK_COLOR                  Color { 0.06f, 0.0f, 0.88f, 1.0f }
#define SCROLL_AREA_BG              Color { 0.9f, 0.9f, 0.9f, 1.0f }

//// Dark theme colors
#define ROOT_BG_DARK                Color { 0.16, 0.15, 0.15, 1.0 } // #292626
#define TOOL_BAR_BG_DARK            Color { 0.24, 0.22, 0.22, 1.0 } // #3D3838

#define TEXT_INPUT_BG_DARK          Color { 0.24, 0.20, 0.20, 1.0 } // #3C3434
#define TEXT_INPUT_HOVER_BG_DARK    Color { 0.31, 0.27, 0.28, 1.0 }

#define ICON_BUTTON_BG_DARK         Color { 0.19, 0.17, 0.17, 1.0 }
#define ICON_BUTTON_HOVER_BG_DARK   Color { 0.31, 0.27, 0.28, 1.0 }
#define ICON_BUTTON_COLOR_DARK      Color { 0.8, 0.75, 0.79, 1.0 }

#define BUTTON_BG_DARK              Color { 0.19, 0.17, 0.17, 1.0 }
#define CM_DELETE_BUTTON_BG_DARK    Color { 0.66, 0.0, 0.0, 1.0 }
#define BUTTON_HOVER_BG_DARK        Color { 0.31, 0.27, 0.28, 1.0 }
#define BUTTON_COLOR_DARK           Color { 0.8, 0.75, 0.79, 1.0 }
#define EXPLORER_BG_DARK            Color { 0.12, 0.1, 0.1, 1.0 }
#define EXPLORER_HOVER_BG_DARK      Color { 0.19, 0.18, 0.18, 1.0 }
#define EXPLORER_LINE_COLOR_DARK    Color { 1.0, 0.7, 0.7, 1.0 }

#define SCROLL_BAR_TRACK_COLOR_DARK Color { 0.1f, 0.1f, 0.1f, 1.0f }
#define SCROLL_BAR_THUMB_COLOR_DARK Color { 0.6f, 0.6f, 0.6f, 1.0f }

#define CURSOR_COLOR_DARK           Color { 0.0, 0.93, 1.0, 1.0 }
#define SELECT_COLOR_DARK           Color { 0.0, 0.38, 0.65, 0.5 }

#define CONTENT_HIGHLIGHT_BG_DARK   Color { 0.22f, 0.2f, 0.2f, 1.0 }
#define CONTENT_HIGHLIGHT_DRAG_DARK Color { 0.32f, 0.3f, 0.3f, 1.0 }
#define CONTENT_MOVE_COLOR_DARK     Color { 1.0, 0.0, 0.0, 1.0 }

#define LIGHT_TEXT_COLOR_DARK       Color { 0.6f, 0.6f, 0.6f, 1.0 }
#define CODE_COLOR_DARK             Color { 0.1f, 0.1f, 0.1f, 1.0 }
#define LINK_COLOR_DARK             Color { 0.18f, 0.44f, 0.98f, 1.0f }
#define SCROLL_AREA_BG_DARK         Color { 0.1f, 0.1f, 0.1f, 1.0f }

#define TRANSPARENT_INDEX                   0
#define WHITE_INDEX                         1
#define BLACK_INDEX                         2
#define OVERLAY_INDEX                       3
#define CODE_INDEX                          4
#define CODE_DARK_INDEX                     5
#define LINK_COLOR_INDEX                    6
#define LINK_COLOR_DARK_INDEX               7
#define LIGHT_TEXT_COLOR_INDEX              8
#define LIGHT_TEXT_COLOR_DARK_INDEX         9
#define TOOL_BAR_BG_INDEX                   10
#define TOOL_BAR_BG_DARK_INDEX              11
#define CURSOR_COLOR_INDEX                  12
#define CURSOR_COLOR_DARK_INDEX             13
#define SELECT_COLOR_INDEX                  14
#define SELECT_COLOR_DARK_INDEX             15
#define TEXT_INPUT_BG_INDEX                 16
#define TEXT_INPUT_BG_DARK_INDEX            17
#define TEXT_INPUT_HOVER_BG_INDEX           18
#define TEXT_INPUT_HOVER_BG_DARK_INDEX      19
#define ROOT_BG_INDEX                       20
#define ROOT_BG_DARK_INDEX                  21
#define EXPLORER_HOVER_BG_INDEX             22
#define EXPLORER_HOVER_BG_DARK_INDEX        23
#define EXPLORER_LINE_COLOR_INDEX           24
#define EXPLORER_LINE_COLOR_DARK_INDEX      25
#define EXPLORER_BG_INDEX                   26
#define EXPLORER_BG_DARK_INDEX              27
#define SCROLL_AREA_BG_INDEX                28
#define SCROLL_AREA_BG_DARK_INDEX           29
#define CM_DELETE_BUTTON_BG_INDEX           30
#define CM_DELETE_BUTTON_BG_DARK_INDEX      31
#define CONTENT_HIGHLIGHT_BG_INDEX          32
#define CONTENT_HIGHLIGHT_BG_DARK_INDEX     33
#define CONTENT_HIGHLIGHT_DRAG_INDEX        34
#define CONTENT_HIGHLIGHT_DRAG_DARK_INDEX   35
#define CONTENT_MOVE_COLOR_INDEX            36
#define CONTENT_MOVE_COLOR_DARK_INDEX       37

#define EXPLORER_CONTEXT_MENU_PADDING               4

//Floating Container IDs
#define EXPLORER_CONTEXT_MENU_ID                    1

// Button IDs
#define CREATE_VAULT_BUTTON_ID                      11
#define SWITCH_VAULT_BUTTON_ID                      12
#define VAULT_SETUP_CREATE_VAULT_BUTTON_ID          13
#define VAULT_BACK_BUTTON_ID                        14
#define NEW_NOTE_BUTTON_ID                          15
#define NEW_FOLDER_BUTTON_ID                        16
#define SAVE_NOTE_BUTTON_ID                         17
#define TOGGLE_EXPLORER_BUTTON_ID                   18
#define VAULT_SETUP_VAULT_NAME_TEXT_INPUT_ID        19
#define VAULT_SETUP_VAULT_PASSWORD_TEXT_INPUT_ID    20
#define SWITCH_VAULT_OPTION_ID                      21
#define EXPLORER_MENU_RENAME_ID                     22
#define EXPLORER_MENU_DELETE_ID                     23
#define EXPLORER_MENU_NEW_NOTE_ID                   24
#define EXPLORER_MENU_NEW_FOLDER_ID                 25
#define RENAME_DIALOG_OK_BUTTON_ID                  26
#define RENAME_DIALOG_CANCEL_BUTTON_ID              27
#define RENAME_DIALOG_INPUT_ID                      28
#define DELETE_DIALOG_DELETE_BUTTON_ID              29
#define DELETE_DIALOG_CANCEL_BUTTON_ID              30
#define NEW_NOTE_DIALOG_CREATE_BUTTON_ID            31
#define NEW_NOTE_DIALOG_CANCEL_BUTTON_ID            32
#define NEW_NOTE_DIALOG_INPUT_ID                    33
#define NEW_FOLDER_DIALOG_CREATE_BUTTON_ID          34
#define NEW_FOLDER_DIALOG_CANCEL_BUTTON_ID          35
#define NEW_FOLDER_DIALOG_INPUT_ID                  36
#define ERROR_DIALOG_OK_BUTTON_ID                   37
#define OPEN_BUTTON_ID                              100

#define EXPLORER_PANE_ID                            200
#define DIALOG_OVERLAY_ID                           201
#define DIALOG_CONTAINER_ID                         202
#define HORIZONTAL_BUTTON_ROW_ID                    203

#define TAB_BAR_PREV_TAB_ID                         301
#define TAB_BAR_NEXT_TAB_ID                         302

#define BUTTON_PADDING                              8
#define EXPLORER_CONTEXT_MENU_BUTTON_PADDING        4
#define TEXT_INPUT_PADDING                          4
#define LINE_GAP                                    3

#define SCROLL_BAR_THICKNESS        10.0f
#define SCROLL_DEBOUNCE_DELAY       0.00833f

#define THROTTLE_FAST               0.1
// #define THROTTLE_NORMAL             0.18
// #define THROTTLE_SLOW               0.25

// #define DEBUG_BOUNDS
// #define DEBUG_TEST_NOTE_TAB
#define DEBUG_TEXT_SELECTION
#define DEBUG_TEXT_INPUT
// #define DEBUG_KEYBOARD_EVENTS
// #define DEBUG_MOUSE_BUTTON
// #define DEBUG_TEXTURE
// #define DEBUG_SCROLL_AREA
// #define DEBUG_LAYOUT
// #define DEBUG_RENDER
#define DEBUG_CB_IMAGES
#define DEBUG_CB_TABLES
#define DEBUG_CONTENT_BLOCKS
// #define DEBUG_SCROLL
// #define DEBUG_CURSOR_SHAPE
#define DEBUG_EXPLORER

#define MENU_BAR 0
#define SCROLL_AMOUNT 72

#define DEFAULT_ELEM_LENGTH     17
#define FLOATING_ARENA_CAPACITY 8192

#define ROOT_CONTAINER          elements[0]
#define WELCOME_SCREEN          elements[1]
#define TAB_BAR                 elements[2]
#define MAIN_CONTAINER          elements[3]
#define EXPLORER                elements[4]
#define CONTENT_CONTAINER       elements[5]
#define WELCOME_MAIN_CONTAINER  elements[6]
#define FLOATING_CONTAINER      elements[7]

#define EXPLORER_ELEMENT_HEIGHT 32.0f
#define EXPLORER_FLAG_EXPANDED  0b00000001
#define EXPLORER_FLAG_HOVER     0b00000010
#define EXPLORER_FLAG_ACTIVE    0b00000100

#define GET_FLAG(x, flag)   (x & flag)
#define SET_FLAG(x, flag)   x = x | flag
#define UNSET_FLAG(x, flag) x = x & ~(flag)

#define BOUNDS_ENABLE_HOVER     0b00000001
#define BOUNDS_ENABLE_CLICK     0b00000010

#define TABLE_CELL_PADDING      10.0f
#define TABLE_LINE_THICKNESS    1.0f

using namespace std;

struct Vec2 {
    float x;
    float y;
};

struct Color {
    float r;
    float g;
    float b;
    float a;
};

struct ContentTab;
struct UIElement;

extern UIElement elements[DEFAULT_ELEM_LENGTH];

extern bool darkTheme;

extern float contentLeft;
extern float contentRight;

struct HighlightedContentBlock;
struct ContentBlockMoveMarker;

extern HighlightedContentBlock highlightedContentBlock;
extern ContentBlockMoveMarker cbMove;

extern GLFWwindow* window;
extern bool minimized;
extern bool focused;
extern bool showFps;
extern bool ctrlKeyDown;

extern uint8_t* moveCursorBitmap;

enum class BoundSourceType : uint8_t {
    None,
    Button,
    ContentBlock,
    ContentBlockMove,
    Tab,
    TabClose,
    Link,
    ExplorerElement,
};

union BoundSource {
    UIElement* elem;
    uint32_t tabIndex;
    struct {
        uint32_t tabIndex;
        uint32_t index;
    } cb;
    float explorerY;
};

struct Bounds {
    float x1;
    float y1;
    float x2;
    float y2;

    uint8_t layer;

    BoundSourceType type;

    bool enableHover;
    bool enableClick;

    BoundSource source;
};

struct CommonUniforms {
    Vec2 resolution;
    uint32_t dark;
};

struct LineVertex {
    float x;
    float y;
    uint32_t colorIndex;
};

struct RectVertex {
    float x;
    float y;
    float tlX;
    float tlY;
    float w;
    float h;
    uint32_t colorIndex;
    float borderRadius;
};

struct TextVertex {
    float x;
    float y;
    float s;
    float t;
    uint32_t colorIndex;
};

struct TableCellInfo {
    string text;
    float width;
    bool separator;
};

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void keyCallback(GLFWwindow* window, int key, int scanCode, int action, int mods);
void resizeCallback(GLFWwindow* window, int width, int height);
void cursorPosCallback(GLFWwindow * window, double xpos, double ypos);
void windowPosCallback(GLFWwindow* window, int x, int y);
void scrollCallback(GLFWwindow * window, double xoffset, double yoffset);
void minimizedCallback(GLFWwindow* window, int minimized);
void maximizedCallback(GLFWwindow* window, int maximized);
void windowFocusCallback(GLFWwindow *window, int focused);

#ifdef _WIN32
void setEfficiencyMode(bool efficiencyModeOn);
#endif

void showWindow();
void toggleFullscreen();
void setupTabs(vector<TextVertex>& textVertices, vector<TextVertex>& xVertices);
void setupExplorer(
    vector<TextVertex>& vertices,
    vector<TextVertex>& iVertices,
    vector<RectVertex>& rv
);
void renameActiveExplorerNode();
void deleteActiveExplorerNode();
void createNoteInActiveExplorerNode();
void createFolderInActiveExplorerNode();
void setupUI(bool darkTheme, Arena& startupArena, uint8_t* pngData);
void enterRenderLoop();
extern vector<ContentTab> tabs;
extern uint8_t activeTabIndex;
// extern UIElement* contentContainer;
extern UIElement* activeElement;
extern Vec2 resolution;
extern uint16_t windowHeight;
extern uint16_t windowWidth;

enum class CursorShape: uint8_t {
    Auto,
    Default,
    Text,
    Pointer,
    HorizontalResize,
    Move,
};

enum class UIElementType: uint8_t {
    Label,
    Button,
    ScrollArea,
    IconButton,
    Container,
    ContentContainer,
    TextInput,
    TextArea,
    TabBar,
    Tab,
    Explorer,
};

enum class ContentBlockType: uint8_t {
    None,
    Title,
    Paragraph,
    Heading1,
    Heading2,
    Heading3,
    Heading4,
    Heading5,
    Heading6,
    Bullet,
    Numbering,
    Code,
    Image,
    Link,
    Quote,
    TableRow,
};

enum class UIAlignment : uint8_t {
    None,
    Start,
    End,
    Center,
    SpaceBetween,
    SpaceAround,
};

enum class UISizePreference : uint8_t {
    Fixed,
    Percent,
    Stretch,
    Full,
    Grow,
};

enum class Icon : uint8_t {
    None,
    Plus,
    File,
    ChevronRight,
    ChevronLeft,
};

enum class UIPositioning: uint8_t {
    Absolute,
    Relative,
    Relative_sibling,
};

enum class TextInputAlignment: uint8_t {
    Left,
    Center,
    Right,
};

struct UIPreferences {
    float maxHeight;
    float maxWidth;

    UIAlignment horizontalAlign;
    UIAlignment verticalAlign;

    UISizePreference widthPreference;
    UISizePreference heightPreference;

    /**
     * `true` - row
     * `false` - column
     */
    bool direction;
};

struct TextInputData {
    uint32_t cursorPosition;
    uint32_t startIndex;

    uint32_t textSelectStartRow;
    uint32_t textSelectStartCol;
    uint32_t textSelectEndRow;
    uint32_t textSelectEndCol;

    /**
     * Useful when selecting text, if it's same as cursorPosition, no text will
     * be marked as "selected".
     */
    uint32_t initialCursorPosition;
    uint32_t initialRow;
    uint32_t initialCol;
    uint32_t prevRow;

    bool textSelected;
    bool mouseDown;

    /**
     * Used for draw calls for rendering text selection.
     */
    bool textSelectUpdated;

    bool password;

    TextInputAlignment alignment;

    float mouseDownX;
    float mouseDownY;
    /** The glfwGetTime() when the cursor last moved. */
    float lastActiveTime;

    CommandList cmdList;

    ~TextInputData() {
        cmdList.~CommandList();
    }
};

enum class SelectionCBPosition : uint8_t {
    None,
    Current,
    Previous,
    Next,
};

struct SelectionData {
    uint32_t cursorPosition;
    uint32_t row;
    uint32_t col;
    uint32_t cursorCBIndex;
    float x;
    float y;
    uint16_t height;
    SelectionCBPosition cbPos;
};

struct ScrollData {
    float xOffset;
    float yOffset;
    float width;
    float height;
    float mouseDownX;
    float mouseDownY;

    float lastScrolled;

    bool showVerticalScrollbar;
    bool showHorizontalScrollbar;
    bool renderedUpdate;
    bool mouseDown;

    uint32_t verticalScrollBarVAO;
    uint32_t verticalScrollBarVBO;
    uint32_t horizontalScrollBarVAO;
    uint32_t horizontalScrollBarVBO;

    uint32_t verticalScrollThumbVAO;
    uint32_t verticalScrollThumbVBO;
    uint32_t horizontalScrollThumbVAO;
    uint32_t horizontalScrollThumbVBO;
};

struct ContentBlock;

struct UIElement {
    UIElementType type;

    uint8_t textStyle;
    uint16_t id;
    uint8_t marginTop;
    uint8_t layer;

    bool active;
    bool show;

    float top;
    float left;
    float width;
    float height;

    string text;

    UIElement* parent;

    // Properties for children (if any)
    uint32_t totalChildren;
    uint32_t capacity;
    UIElement** children;

    Icon icon;

    uint8_t fontSize;
    uint8_t borderRadius;

    UIPositioning positioning;

    UIPreferences * preferences;
    TextInputData* textInputData;
    ScrollData* scrollData;

    /*
    uint16_t prefIndex;
    uint16_t tidIndex;
    uint16_t scrollDataIndex;
    */
};

struct ContentFragmentRenderResult {
    float x;
    float y;
    float width;
    float height;
    uint32_t rows;
};

struct ContentBlock {
    ContentBlockType type;

    uint8_t flags;
    uint16_t imgID;

    float top;
    float left;
    float height;

    uint32_t rows;
    uint32_t startIndex;

    Rope* rope;
};

struct RenderInfo {
    uint32_t vao;
    uint32_t vbo;
    uint32_t bufferSize;
    uint32_t numVertices;
};

struct MouseEventInfo {
    bool hover;
    bool mouseDown;

    uint16_t hoverIndex;
    uint16_t mouseDownIndex;

    Bounds hoverBounds;
    Bounds clickBounds;

    vector<Bounds> bounds;
};

enum class TooltipDirection {
    Top,
    Right,
    Bottom,
    Left,
};

struct Tooltip {
    bool show;
    bool showArrow;
    bool delayShowing;
    TooltipDirection direction;
    float x;
    float y;
    float width;
    float height;
    float arrowX;
    float arrowY;
    float time;
    float opacity;
    RenderInfo box;
    RenderInfo txt;
    string text;
};

struct GlobalRenderInfo {
    bool redraw;
    bool redrawUI;
    bool imageLoaded;
    uint8_t activeLayer;

    RenderInfo text;
    RenderInfo uiTextLayer0;
    RenderInfo uiTextLayer1;
    RenderInfo uiRectLayer0;
    RenderInfo uiRectLayer1;
    RenderInfo uiIconLayer;
    RenderInfo icon;
    RenderInfo rect;
    RenderInfo line;
    RenderInfo image;
    RenderInfo fps;

    uint32_t imageTexture;
    uint32_t imagePBO[2];
    uint32_t imagePBOIndex;
    uint32_t imagePBOBufferSize;
};

struct Cursor {
    bool show;
    bool showSelection;
    uint8_t layer;

    uint32_t vao;
    uint32_t vbo;

    float x;
    float y;
    float height;
    float time;

    RenderInfo selection;
};

struct HighlightedContentBlock {
    uint32_t cbIndex;

    bool show;
    bool updated;
    bool mouseDown;
    bool showContentMenu;
};

struct ContentBlockMoveMarker {
    uint32_t targetIndex;

    bool show;
};

struct ContentBlockBounds {
    uint32_t start;
    uint32_t end;
};

struct ContentTab {
    bool showCursor;
    bool redrawCursor;
    bool textSelected;
    bool redrawSel;
    bool showScrollbar;
    bool scrollbarUpdated;
    bool updateCursorX;
    bool cbTextMouseDown;
    bool updated;

    float lastCursorTime;
    float lastScrolled;
    float scrollOffsetY;
    float maxHeight;

    uint32_t activeCBIndex;
    uint32_t cursorCBIndex;
    uint32_t cursorPosition;
    uint32_t initialCursorPosition;
    uint32_t initialCBIndex;

    uint32_t selStartCBIndex;
    uint32_t selStartCursorPosition;
    uint32_t selEndCBIndex;
    uint32_t selEndCursorPosition;

    uint32_t cursorRow;
    uint16_t cursorX;
    uint16_t cursorY;
    uint32_t currentCommand;

    uint32_t selVertexCount;
    uint32_t selVAO;
    uint32_t selVBO;
    uint32_t cursorVAO;
    uint32_t cursorVBO;
    uint32_t scrollbarVAO;
    uint32_t scrollbarVBO;
    uint32_t scrollThumbVAO;
    uint32_t scrollThumbVBO;

    uint32_t firstVisibleCBIndex;
    uint32_t visibleCBLength;

    vector<ContentCommand> commands;
    vector<ContentCommandExt> extCommands;
    vector<ContentBlock> contentBlocks;
    filesystem::path filePath;
};

struct TabsDisplay {
    bool recalcOffset;
    float totalX;
    float xOffset;
    float activeX;
    float activeWidth;
};

extern TabsDisplay tabsDisplay;

enum class ExplorerNodeType: uint8_t {
    Folder          = 0b00000010,
    FolderUpdated   = 0b00000011,
    Note            = 0b00000100,
    NoteUpdated     = 0b00000101,
};

struct ExplorerNode {
    ExplorerNodeType type;
    uint8_t flags;

    uint16_t left;

    float top;

    string name;

    vector<ExplorerNode> children;

    bool operator== (ExplorerNode const &other) const {
        return (
            type == other.type
            && name == other.name
            && children == other.children
        );
    }
};

struct Explorer {
    uint32_t verticalScrollVao;
    uint32_t verticalScrollVbo;
    uint32_t horizontalScrollVao;
    uint32_t horizontalScrollVbo;

    float activeY;
    float hoverY;
    float lastClickedTime;

    bool elementHover;
    bool lineHover;
    bool lineMouseDown;
    bool redrawLine;

    vector<ExplorerNode> nodes;
};

enum class CBImageLocationType: uint8_t {
    Disk,
    Internet,
    NotFound,
};

enum class CBImageError : uint8_t {
    None,
    NotFound,
    OutOfMemory,
    Unsupported,
    TooLarge,
    UnknownError,
};

struct CBImage {
    CBImageLocationType locationType;
    CBImageError error;
    bool loaded;
    bool stale;
    uint32_t id;
    uint32_t imageSize;
    float width;
    float height;
    float lastRendered; // Seconds since out of view
    string location;
    string diskLocation; // for files that are downloaded
    uint8_t* data;
};

struct CBImageRenderQueueEntry {
    float x;
    float y;
    uint32_t imageIndex;
    uint32_t vertexOffset;
    uint32_t bufferOffset;
};

struct CBImageRenderQueueResult {
    bool loaded;
    float height;
};

struct CBImageBufferSwapResult {
    bool imageLoaded;
    bool shouldLoad;
    uint32_t nextBufferIndex;
};

struct CBImageLoader {
    atomic<bool> workerRunning;
    atomic<bool> rerunWorker; // set to true when loadCBImages() is called mid loop
    atomic<bool> imagesUpdated; // TODO: when images are added or marked stale, update this flag!
    atomic<bool> lockImageAccess;

    uint32_t currentId;
    vector<CBImage> images;
    vector<CBImageRenderQueueEntry> renderQueue;
};

void defaultKeyCallback(UIElement*, int, int, int);

void cbKeyCallback(int, int, int);
void cbMouseDownCallback(ContentTab* tab, float mouseX, float mouseY, Vec2 res);
void textInputKeyCallback(UIElement*, int, int, int);
void textInputMouseDownCallback(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void textInputMouseDragCallback(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void textInputMouseUpCallback(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void textInputUnselect(TextInputData * tid, string token = "");

void scrollAreaMouseDownCallback(UIElement*, float, float, Vec2);
void scrollAreaMouseDragCallback(UIElement*, float, float, Vec2);
bool updateMouseHoverEvents(float x, float y, MouseEventInfo& mei);
bool updateMouseDownEvents(float x, float y, MouseEventInfo& mei);

void showTooltip(
    float bbx1, float bby1, float bbx2, float bby2,
    TooltipDirection direction, bool showArrow, string text
);
void hideTooltip();
void renderTooltip();

/** Creates a command to replace the selected text in a text input. */
Command* replaceSelectedText(UIElement* elem, Command* oldCommand);
SelectionData getTextIndexForScreenCoords(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void selectTextWithMouse(UIElement* elem, float mouseX, float mouseY, float mouseDownX, float mouseDownY, bool mouseUp, Vec2& res);
void initElement(
    UIElement& elem, UIElementType type,
    float top, float left, float width, float height, Arena* arena = nullptr
);
void insertContentBlock(uint32_t tabIndex, ContentBlockType type, string text, uint32_t index);
void appendContentBlock(uint32_t tabIndex, ContentBlockType type, string text);
void moveContentBlock(uint32_t tabIndex, uint32_t newIndex, uint32_t oldIndex);
void newTab(filesystem::path tabPath);
void closeTab(uint32_t index);
void closeCurrentTab();
void adjustTabOffset();
string getSelectedTextFromCurrentTab();
UIPreferences* initPreferences(Arena* arena = nullptr);
void initializeCapacity(UIElement* parent, int capacity, Arena* arena = nullptr);
void growCapacity(UIElement* parent, Arena* arena = nullptr);
void addChild(UIElement* parent, UIElement* child, Arena* arena = nullptr);

void toggleExplorer();
inline bool updateElementDimensionsAccordingToPreferences(UIElement* elem);
void recalculateLayout(UIElement * elem);
void recalculateContentWidth();
void recalculateCBCursor();
void updateCBCursor(ContentTab* tab, SelectionData sd);
void render();
void updateTextCursor(Cursor& c, float x, float y, float height);
void updateTextSelection(Cursor& c, vector<RectVertex> vertices);
void renderTextCursor(Cursor& c);
void renderTextSelection(Cursor& c);
void renderElement(
    UIElement& elem,
    Vec2 &resolution,
    Vec2 &cursor,
    uint32_t childIndex,
    float& yPrev,
    vector<RectVertex>& uiRectLayer0,
    vector<RectVertex>& uiRectLayer1,
    vector<TextVertex>& uiTextLayer0,
    vector<TextVertex>& uiTextLayer1,
    vector<TextVertex>& uiIconLayer
);
Vec2 getActiveContentDimensions();
void setCBDimensions(vector<ContentBlock>::iterator cb, bool first, bool calculateHeight);
void renderContentBlockBounds(
    ContentBlock start,
    ContentBlockType currentBoundType,
    float currentBoundY,
    float currentBoundHeight,
    uint32_t index,
    vector<vector<TableCellInfo>>& table,
    vector<TextVertex>& textVertices,
    vector<RectVertex>& rva,
    vector<LineVertex>& lv
);
ContentFragmentRenderResult renderContentFragment(
    float& x,
    float& y,
    MarkdownFragment fragment,
    ContentBlock cb,
    uint32_t fragmentIndex,
    vector<TextVertex>& iconVertices,
    vector<TextVertex>& textVertices,
    vector<RectVertex>& rva
);
bool renderContentBlock(
    ContentTab* tab,
    vector<ContentBlock>::iterator cb,
    ContentBlockType currentBoundType,
    float& currentBoundY,
    float& currentBoundHeight,
    bool& currentBoundActive,
    Vec2 &resolution,
    Vec2 &cursor,
    uint32_t index,
    vector<vector<TableCellInfo>>& table,
    vector<TextVertex>& iconVertices,
    vector<TextVertex>& textVertices,
    vector<RectVertex>& rva
);
inline void renderContentBlockHighlight(vector<TextVertex>& iconVerts, vector<RectVertex>& rv);
void renderCBTextSelection(ContentTab* tab);
void contentBlockMouseDownCallback(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void contentBlockMouseUpCallback(UIElement* elem, float mouseX, float mouseY, Vec2 res);
void renderCBMoveMarker(vector<RectVertex>& rv);
uint16_t addCBImage(string location, uint16_t id = 0);
void loadCBImages();
CBImageRenderQueueResult queueImageForRender(float x, float y, uint32_t imageID);
inline CBImageBufferSwapResult loadCBImageIntoPBOBuffer(CBImage* image, uint32_t bufferIndex);
inline void renderCBImage(CBImageRenderQueueEntry imgEntry, CBImage* img, uint32_t pboIndex, uint32_t len);
void renderCBImages();
void removeOldCBImages(std::stop_token stopToken);
void hideCBMoveMarker();
void updateCBTypeForBounds(
    ContentBlock& cb,
    ContentBlockType& currentBoundType
);

void insertCBs(
    ContentTab* tab,
    uint32_t index,
    vector<ContentBlock>::iterator from,
    vector<ContentBlock>::iterator to,
    uint32_t count
);

void deleteCBs(
    ContentTab* tab,
    vector<ContentBlock>::iterator from,
    vector<ContentBlock>::iterator to
);

void deleteCBsToDeletedBlocks(
    ContentTab* tab,
    vector<ContentBlock>::iterator from,
    vector<ContentBlock>::iterator to,
    ContentCommandExt* extCmd
);

UIElement* getElementById(UIElement * root, uint16_t id);
UIElement* getElementFromScreenCoords(UIElement * root, float x, float y);
void cbKeypressType(ContentTab* tab, string text);
ContentDeletionType deleteSelectedCBText(ContentTab* tab, ContentCommand* cmd, ContentCommandExt* cbExt);
vector<ContentBlock> textToCB(string& text);
void processCBCommand(ContentCommand cmd);
void processCBUndo(ContentTab* tab);
void processCBRedo(ContentTab* tab);
void processCommand(UIElement* elem, Command* cmd);
string getIconLocation(Icon icon);

bool isPointInside(float pointX, float pointY, float left, float right, float top, float bottom);

void getScrollbarDimensions(
    UIElement* elem,
    float& top, float& right, float& bottom, float& left,
    float& thumbStart, float& thumbEnd,
    bool vertical
);

uint8_t getCBFontSize(ContentBlockType cbType);
Vec2 getCBVerticalMargins(ContentBlockType cbType);

void getCBScrollbarDimensions(
    ContentTab* tab, float& top, float& right, float& bottom, float& left,
    float& thumbStart, float& thumbEnd
);

SelectionData getCBTextCursorFromScreenCoords(float mouseX, float mouseY,  Vec2 resolution);
SelectionData getCBTextCursorVertical(ContentTab* tab, bool page, bool up);

vector<ContentBlock>::iterator getFirstVisibleCB(ContentTab* tab);
vector<ContentBlock>::iterator getLastVisibleCB(ContentTab* tab);

void openFile(bool openDialog, filesystem::path p = "");
void saveFile();
void newNote(filesystem::path p = "");
void updateWindowTitle();

/** Returns string representation of the element type. */
string elementType(UIElement* elem);

void initFloatingUI();
void destroyFloatingUI();
void showExplorerContextMenu(float x, float y);
void showRenameDialog();
void showDeleteDialog();
void showNewFolderDialog();
void showNewNoteDialog();
void showErrorDialog(string title, string message);
void hideContextMenus();

#ifdef DEBUG_BOUNDS
void initBoundsRendering();
void renderBounds(Bounds b);
#endif

#ifdef DEBUG_RENDER
void printRectVertex(vector<RectVertex> rv);
#endif

#ifdef DEBUG_TEXT_SELECTION
void printTextInputData(TextInputData* tid, string token = "");
#endif

#ifdef DEBUG_CONTENT_BLOCKS
string to_string(ContentBlock cb);
string to_string(ContentBlockType cbType);
void printContentBlocks(uint32_t tabIndex);
void printContentBlocksFromVector(vector<ContentBlock> cblock);
#endif

#endif // PATRAM_UI

